#include <GL/glut.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "imageloader.h" 

float rotateX = 0.0f;
float rotateY = 0.0f;
float walkCycle = 0.0f;    
bool isWalking = false;    
float armSwingAngle = 0.0f;    
float legSwingAngle = 0.0f;  

// NEW: Variabel untuk rotasi manual lengan
float leftArmRotateZ = 0.0f; 
float rightArmRotateZ = 0.0f;  

float leftWristRotateY = 0.0f; // Rotasi pergelangan tangan kiri
float rightWristRotateY = 0.0f; // Rotasi pergelangan tangan kanan
// NEW: Variabel untuk rotasi telapak tangan ke atas/bawah
float leftWristBendX = 0.0f;  // Untuk menekuk pergelangan tangan kiri (sumbu X lokal)
float rightWristBendX = 0.0f; // Untuk menekuk pergelangan tangan kanan (sumbu X lokal)

// NEW: Variabel untuk rotasi pergelangan tangan ke samping (radial/ulnar deviation, sekitar Z lokal)
float leftWristRotateZ_Lateral = 0.0f;
float rightWristRotateZ_Lateral = 0.0f;

GLuint _textureId; 


// Fungsi untuk memuat gambar menjadi tekstur OpenGL
GLuint loadTexture(Image* image) {
    GLuint textureId;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);
    
    glTexImage2D(GL_TEXTURE_2D, 0,
                (image->bytesPerPixel == 4 ? GL_RGBA : GL_RGB),
                image->width, image->height, 0,
                (image->bytesPerPixel == 4 ? GL_RGBA : GL_RGB),
                GL_UNSIGNED_BYTE, image->pixels);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); 

    return textureId;
}

// Fungsi untuk menggambar silinder dengan dukungan tekstur
void drawCylinder(float radius, float height, int slices) {
    GLUquadricObj* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);
    gluQuadricTexture(quad, GL_TRUE); 

    // Draw cylinder sides
    gluCylinder(quad, radius, radius, height, slices, 1);

    // Draw bottom cap
    glPushMatrix();
    glRotatef(180, 1, 0, 0);
    gluDisk(quad, 0, radius, slices, 1);
    glPopMatrix();

    // Draw top cap
    glPushMatrix();
    glTranslatef(0, 0, height);
    gluDisk(quad, 0, radius, slices, 1);
    glPopMatrix();

    gluDeleteQuadric(quad);
}

// Fungsi untuk menggambar bola dengan dukungan tekstur
void drawSphere(float radius, int slices, int stacks) {
    GLUquadricObj* quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);
    gluQuadricTexture(quad, GL_TRUE); 
    gluSphere(quad, radius, slices, stacks);
    gluDeleteQuadric(quad);
}

void drawFinger(float length, float radius) {
    for(int i = 0; i < 2; i++) {
        glPushMatrix();
        glTranslatef(0, 0, i * length/2);
        drawCylinder(radius * (1.0f - i*0.3f), length/2, 6);
        glPopMatrix();
    }

    glPushMatrix();
    glTranslatef(0, 0, length);
    drawSphere(radius * 0.7f, 6, 6);
    glPopMatrix();
}

void drawHand(bool isLeft) {
    glPushMatrix();
    drawSphere(0.10f, 10, 10);
    glPopMatrix();

    glPushMatrix();
    if(isLeft) {
        glTranslatef(-0.06f, 0.04f, 0-0.0f);
        glRotatef(180, 1, 90, 90);
    } else {
        glTranslatef(0.06f, 0.04f, 0.0f);
        glRotatef(180, 1, 90, 90);
    }
    drawFinger(0.13f, 0.03f);
    glPopMatrix();

    glPushMatrix();
    if(isLeft) {
        glTranslatef(-0.03f, 0.065f, 0.0f);
        glRotatef(180, 1, 90, 90);
    } else {
        glTranslatef(0.03f, 0.065f, 0.0f);
        glRotatef(180, 1, 90, 90);
    }
    drawFinger(0.18f, 0.025f);
    glPopMatrix();

    glPushMatrix();
    if(isLeft) {
        glTranslatef(0.00f, 0.07f, 0.0f);
        glRotatef(180, 1, 90, 90);
    } else {
        glTranslatef(0.0f, 0.07f, 0.0f);
        glRotatef(180, 1, 90, 90);
    }
    drawFinger(0.23f, 0.025f);
    glPopMatrix();

    glPushMatrix();
    if(isLeft) {
        glTranslatef(0.03f, 0.065f, 0.0f);
        glRotatef(180, 1, 90, 90);
    } else {
        glTranslatef(-0.03f, 0.065f, 0.0f);
        glRotatef(180, 1, 90, 90);
    }
    drawFinger(0.20f, 0.025f);
    glPopMatrix();

    glPushMatrix();
    if(isLeft) {
        glTranslatef(0.06f, 0.04f, 0.0f);
        glRotatef(180, 1, 90, 90);
    } else {
        glTranslatef(-0.06f, 0.04f, 0.0f);
        glRotatef(180, 1, 90, 90);
    }
    drawFinger(0.12f, 0.025f);
    glPopMatrix();
}

