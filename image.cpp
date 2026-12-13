#include <assert.h>
#include <fstream>
#include "imageloader.h"
using namespace std;
Image::Image(char* ps, int w, int h, int bpp) : pixels(ps), width(w), height(h), bytesPerPixel(bpp) {}
Image::~Image() {
	delete[] pixels;
}
namespace {
	//Konversi 4 buah karakter ke integer, 
	//menggunakan bentuk little-endian 
	int toInt(const char* bytes) {
		return (int)(((unsigned char)bytes[3] << 24) |
					((unsigned char)bytes[2] << 16) |
   					((unsigned char)bytes[1] << 8) |
   					(unsigned char)bytes[0]);
	}
	//Konversi 2 buah karakter ke integer, 
	//menggunakan bentuk little-endian
	short toShort(const char* bytes) {
		return (short)(((unsigned char)bytes[1] << 8) |
    					(unsigned char)bytes[0]);
 	}
	//Membaca 4 byte selanjutnya sebagai integer, 
  	//menggunakan bentuk little-endian
  	int readInt(ifstream &input) {
 		char buffer[4];
 		input.read(buffer, 4);
 		return toInt(buffer);
  	}
  	short readShort(ifstream &input) {
 		char buffer[2];
 		input.read(buffer, 2);
 		return toShort(buffer);
  	}
  	template<class T>
  	class auto_array {
  	private:
 		T* array;
 		mutable bool isReleased;
  	public:
 		explicit auto_array(T* array_ = NULL) :
 		array(array_), isReleased(false) {}
 		auto_array(const auto_array<T> &aarray) {
  			array = aarray.array;
  			isReleased = aarray.isReleased;
  			aarray.isReleased = true;
 		}
 		~auto_array() {
 		if (!isReleased && array != NULL) {
  			delete[] array;
 		}
		}
 		T* get() const {
			return array;
 		}
 		T &operator*() const {
  			return *array;
 		}
 		void operator=(const auto_array<T> &aarray) {
  			if (!isReleased && array != NULL) {
   				delete[] array;
  			}
  			array = aarray.array;
  			isReleased = aarray.isReleased;
  			aarray.isReleased = true; 
 		}
		T* operator->() const {
  			return array;
 		}
 		T* release() {
  			isReleased = true;
  			return array;
 		}
 		void reset(T* array_ = NULL) {
  			if (!isReleased && array != NULL) {
   				delete[] array;
  			}
  			array = array_;
 		}
   		T* operator+(int i) {
			return array + i;
   		}
   		T &operator[](int i) {
    		return array[i];
   		}
	};
}

Image* loadBMP(const char* filename) {
	ifstream input;
	input.open(filename, ifstream::binary);
	assert(!input.fail() || !"File tidak ditemukan!!!");

	char buffer[2];
	input.read(buffer, 2);
	assert(buffer[0] == 'B' && buffer[1] == 'M' || !"Bukan file bitmap!!!");

	input.ignore(8);
	int dataOffset = readInt(input);

	int headerSize = readInt(input);
	int width;
	int height;
	short bitsPerPixel;

	switch (headerSize) {
		case 40:
			width = readInt(input);
			height = readInt(input);
			input.ignore(2);
			bitsPerPixel = readShort(input);
			assert((bitsPerPixel == 24 || bitsPerPixel == 32) || !"Gambar bukan 24/32 bits per pixel!");
			assert(readShort(input) == 0 || !"Gambar dikompres!");
			break;
		case 12:
			width = readShort(input);
			height = readShort(input);
			input.ignore(2);
			bitsPerPixel = readShort(input);
			assert((bitsPerPixel == 24 || bitsPerPixel == 32) || !"Gambar bukan 24/32 bits per pixel!");
			break;
		default:
			assert(!"Format header bitmap tidak dikenali!");
	}

	int bytesPerPixel = bitsPerPixel / 8;
	int bytesPerRowRaw = width * bytesPerPixel;
	int padding = (4 - (bytesPerRowRaw % 4)) % 4;
	int bytesPerRow = bytesPerRowRaw + padding;
	int size = bytesPerRow * height;

	auto_array<char> pixels(new char[size]);
	input.seekg(dataOffset, ios_base::beg);
	input.read(pixels.get(), size);

	int pixelArraySize = width * height * bytesPerPixel;
	auto_array<char> pixels2(new char[pixelArraySize]);

	for (int y = 0; y < height; y++) {
		for (int x = 0; x < width; x++) {
			int srcIndex = y * bytesPerRow + x * bytesPerPixel;
			int dstIndex = (y * width + x) * bytesPerPixel;

			// BGR or BGRA -> RGB or RGBA
			pixels2[dstIndex + 0] = pixels[srcIndex + 2]; // R
			pixels2[dstIndex + 1] = pixels[srcIndex + 1]; // G
			pixels2[dstIndex + 2] = pixels[srcIndex + 0]; // B

			if (bytesPerPixel == 4)
				pixels2[dstIndex + 3] = pixels[srcIndex + 3]; // A
		}
	}

	input.close();
	return new Image(pixels2.release(), width, height, bytesPerPixel);


}

