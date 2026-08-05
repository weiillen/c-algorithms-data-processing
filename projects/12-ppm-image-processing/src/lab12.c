// EE231000 Lab12. Image Processing
// 112006265, 蔡定宇
// 2025/05/19

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


typedef struct sPIXEL {		// a single pixel
	unsigned char r, g, b;	// three color components
} PIXEL;

typedef struct sIMG {	// an image of PPM style
	char header[3];		// header, either P3 or P6
	int W, H;			// width and height of the image
	int level;			// intensity level of each color component
	PIXEL **PX;			// two-dimensional array for all the pixels
} IMG;


// Function: IMG *PPMin(char *inFile)
// Purpose : Reads a P6 PPM file from disk into IMG structure
IMG *PPMin(char *inFile);

// Function: void PPMout(IMG *pic, char *outFile)
// Purpose : Writes an IMG back out as PPM (P6) file
void PPMout(IMG *pic, char *outFile);

// Function: IMG *PPMbw(IMG *p1)
// Purpose : Converts a color IMG to grayscale image
IMG *PPMbw(IMG *p1);

// Function: IMG *PPMdepth(IMG *p1, int d)
// Purpose : Reduces the color depth of an IMG to d bits per channel
IMG *PPMdepth(IMG *p1, int d);


int main(int argc, char **argv)
{
	IMG *in;	// pointer to the input image loaded via PPMin()
	IMG *out;	// pointer to processed image
	int d;		// user-selected bit depth or 0 for BW

	// Read input image
	in = PPMin(argv[1]);
	// parse depth argument
	d = atoi(argv[3]);
	if (d == 0) {
		// monochrome
		out = PPMbw(in);
	}
	else {
		// reduce bit depth
		out = PPMdepth(in, d);
	}
	// write output image
	PPMout(out, argv[2]);

	return 0;
}

// Function: IMG *PPMin(char *inFile)
// Purpose : Reads a P6 PPM file from disk into IMG structure
// Input   : inFile = path to input .ppm file
// Output  : return pointer to dynamically-allocated IMG structure
// 			 containing header, dimensions, max color level, and pixel data
IMG *PPMin(char *inFile)
{
	int i, j;	// typical loop variables
	IMG *pic;	// will hold image data
	FILE *fin;	// input file handle
	
	// Allocate memory for IMG struct
	pic = (IMG *)malloc(sizeof(IMG));
	// Open file for reading
	fin = fopen(inFile, "r");
	
	// Read header: P6, width, height, max color
	fscanf(fin, "%s", pic->header);
	fscanf(fin, "%d %d\n%d\n",
		   &pic->W, &pic->H, &pic->level);

	// Allocate raw pointers
	pic->PX = (PIXEL **)malloc(pic->W * sizeof(PIXEL *));
	// Allocate each row of pixels
	for (i = 0; i < pic->W; i++)
		pic->PX[i] = (PIXEL *)malloc(pic->H * sizeof(PIXEL));
	
	// Read pixel data: three bytes per pixel, in column-major order
	for (j = 0; j < pic->H; j++) {
		for (i = 0; i < pic->W; i++) {
			pic->PX[i][j].r = getc(fin);
			pic->PX[i][j].g = getc(fin);
			pic->PX[i][j].b = getc(fin);
		}
	}
	
	fclose(fin);
	return pic;
}

// Function: void PPMout(IMG *pic, char *outFile)
// Purpose : Writes an IMG back out as PPM (P6) file
// Input   : pic = pointer to IMG structure to write
// 			 outFile = path to output .ppm file
// Output  : file on disk with updated image data
void PPMout(IMG *pic, char *outFile)
{
	int i, j;	// typical loop variables
	FILE *fout; // output file handle
	
	// Open file for writing
	fout = fopen(outFile, "w");
	// Write header
	fprintf(fout, "%s\n%d %d\n%d\n",
		    pic->header, pic->W, pic->H, pic->level);

	// Write pixel data: three bytes per pixel, in column-major order
	for (j = 0; j < pic->H; j++) {
		for (i = 0; i < pic->W; i++) {
			fprintf(fout, "%c%c%c",
					pic->PX[i][j].r,
					pic->PX[i][j].g,
					pic->PX[i][j].b);
		}
	}
	
	fclose(fout);
}

// Function: IMG *PPMbw(IMG *p1)
// Purpose : Converts a color IMG to grayscale image
// Input   : p1 = pointer to source IMG
// Output  : pointer to new IMG with monochrome pixels
IMG *PPMbw(IMG *p1)
{
	int i, j;	// typical loop variables
	int gray;	// rounded gray level
	double Y;	// computed luminance
	IMG *p2;	// output image

	// Allocate output IMG
	p2 = (IMG *)malloc(sizeof(IMG));
	// Copy meta info
	strcpy(p2->header, p1->header);
	p2->W = p1->W;
	p2->H = p1->H;
	p2->level = p1->level;

	// Allocate pixel array
	p2->PX = (PIXEL **)malloc(p2->W * sizeof(PIXEL *));
	for (i = 0; i < p2->W; i++) {
		p2->PX[i] = (PIXEL *)malloc(p2->H * sizeof(PIXEL));
	}

	// For each pixel, compute grayscale intensity
	for (j = 0; j < p1->H; j++) {
		for (i = 0; i < p1->W; i++) {
			// Y = 0.2126 * r + 0.7152 * g + 0.0722 * b
			Y = 0.2126 * p1->PX[i][j].r
				+ 0.7152 * p1->PX[i][j].g
				+ 0.0722 * p1->PX[i][j].b;
			
			gray = (int)(Y + 0.5); // round to nearest
			
			if (gray < 0) {
				gray = 0;
			}
			else if (gray > p2->level) {
				gray = p2->level;
			}
			
			// Set all channels to gray
			p2->PX[i][j].r = (unsigned char)gray;
			p2->PX[i][j].g = (unsigned char)gray;
			p2->PX[i][j].b = (unsigned char)gray;
		}
	}

	return p2;
}

// Function: IMG *PPMdepth(IMG *p1, int d)
// Purpose : Reduces the color depth of an IMG to d bits per channel
// Input   : p1 = pointer to source IMG
// 			 d = target bit depth (<= 8)
// Output  : pointer to new IMG with reduced color levels
IMG *PPMdepth(IMG *p1, int d)
{
	int i, j;					 // typical loop variables
	int shift = 8 - d;			 // how many least significant bits to drop
	int newlevel = (1 << d) - 1; // max value in reduced depth
	IMG *p2;

	// Allocate output IMG
	p2 = (IMG *)malloc(sizeof(IMG));
	strcpy(p2->header, p1->header);
	p2->W = p1->W;
	p2->H = p1->H;
	p2->level = newlevel;

	// Allocate pixel array
	p2->PX = (PIXEL **)malloc(p2->W * sizeof(PIXEL *));
	for (i = 0; i < p2->W; i++)
		p2->PX[i] = (PIXEL *)malloc(p2->H * sizeof(PIXEL));

	// Shift each channel right by 'shift' bits
	for (j = 0; j < p1->H; j++) {
		for (i = 0; i < p1->W; i++) {
			p2->PX[i][j].r = p1->PX[i][j].r >> shift;
			p2->PX[i][j].g = p1->PX[i][j].g >> shift;
			p2->PX[i][j].b = p1->PX[i][j].b >> shift;
		}
	}
	
	return p2;
}