void drawToe(float length, float radius) {
    for(int i = 0; i < 2; i++) {
        glPushMatrix();
        glTranslatef(0, 0, i * length/2);
        drawCylinder(radius * (1.0f - i*0.15f), length/2, 6);
        glPopMatrix();
    }
}

void drawFoot(bool isLeft) {
    glPushMatrix();
    glScalef(0.9f, 1.1f, 0.5f);
    drawSphere(0.18f, 9, 8);
    glPopMatrix();

    glPushMatrix();
    if (isLeft)
        glTranslatef(0.08f, 0.25f, -0.03f);
    else
        glTranslatef(-0.08f, 0.25f, -0.03f);
    glRotatef(76, 1, 0, 0);
    drawToe(0.15f, 0.037f);
    glPopMatrix();

    glPushMatrix();
    if (isLeft)
        glTranslatef(0.026f, 0.28f, -0.03f);
    else
        glTranslatef(-0.026f, 0.28f, -0.03f);
    glRotatef(76, 1, 0, 0);
    drawToe(0.24f, 0.03f);
    glPopMatrix();

    glPushMatrix();
    if (isLeft)
        glTranslatef(-0.027f, 0.26f, -0.03f);
    else
        glTranslatef(0.027f, 0.26f, -0.03f);
    glRotatef(76, 1, 0, 0);
    drawToe(0.2f, 0.03f);
    glPopMatrix();

    glPushMatrix();
    if (isLeft)
        glTranslatef(-0.08f, 0.23f, -0.03f);
    else
        glTranslatef(0.08f, 0.23f, -0.03f);
    glRotatef(76, 1, 0, 0);
    drawToe(0.2f, 0.025f);
    glPopMatrix();

    glPushMatrix();
    if (isLeft)
        glTranslatef(-0.12f, 0.17f, -0.03f);
    else
        glTranslatef(0.12f, 0.17f, -0.03f);
    glRotatef(76, 1, 0, 0);
    drawToe(0.1f, 0.02f);
    glPopMatrix();
}

