
#ifndef _FONT_H_
#define _FONT_H_

#include <string.h>
#include "KS108.h"

 	#define FONT_HEADER_SIZE  				7 					// header size of fonts
    #define PutPixel(x, y, clr)									KS108_SetPixel(x, y, clr)
	#define RectangleFill(x1, y1, x2, y2, clr)					KS108_FillRectangle(x1, y1, x2-x1, y2-y1, clr)
    #define Rectangle(x1, y1, x2, y2, clr)						KS108_DrawRectangle(x1, y1, x2, y2, clr)

	#define Bevel(x1, y1, x2, y2, r, clr) 					    KS108_DrawRoundRectangle(x1, y1, x2, y2, r, clr)
	#define BevelFill(x1, y1, x2, y2, r, clr)				    KS108_FillRoundRectangle(x1, y1, x2, y2, r, clr)


	// Letter type (English - Persian)
	typedef enum {
		E_LETTER,
		P_LETTER
	} Lt_Mode;

	/////////////////////////////////////////////////////////
	#define STYLE_NONE								0
	#define STYLE_NO_ZERO   						1
	#define STYLE_NO_SPACE  						2
	
	#define ALINE_LEFT								0
	#define ALINE_CENTER							1
	#define ALINE_RIGHT								2
	#define ALINE_MARK								(ALINE_LEFT | ALINE_CENTER | ALINE_RIGHT)
	
	#define BORDER_NONE								0x00
	#define BORDER_RECT								0x04
	#define BORDER_FILL								0x08
	#define BORDER_BEVEL							0x40	// bevel radius 0x00(rectangle), 0x10-0xF0(radius size)
	#define BORDER_MASK								(BORDER_FILL | BORDER_RECT)
	#define bvl(x)									(x<<4)


	/////////////////////////
	extern unsigned char 							rot;
	extern unsigned char 							Reverse;
	extern unsigned char							Horizontal;

	extern unsigned short							FgColor;
	extern unsigned short							BkColor;
	extern unsigned char							FontFixed;
	extern unsigned char							NonTransparence;
	
	extern unsigned char 							FontWidth;
	extern unsigned char 							FontHeight;
	extern unsigned char 							FontXScale;
	extern unsigned char 							FontYScale;
	extern unsigned char 							FontSpace;
	
	extern unsigned int 							cursorX;
	extern unsigned int 							cursorY;

	extern Lt_Mode									peLETTER;

	/////////////////////////////////////////////////////////	
	#define GetLetter() 							peLETTER

	#define GetCursorX() 							cursorX
	#define GetCursorY() 							cursorY
	#define SetCursorX(x) 							cursorX = x
	#define SetCursorY(y) 							cursorY = y
	#define SetCursor(x,y) 							{cursorX = x; cursorY = y;}
	
	#define LcdRot(n)								rot = n
	#define LcdReverse(n)							Reverse = n
	#define LcdHorizontal(n)						Horizontal = n
	
	#define LcdFontFixed(n)							FontFixed = n
	#define LcdNonTransparence(n)					NonTransparence = n
	
	#define SetFgColor(c)							FgColor = c
	#define SetBkColor(c)							BkColor = c
	#define GetFgColor()							FgColor
	#define GetBkColor()							BkColor
	
	#define LcdFontXScale(n)						FontXScale = n
	#define LcdFontYScale(n)						FontYScale = n
	
	#define LcdFontSpaceX(n)						FontSpaceX  = n
	#define LcdFontSpaceY(n)						FontSpaceY  = n


	#define LcdFontWidth() 	 						FontWidth
	#define LcdFontHeight()							FontHeight
	
	// complex function
	#define DrawString(l,c,s,fk,bk)					{SetLine(l,c); SetFgColor(fk); SetBkColor(bk); Puts(s);}

	void SetFont(const unsigned char *pointer);

	void SetLetter(Lt_Mode L);
	void SetLine(unsigned char line,unsigned char column);

	void PutChar(unsigned char c);
	void Puts(char *Text);


	void PutText(uint16_t left, uint16_t top, uint16_t right, uint16_t bottom, char *Text, uint8_t aline);
	void TextBox(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, char *str, uint8_t style);

	unsigned char Bit_Is_Set(unsigned char ,unsigned char);
#endif	//_FONT_H_