void drawCharacter() {
    GLfloat white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat black[] = {0.0f, 0.0f, 0.0f, 1.0f};

    // --- Bagian Badan dan Kepala (SATU SILINDER) ---
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, _textureId);
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, white); 
    // glColor3f(0.9f, 0.5f, 0.1f); // Tidak diperlukan jika menggunakan tekstur yang dimodulasi cahaya

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.3f); 
    drawCylinder(0.4f, 2.0f, 20); 
    glPopMatrix();

    // --- Bagian Wajah dan Lainnya (TANPA TEKSTUR) ---
    glBindTexture(GL_TEXTURE_2D, 0); 
    glDisable(GL_TEXTURE_2D); 

    float head_top_z = 0.3f + (1.8f + 0.4f); // 2.5f

    // Draw left eye (white sphere + black pupil)
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, white); 
    glColor3f(1.0f, 1.0f, 1.0f); 
    glPushMatrix();
    glTranslatef(-0.13f, 0.25f, head_top_z - 0.5f); // Sesuaikan Z
    drawSphere(0.15f, 15, 15);
    glPopMatrix();

    // Left pupil
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, black); 
    glColor3f(0.0f, 0.0f, 0.0f); 
    glPushMatrix();
    glTranslatef(-0.15f, 0.35f, head_top_z - 0.5f); // Sesuaikan Z
    drawSphere(0.07f, 10, 10);
    glPopMatrix();

    // Draw right eye (white sphere + black pupil)
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, white);
    glColor3f(1.0f, 1.0f, 1.0f);
    glPushMatrix();
    glTranslatef(0.13f, 0.25f, head_top_z - 0.5f); // Sesuaikan Z
    drawSphere(0.15f, 15, 15);
    glPopMatrix();

    // Right pupil
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, black);
    glColor3f(0.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(0.15f, 0.35f, head_top_z - 0.5f); // Sesuaikan Z
    drawSphere(0.07f, 10, 10);
    glPopMatrix();

    // Draw nose (small black sphere)
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, black);
    glColor3f(0.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.4f, head_top_z - 0.65f); // Sesuaikan Z
    drawSphere(0.03f, 8, 8);
    glPopMatrix();

    // Alis (Brow)
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, black);
    glColor3f(0.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(0.13f, 0.348f, head_top_z - 0.4f); // Sesuaikan Z
    glRotatef(10.0f, 0.0f, 0.0f, 1.0f);
    glScalef(1.5f, 0.4f, 0.2f);
    drawSphere(0.1f, 10, 10);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.2f, 0.35f, head_top_z - 0.4f); // Sesuaikan Z
    glRotatef(10.0f, 0.0f, 0.0f, 1.0f);
    glScalef(1.0f, 0.4f, 0.2f);
    drawSphere(0.1f, 10, 10);
    glPopMatrix();

    // Mulut (Mouth)
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, black);
    glColor3f(0.0f, 0.0f, 0.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.412f, head_top_z - 0.83f); // Sesuaikan Z
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= 180; i += 10) {
        float angle = i * M_PI / 180.0f;
        glVertex3f(0.08f * cos(angle), 0.0f, 0.08f * sin(angle));
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    glVertex3f(-0.04f, 0.01f, 0.01f);
    glVertex3f(0.04f, 0.01f, 0.01f);
    glVertex3f(0.0f, 0.04f, 0.01f);
    glEnd();
    glPopMatrix();
    
    // --- Bagian Lengan dan Kaki (DENGAN TEKSTUR) ---
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, _textureId);
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, white);
    glColor3f(0.9f, 0.5f, 0.1f);

    // Draw left shoulder joint
    glPushMatrix();
    glTranslatef(-0.42f, 0.0f, 1.4f);
    drawSphere(0.11f, 12, 12);
    glPopMatrix();

    // Draw right shoulder joint (sphere)
    glPushMatrix();
    glTranslatef(0.42f, 0.0f, 1.4f);
    drawSphere(0.11f, 12, 12);
    glPopMatrix();

    // Draw left arm
    glPushMatrix();
    glTranslatef(-0.42f, 0.0f, 1.4f);
    glRotatef(armSwingAngle, 1.0f, 0.0f, 0.0f);
    glRotatef(leftArmRotateZ, 1.0f, 0.0f, 0.0f);
    glRotatef(-180, 0, 1, 0);
    drawCylinder(0.09f, 0.5f, 15);
    
    // Left hand at end of arm
     glTranslatef(0.0f, 0.0f, 0.5f); // Pindah ke ujung lengan (sendi pergelangan tangan)
    
    // TERAPKAN ROTASI PERGELANGAN TANGAN DI SINI
    glRotatef(leftWristBendX, 0.0f, 1.0f, 0.0f); // Angguk atas/bawah (sekitar Y lokal)
    glRotatef(leftWristRotateY, 1.0f, 0.0f, 0.0f); // Putar telapak tangan (sekitar X lokal)
    glRotatef(leftWristRotateZ_Lateral, 0.0f, 0.0f, 1.0f); // NEW: Gerakan samping (sekitar Z lokal)
    
    glRotatef(90, 0, 1, 0);
    glRotatef(90, 0, 0, 1);
    drawHand(true);
    glPopMatrix();


    // Draw right arm
    glPushMatrix();
    glTranslatef(0.42f, 0.0f, 1.4f);
    glRotatef(-armSwingAngle, 1.0f, 0.0f, 0.0f);
    glRotatef(rightArmRotateZ, 1.0f, 0.0f, 0.0f);
    glRotatef(180, 0, 1, 0);
    drawCylinder(0.09f, 0.5f, 15);

    
    // Right hand at end of arm
   	glTranslatef(0.0f, 0.0f, 0.5f); // Pindah ke ujung lengan (sendi pergelangan tangan)
    
    // TERAPKAN ROTASI PERGELANGAN TANGAN DI SINI
    glRotatef(rightWristBendX, 0.0f, 1.0f, 0.0f); // Angguk atas/bawah (sekitar Y lokal)
    glRotatef(rightWristRotateY, 1.0f, 0.0f, 0.0f); // Putar telapak tangan (sekitar X lokal)
    glRotatef(rightWristRotateZ_Lateral, 0.0f, 0.0f, 1.0f); // NEW: Gerakan samping (sekitar Z lokal)
    
    glRotatef(-90, 0, 1, 0);
    glRotatef(-90, 0, 0, 1);
    drawHand(false);
    glPopMatrix();

    // Draw left leg
    glPushMatrix();
    glTranslatef(-0.25f, 0.0f, -0.6f);
    drawCylinder(0.10f, 0.9f, 10);
    glPopMatrix();

    // Draw right leg
    glPushMatrix();
    glTranslatef(0.25f, 0.0f, -0.6f);
    drawCylinder(0.10f, 0.9f, 10);
    glPopMatrix();

    // Draw left foot with toes
    glPushMatrix();
    glTranslatef(-0.25f, 0.0f, -0.6f);
    drawFoot(true);
    glPopMatrix();

    // Draw right foot with toes
    glPushMatrix();
    glTranslatef(0.25f, 0.0f, -0.6f);
    drawFoot(false);
    glPopMatrix();

    // Unbind tekstur setelah selesai menggambar semua bagian bertekstur
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
}

void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL); 
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

    GLfloat light_pos[] = {2.0f, 1.0f, 7.0f, 1.0f};
    GLfloat light_ambient[] = {0.3f, 0.3f, 0.3f, 1.0f};
    GLfloat light_diffuse[] = {0.8f, 0.8f, 0.8f, 1.0f};

    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);

    glClearColor(0.2f, 0.62f, 0.43f, 0.2f);

    Image* image = loadBMP("wood.bmp"); 
    if (image == NULL) {
        fprintf(stderr, "Error loading texture: wood.bmp not found or invalid.\n");
        exit(1);
    } else {
        _textureId = loadTexture(image);
        delete image;
    }
    
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
}

void updateWalkAnimation(int value) {
    if (isWalking) {
        walkCycle += 0.1f;
        armSwingAngle = 30.0f * sin(walkCycle);
        legSwingAngle = 20.0f * sin(walkCycle);
    }
    glutPostRedisplay();
    glutTimerFunc(16, updateWalkAnimation, 0);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0.0, 5.0, 0.95,
              0.0, 0.0, 0.95,
              0.0, 0.0, 1.0);

    glRotatef(rotateX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotateY, 0.0f, 0.0f, 1.0f);

    drawCharacter();

    glutSwapBuffers();
}

void reshape(int width, int height) {
    glViewport(0, 0, width, height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)width / (double)height, 1.0, 10.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'w': case 'W': rotateX -= 5.0f; break;
        case 's': case 'S': rotateX += 5.0f; break;
        case 'a': case 'A': rotateY -= 5.0f; break;
        case 'd': case 'D': rotateY += 5.0f; break;
        case 27: exit(0); break; 
        case ' ': isWalking = !isWalking; break; 

        // Kontrol lengan kiri (sudah dimodifikasi dari pertanyaan sebelumnya)
        case 'q': case 'Q': // Menggerakkan lengan kiri ke belakang
            leftArmRotateZ -= 5.0f; 
            if (leftArmRotateZ < -45.0f) leftArmRotateZ = -45.0f; 
            break;
        case 'e': case 'E': // Menggerakkan lengan kiri ke depan (dan ke samping luar)
            leftArmRotateZ += 5.0f; 
            if (leftArmRotateZ > 90.0f) leftArmRotateZ = 90.0f; 
            break;

        // Kontrol lengan kanan (sudah dimodifikasi dari pertanyaan sebelumnya)
        case 'z': case 'Z': // Menggerakkan lengan kanan ke belakang
            rightArmRotateZ -= 5.0f; 
            if (rightArmRotateZ < -45.0f) rightArmRotateZ = -45.0f; 
            break;
        case 'c': case 'C': // Menggerakkan lengan kanan ke depan (dan ke samping luar)
            rightArmRotateZ += 5.0f; 
            if (rightArmRotateZ > 90.0f) rightArmRotateZ = 90.0f; 
            break;

        // Kontrol pergelangan tangan kiri (putar telapak tangan) - Tetap sama
        case 'u': case 'U': // Putar pergelangan tangan kiri (satu arah)
            leftWristRotateY += 5.0f;
            if (leftWristRotateY > 180.0f) leftWristRotateY = 180.0f;
            break;
        case 'j': case 'J': // Putar pergelangan tangan kiri (arah lain)
            leftWristRotateY -= 5.0f;
            if (leftWristRotateY < -180.0f) leftWristRotateY = -180.0f;
            break;

        // Kontrol pergelangan tangan kanan (putar telapak tangan) - Tetap sama
        case 'o': case 'O': // Putar pergelangan tangan kanan (satu arah)
            rightWristRotateY += 5.0f;
            if (rightWristRotateY > 360.0f) rightWristRotateY = 360.0f; // Batas lebih luas
            break;
        case 'l': case 'L': // Putar pergelangan tangan kanan (arah lain)
            rightWristRotateY -= 5.0f;
            if (rightWristRotateY < -360.0f) rightWristRotateY = -360.0f; // Batas lebih luas
            break;

        // Kontrol telapak tangan kiri (angguk atas/bawah) - Tetap sama
        case 'i': case 'I': // Angguk ke atas
            leftWristBendX -= 5.0f;
            if (leftWristBendX < -180.0f) leftWristBendX = -180.0f;
            break;
        case 'k': case 'K': // Angguk ke bawah
            leftWristBendX += 5.0f;
            if (leftWristBendX > 180.0f) leftWristBendX = 180.0f;
            break;

        // Kontrol telapak tangan kanan (angguk atas/bawah) - Tetap sama
        case 'p': case 'P': // Angguk ke atas
            rightWristBendX -= 5.0f;
            if (rightWristBendX < -360.0f) rightWristBendX = -360.0f;
            break;
        case 'b': case 'B': // Angguk ke bawah
            rightWristBendX += 5.0f;
            if (rightWristBendX > 360.0f) rightWristBendX = 360.0f;
            break;

        // NEW: Kontrol pergelangan tangan kiri (gerakan samping)
        case 'h': // Lengan kiri samping (satu arah)
            leftWristRotateZ_Lateral -= 5.0f;
            if (leftWristRotateZ_Lateral < -180.0f) leftWristRotateZ_Lateral = -180.0f;
            break;
        case 'y': // Lengan kiri samping (arah lain)
            leftWristRotateZ_Lateral += 5.0f;
            if (leftWristRotateZ_Lateral > 180.0f) leftWristRotateZ_Lateral = 180.0f;
            break;

        // NEW: Kontrol pergelangan tangan kanan (gerakan samping)
        case 'm': // Lengan kanan samping (satu arah) - Shift + [
            rightWristRotateZ_Lateral -= 5.0f;
            if (rightWristRotateZ_Lateral < -360.0f) rightWristRotateZ_Lateral = -360.0f;
            break;
        case 'v': // Lengan kanan samping (arah lain) - Shift + ]
            rightWristRotateZ_Lateral += 5.0f;
            if (rightWristRotateZ_Lateral > 360.0f) rightWristRotateZ_Lateral = 360.0f;
            break;
    }
    glutPostRedisplay();
}
void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP: rotateX -= 5.0f; break;
        case GLUT_KEY_DOWN: rotateX += 5.0f; break;
        case GLUT_KEY_LEFT: rotateY -= 5.0f; break;
        case GLUT_KEY_RIGHT: rotateY += 5.0f; break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("3D Character - Orange Cylinder Guy");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(0, updateWalkAnimation, 0);

    printf("Controls:\n");
    printf("W/S or Up/Down Arrow: Rotate around X-axis\n");
    printf("A/D or Left/Right Arrow: Rotate around Z-axis\n");
    printf("SPACE: Toggle walking animation\n");
    printf("Q/E: Rotate left arm (Q for back, E for forward/outward)\n"); 
    printf("Z/C: Rotate right arm (Z for back, C for forward/outward)\n"); 
    printf("U/J: Rotate left wrist (U for rotate, J for rotate other way)\n"); // PUTAR TELAPAK TANGAN
    printf("O/L: Rotate right wrist (O for rotate, L for rotate other way)\n"); // PUTAR TELAPAK TANGAN
    printf("I/K: Bend left wrist (I for up, K for down)\n"); // NEW: ANGGUK TELAPAK TANGAN
    printf("P/;: Bend right wrist (P for up, ; for down)\n"); // NEW: ANGGUK TELAPAK TANGAN
    printf("ESC: Exit\n");

    glutMainLoop();

    return 0;

    return 0;
}
