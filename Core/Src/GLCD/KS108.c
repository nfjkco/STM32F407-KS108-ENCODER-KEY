#include "KS108.h"

unsigned char  __KS108_Buffer[__KS108_Screen_Width * __KS108_Screen_Height/8];
KS108_t __KS108;
bool pin_dir;

#define __KS108_XtoChip(X)		((X < (__KS108_Screen_Width / __KS108_Screen_Chips)) ? Chip_1 : Chip_2)
#define __KS108_Min(X, Y)		((X < Y) ? X : Y)
#define __KS108_AbsDiff(X, Y)	((X > Y) ? (X - Y) : (Y - X))
#define __KS108_Swap(X, Y)		do { typeof(X) t = X; X = Y; Y = t; } while (0)
//---------------------------//

//----- Prototypes ----------------------------//
void KS108_Send(const uint8_t Data);
void KS108_WaitBusy(enum Chip_t Chip);
uint8_t getStatus(enum Chip_t Chip);
uint8_t read_byte(void);
void KS108_BufferWrite(const uint8_t X, const uint8_t Y, const uint8_t Data);
uint8_t KS108_BufferRead(const uint8_t X, const uint8_t Y);
void __KS108_GotoX(const uint8_t X);
void __KS108_GotoY(const uint8_t Y);
void Pulse_En(void);
void _delay_us(void);
void ChipSelect(enum Chip_t Chip);
void ChipdeSelect(enum Chip_t Chip);
void data_pins_config(bool _pin_dir);
void configInput (GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
void configOutput (GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin);
//---------------------------------------------//

void configInput (GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};

	GPIO_InitStruct.Pin = GPIO_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOx, &GPIO_InitStruct);

}

void configOutput (GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
{
	GPIO_InitTypeDef GPIO_InitStruct= {0};

	GPIO_InitStruct.Pin = GPIO_Pin;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOx, &GPIO_InitStruct);
}

void data_pins_config(bool _pin_dir)
{
  pin_dir = _pin_dir;
  if (pin_dir) {

	  configInput(KS108_D0_GPIO_Port,KS108_D0_Pin);
	  configInput(KS108_D1_GPIO_Port,KS108_D1_Pin);
	  configInput(KS108_D2_GPIO_Port,KS108_D2_Pin);
	  configInput(KS108_D3_GPIO_Port,KS108_D3_Pin);
	  configInput(KS108_D4_GPIO_Port,KS108_D4_Pin);
	  configInput(KS108_D5_GPIO_Port,KS108_D5_Pin);
	  configInput(KS108_D6_GPIO_Port,KS108_D6_Pin);
	  configInput(KS108_D7_GPIO_Port,KS108_D7_Pin);
  }
  else {
	  configOutput(KS108_D0_GPIO_Port,KS108_D0_Pin);
	  configOutput(KS108_D1_GPIO_Port,KS108_D1_Pin);
	  configOutput(KS108_D2_GPIO_Port,KS108_D2_Pin);
	  configOutput(KS108_D3_GPIO_Port,KS108_D3_Pin);
	  configOutput(KS108_D4_GPIO_Port,KS108_D4_Pin);
	  configOutput(KS108_D5_GPIO_Port,KS108_D5_Pin);
	  configOutput(KS108_D6_GPIO_Port,KS108_D6_Pin);
	  configOutput(KS108_D7_GPIO_Port,KS108_D7_Pin);

  }
}
//----- Functions -------------//
void KS108_SendCommand(const uint8_t Command, enum Chip_t Chip)
{
	//Check if busy
	if (Chip != Chip_All)
	{
		KS108_WaitBusy(Chip);
	}
	else
	{
		KS108_WaitBusy(Chip_1);
		KS108_WaitBusy(Chip_2);
	}

	
	HAL_GPIO_WritePin(KS108_RS_GPIO_Port,KS108_RS_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(KS108_RW_GPIO_Port,KS108_RW_Pin,GPIO_PIN_RESET);
	ChipSelect(Chip);
	
	KS108_Send(Command);

	ChipdeSelect(Chip);
}

void KS108_SendData(const uint8_t Data, enum Chip_t Chip)
{
	//Check if busy
	if (Chip != Chip_All)
	{
		KS108_WaitBusy(Chip);
	}
	else
	{
		KS108_WaitBusy(Chip_1);
		KS108_WaitBusy(Chip_2);
	}

	HAL_GPIO_WritePin(KS108_RS_GPIO_Port,KS108_RS_Pin,GPIO_PIN_SET);
	HAL_GPIO_WritePin(KS108_RW_GPIO_Port,KS108_RW_Pin,GPIO_PIN_RESET);
	ChipSelect(Chip);
	KS108_Send(__KS108.Mode == Non_Inverted ? Data : ~Data);
	ChipdeSelect(Chip);
	__KS108.X++;
	if (__KS108.X == (__KS108_Screen_Width / __KS108_Screen_Chips))
		__KS108_GotoX(__KS108.X);
	else if (__KS108.X >= __KS108_Screen_Width)
		__KS108.X = __KS108_Screen_Width - 1;
}

void KS108_Init(void)
{

	KS108_GotoXY(0, 0);
	__KS108.Mode = Non_Inverted;
	__KS108.X = __KS108.Y =0;
	KS108_Clear();
	configOutput(KS108_RS_GPIO_Port, KS108_RS_Pin);
	configOutput(KS108_RW_GPIO_Port, KS108_RW_Pin);
	configOutput(KS108_EN_GPIO_Port, KS108_EN_Pin);
	configOutput(KS108_CS1_GPIO_Port, KS108_CS1_Pin);
	configOutput(KS108_CS2_GPIO_Port, KS108_CS2_Pin);

    ChipdeSelect(Chip_All);
    data_pins_config(OUTPUTS);

	HAL_GPIO_WritePin(KS108_RS_GPIO_Port,KS108_RS_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(KS108_RW_GPIO_Port,KS108_RW_Pin,GPIO_PIN_RESET);
	HAL_GPIO_WritePin(KS108_EN_GPIO_Port,KS108_EN_Pin,GPIO_PIN_RESET);

	HAL_Delay(100);
	HAL_GPIO_WritePin(KS108_RST_GPIO_Port,KS108_RST_Pin,GPIO_PIN_RESET);
	HAL_Delay(10);
	HAL_GPIO_WritePin(KS108_RST_GPIO_Port,KS108_RST_Pin,GPIO_PIN_SET);
	HAL_Delay(50);

	KS108_SendCommand( __KS108_Command_On               , Chip_All );   // turn the display ON
	KS108_SendCommand( __KS108_Command_On               , Chip_All );   // turn the display ON
	KS108_SendCommand( __KS108_Command_On               , Chip_All );  // turn the display ON
	KS108_SendCommand( __KS108_Command_Display_Start | 0, Chip_All );  // set RAM start line to 0 (top of screen)
	KS108_SendCommand( __KS108_Command_Set_Page | 0     , Chip_All );  // set page address to 0
	KS108_SendCommand( __KS108_Command_Set_Address | 0  , Chip_All );  // set column address to 0



}

void KS108_Screen_Update(void)
{
	uint8_t i, j;
	
	for (j = 0 ; j < __KS108_Screen_Height ; j += __KS108_Screen_Line_Height)
	{
		__KS108_GotoX(0);
		__KS108_GotoY(j);
		for (i = 0 ; i < __KS108_Screen_Width ; i++)
			KS108_SendData(KS108_BufferRead(i, __KS108.Y), __KS108_XtoChip(i));
	}
}

void KS108_InvertMode(void)
{
	if (__KS108.Mode ==Inverted)
	{
		__KS108.Mode =Non_Inverted;
	}
	else
	{
		__KS108.Mode =Inverted;
	}
}

void KS108_Clear(void)
{
	KS108_FillScreen(__KS108.Mode == Non_Inverted ? WHITE : BLACK);
}

void KS108_ClearLine(const uint8_t Line)
{
	if (Line < __KS108_Screen_Lines)
	{
		uint8_t i, color;
		i = 0;
		color = __KS108.Mode == Non_Inverted ? WHITE : BLACK;

		KS108_GotoXY(0, Line * __KS108_Screen_Line_Height);
		for (i = 0 ; i < __KS108_Screen_Width ; i++)
			KS108_BufferWrite(i, __KS108.Y, color);
	}
}

void KS108_GotoX(const uint8_t X)
{
	if (X < __KS108_Screen_Width)
		__KS108.X = X;
}

void KS108_GotoY(const uint8_t Y)
{
	if (__KS108.Y < __KS108_Screen_Height)
		__KS108.Y = Y;
}

void KS108_GotoXY(const uint8_t X, const uint8_t Y)
{
	KS108_GotoX(X);
	KS108_GotoY(Y);
}

void KS108_GotoLine(const uint8_t Line)
{
	if (Line < __KS108_Screen_Lines)
		__KS108.Y = Line * __KS108_Screen_Line_Height;
}

uint8_t KS108_GetX(void)
{
	return __KS108.X;
}

uint8_t KS108_GetY(void)
{
	return __KS108.Y;
}

uint8_t KS108_GetLine(void)
{
	return (__KS108.Y / __KS108_Screen_Line_Height);
}

void KS108_SetPixel(const uint8_t X, const uint8_t Y, enum Color_t Color)
{
	uint8_t data = 0;
	
	//Goto to point
	KS108_GotoXY(X, Y);

//	//Read data
	data = KS108_BufferRead(__KS108.X, __KS108.Y);

	//Set pixel
	 if(Color == BLACK)
		 data |= 0x01 << (Y%8);	// set dot
	 else
		 data &= ~(0x01 << (Y%8));// clear dot

	//Sent data
	KS108_BufferWrite(__KS108.X, __KS108.Y, data);
	
}

void KS108_SetPixels(const uint8_t X1, uint8_t Y1, const uint8_t X2, const uint8_t Y2, enum Color_t Color)
{
	if ((X1 < __KS108_Screen_Width) && (X2 < __KS108_Screen_Width) &&
	(Y1 < __KS108_Screen_Height) && (Y2 < __KS108_Screen_Height))
	{
		uint8_t height, width, offset, mask, h, i, data;
		height = Y2 - Y1 + 1;
		width = X2 - X1 + 1;
		offset = Y1 % __KS108_Screen_Line_Height;
		Y1 -= offset;
		mask = 0xFF;
		data = 0;

		//Calculate mask for top fractioned region
		if (height <(__KS108_Screen_Line_Height - offset))
		{
			mask >>=(__KS108_Screen_Line_Height - height);
			h = height;
		}
		else
			h = __KS108_Screen_Line_Height - offset;
		mask <<= offset;

		//Draw fractional rows at the top of the region
		KS108_GotoXY(X1, Y1);
		for (i = 0 ; i < width ; i++)
		{
			//Read
			data = KS108_BufferRead(__KS108.X, __KS108.Y);
			//Mask
			data = ((Color == BLACK) ? (data | mask) : (data & ~mask));
			//Write
			KS108_BufferWrite(__KS108.X++, __KS108.Y, data);
		}

		//Full rows
		while ((h + __KS108_Screen_Line_Height) <= height)
		{
			h += __KS108_Screen_Line_Height;
			Y1 += __KS108_Screen_Line_Height;
			KS108_GotoXY(X1, Y1);
			for (i = 0 ; i < width ; i++)
				KS108_BufferWrite(__KS108.X++, __KS108.Y, Color);
		}

		//Fractional rows at the bottom of the region
		if (h < height)
		{
			mask = ~(0xFF << (height - h));
			KS108_GotoXY(X1, Y1 + __KS108_Screen_Line_Height);
			for (i = 0 ; i < width ; i++)
			{
				//Read
				data = KS108_BufferRead(__KS108.X, __KS108.Y);
				//Mask
				data = ((Color == BLACK) ? (data | mask) : (data & ~mask));
				//Write
				KS108_BufferWrite(__KS108.X++, __KS108.Y, data);
			}
		}
	}
}



//-------------------------------------------------
//--- Loads a Bitmap to KS108 ---//
void KS108_DrawBitmap(const unsigned char *Bitmap, unsigned char x4, unsigned char y4,unsigned char Width, unsigned char Height)
{
	uint16_t lines, bmpRead, bmpReadPrev;
	uint8_t x, y, y2, i, j, overflow, data, dataPrev;
	lines = bmpRead = bmpReadPrev = x = y = i = j = overflow = data = dataPrev = 0;
	KS108_GotoXY(x4, y4);
	//#1 - Save current position
	x = __KS108.X;
	y = y2 = __KS108.Y;

	//#2 - Read width - First two bytes
	data = __KS108.X + Width;														//"data" is used temporarily
	//If character exceed screen bounds, reduce
	if (data >= __KS108_Screen_Width)
		Width -= data - __KS108_Screen_Width;

	//#3 - Read height - Second two bytes - Convert to lines
	lines = (Height + __KS108_Screen_Line_Height - 1) / __KS108_Screen_Line_Height;	//lines = Ceiling(A/B) = (A+B-1)/B
	data = __KS108.Y / __KS108_Screen_Line_Height + lines;							//"data" is used temporarily
	//If bitmap exceed screen bounds, reduce
	if (data > __KS108_Screen_Lines)
		lines -= data - __KS108_Screen_Lines;

	//#4 - Calculate overflowing bits
	overflow = __KS108.Y % __KS108_Screen_Line_Height;

	//#5 - Print the character
	//Scan the lines needed
	for (j = 0 ; j < lines ; j++)
	{
		//Go to the start of the line
		KS108_GotoXY(x, y);

		//Update the indices for reading the line
		bmpRead = j * Width;
		bmpReadPrev = bmpRead - Width;		//Previous = 4 + (j - 1) * width = Current - width

		//Scan bytes of selected line
		for (i = 0 ; i < Width ; i++)
		{
			//Read byte
			data = Bitmap[bmpRead++];

			//Shift byte
			data <<= overflow;

			//Merge byte with previous one
			if (j > 0)
			{
				dataPrev = Bitmap[bmpReadPrev++];
				dataPrev >>= __KS108_Screen_Line_Height - overflow;
				data |= dataPrev;
			}

			//Send byte
			KS108_BufferWrite(__KS108.X++, __KS108.Y, data);
		}
			data = KS108_BufferRead(__KS108.X, __KS108.Y);
		KS108_BufferWrite(__KS108.X, __KS108.Y, data);

		//Increase line counter
		y += __KS108_Screen_Line_Height;
	}

	//#6 - Update last line, if needed
	if (lines > 1)
	{
		//Go to the start of the line
		KS108_GotoXY(x, y);

		//Update the index for reading the last printed line
		bmpReadPrev = (j - 1) * Width;

		//Scan bytes of selected line
		for (i = 0 ; i < Width ; i++)
		{
			//Read byte
			data = KS108_BufferRead(__KS108.X, __KS108.Y);
			dataPrev = Bitmap[bmpReadPrev++];
			dataPrev >>= __KS108_Screen_Line_Height - overflow;
			data |= dataPrev;
			KS108_BufferWrite(__KS108.X++, __KS108.Y, data);
		}
			data = KS108_BufferRead(__KS108.X, __KS108.Y);
			KS108_BufferWrite(__KS108.X++, __KS108.Y,data);
	}

	//Go to the upper-right corner of the printed bitmap
     KS108_GotoXY(KS108_GetX(), y2);
}


void KS108_DrawLine(uint8_t X1, uint8_t Y1, uint8_t X2, uint8_t Y2, enum Color_t Color)
{
	if ((X1 < __KS108_Screen_Width) && (X2 < __KS108_Screen_Width) &&
	(Y1 < __KS108_Screen_Height) && (Y2 < __KS108_Screen_Height))
	{
		if (X1 == X2)
			KS108_DrawVLine(Y1, Y2, X1, Color);
		else if (Y1 == Y2)
			KS108_DrawHLine(X1, X2, Y1, Color);
		else
		{
			uint8_t deltax, deltay, x, y, slope;
			int8_t error, ystep;
			slope = ((__KS108_AbsDiff(Y1, Y2) > __KS108_AbsDiff(X1,X2)) ? 1 : 0);
			if (slope)
			{
				//Swap x1, y1
				__KS108_Swap(X1, Y1);
				//Swap x2, y2
				__KS108_Swap(X2, Y2);
			}
			if (X1 > X2)
			{
				//Swap x1, x2
				__KS108_Swap(X1, X2);
				//Swap y1,y2
				__KS108_Swap(Y1, Y2);
			}
			
			deltax = X2 - X1;
			deltay = __KS108_AbsDiff(Y2, Y1);
			error = deltax / 2;
			y = Y1;
			ystep = ((Y1 < Y2) ? 1 : -1);
			
			for (x=X1 ; x<=X2 ; x++)
			{
				if (slope)
					KS108_SetPixel(y, x, Color);
				else
					KS108_SetPixel(x, y, Color);
				
				error -= deltay;
				if (error < 0)
				{
					y = y + ystep;
					error = error + deltax;
				}
			}
		}
	}
}

void KS108_DrawRectangle(const uint8_t X1, const uint8_t Y1, const uint8_t X2, const uint8_t Y2, enum Color_t Color)
{
	if ((X1 < __KS108_Screen_Width) && (X2 < __KS108_Screen_Width) &&
	(Y1 < __KS108_Screen_Height) && (Y2 < __KS108_Screen_Height))
	{
		KS108_DrawHLine(X1, X2, Y1, Color);
		KS108_DrawHLine(X1, X2, Y2, Color);
		KS108_DrawVLine(Y1, Y2, X1, Color);
		KS108_DrawVLine(Y1, Y2, X2, Color);
	}
}

void KS108_DrawRoundRectangle(const uint8_t X1, const uint8_t Y1, const uint8_t X2, const uint8_t Y2, const uint8_t Radius, enum Color_t Color)
{
	if ((X1<__KS108_Screen_Width) && (X2<__KS108_Screen_Width) &&
	(Y1<__KS108_Screen_Height) && (Y2<__KS108_Screen_Height))
	{

		int16_t tSwitch = 3 - 2 * Radius;
		uint8_t width, height, x, y;
		width = X2-X1;
		height = Y2-Y1;
		x = 0;
		y = Radius;

		//Draw perimeter
		KS108_DrawHLine(X1+Radius, X2-Radius, Y1, Color);	//Top
		KS108_DrawHLine(X1+Radius, X2-Radius, Y2, Color);	//Bottom
		KS108_DrawVLine(Y1+Radius, Y2-Radius, X1, Color);	//Left
		KS108_DrawVLine(Y1+Radius, Y2-Radius, X2, Color);	//Right
		
		while (x <= y)
		{
			//Upper left corner
			KS108_SetPixel(X1+Radius-x, Y1+Radius-y, Color);
			KS108_SetPixel(X1+Radius-y, Y1+Radius-x, Color);

			//Upper right corner
			KS108_SetPixel(X1+width-Radius+x, Y1+Radius-y, Color);
			KS108_SetPixel(X1+width-Radius+y, Y1+Radius-x, Color);

			//Lower left corner
			KS108_SetPixel(X1+Radius-x, Y1+height-Radius+y, Color);
			KS108_SetPixel(X1+Radius-y, Y1+height-Radius+x, Color);

			//Lower right corner
			KS108_SetPixel(X1+width-Radius+x, Y1+height-Radius+y, Color);
			KS108_SetPixel(X1+width-Radius+y, Y1+height-Radius+x, Color);

			if (tSwitch < 0)
				tSwitch += 4 * x + 6;
			else
			{
				tSwitch += 4 * (x - y) + 10;
				y--;
			}
			x++;
		}
	}
}

void KS108_DrawTriangle(const uint8_t X1, const uint8_t Y1, const uint8_t X2, const uint8_t Y2, const uint8_t X3, const uint8_t Y3, enum Color_t Color)
{
	if (((X1 < __KS108_Screen_Width) && (X2 < __KS108_Screen_Width) && (X3 < __KS108_Screen_Width) &&
		(Y1 < __KS108_Screen_Height) && (Y2 < __KS108_Screen_Height) && (Y3 < __KS108_Screen_Height)))
	{
		KS108_DrawLine(X1, Y1, X2, Y2, Color);
		KS108_DrawLine(X2, Y2, X3, Y3, Color);
		KS108_DrawLine(X3, Y3, X1, Y1, Color);
	}
};

void KS108_DrawCircle(const uint8_t CenterX, const uint8_t CenterY, const uint8_t Radius, enum Color_t Color)
{
	if (((CenterX + Radius) < __KS108_Screen_Width) && ((CenterY + Radius) < __KS108_Screen_Height))
	{
		uint8_t x, y;
		int16_t xChange, radiusError;
		uint16_t yChange;
		x = Radius;
		y = 0;
		xChange = 1 - 2 * Radius;
		yChange = 1;
		radiusError = 0;
		
		while (x >= y)
		{
			KS108_SetPixel(CenterX+x, CenterY+y, Color);
			KS108_SetPixel(CenterX-x, CenterY+y, Color);
			KS108_SetPixel(CenterX-x, CenterY-y, Color);
			KS108_SetPixel(CenterX+x, CenterY-y, Color);
			KS108_SetPixel(CenterX+y, CenterY+x, Color);
			KS108_SetPixel(CenterX-y, CenterY+x, Color);
			KS108_SetPixel(CenterX-y, CenterY-x, Color);
			KS108_SetPixel(CenterX+y, CenterY-x, Color);
			y++;
			radiusError += yChange;
			yChange += 2;
			if ((2 * radiusError + xChange) > 0)
			{
				x--;
				radiusError += xChange;
				xChange += 2;
			}
		}
	}
}

void KS108_FillScreen(enum Color_t Color)
{
	uint8_t i, j;

	for (j = 0 ; j < __KS108_Screen_Height ; j += __KS108_Screen_Line_Height)
		for (i = 0 ; i < __KS108_Screen_Width ; i++)
			KS108_BufferWrite(i, j, Color);
}

void KS108_FillRectangle(const uint8_t X1, const uint8_t Y1, const uint8_t X2, const uint8_t Y2, enum Color_t Color)
{
	KS108_SetPixels(X1, Y1, X2, Y2, Color);
}

void KS108_FillRoundRectangle(const uint8_t X1, const uint8_t Y1, const uint8_t X2, const uint8_t Y2, const uint8_t Radius, enum Color_t Color)
{
	if ((X1 < __KS108_Screen_Width) && (X2 < __KS108_Screen_Width) &&
	(Y1 < __KS108_Screen_Height) && (Y2 < __KS108_Screen_Height))
	{

		int16_t tSwitch = 3 - 2 * Radius;
		uint8_t width, height, x, y;
		width = X2 - X1;
		height = Y2 - Y1;
		x = 0;
		y = Radius;
		
		//Fill center block
		KS108_FillRectangle(X1+Radius, Y1, X2 - Radius, Y2, Color);
		
		while (x <= y)
		{
			//Left side
			KS108_DrawLine(
			X1 + Radius - x, Y1 + Radius - y,				//Upper left corner upper half
			X1 + Radius - x, Y1 + height - Radius + y,		//Lower left corner lower half
			Color);
			KS108_DrawLine(
			X1 + Radius - y, Y1 + Radius - x,					//Upper left corner lower half
			X1 + Radius - y, Y1 + height - Radius + x,			//Lower left corner upper half
			Color);

			//Right side
			KS108_DrawLine(
			X1 + width - Radius	+ x, Y1 + Radius - y,			//Upper right corner upper half
			X1 + width - Radius + x, Y1 + height - Radius + y,	//Lower right corner lower half
			Color);
			KS108_DrawLine(
			X1 + width - Radius + y, Y1 + Radius - x,			//Upper right corner lower half
			X1 + width - Radius + y, Y1 + height - Radius + x,	//Lower right corner upper half
			Color);

			if (tSwitch < 0)
			{
				tSwitch += 4 * x +6;
			}
			else
			{
				tSwitch += 4 * (x - y) + 10;
				y--;
			}
			x++;
		}
	}
}

void KS108_FillTriangle(uint8_t X1, uint8_t Y1, uint8_t X2, uint8_t y2, uint8_t X3, uint8_t Y3, enum Color_t Color)
{
	if (((X1 < __KS108_Screen_Width) && (X2 < __KS108_Screen_Width) && (X3 < __KS108_Screen_Width) &&
	(Y1 < __KS108_Screen_Height) && (y2 < __KS108_Screen_Height) && (Y3 < __KS108_Screen_Height)))
	{
		uint8_t sl, sx1, sx2;
		double m1, m2, m3;
		sl = sx1 = sx2 = m1 = m2 = m3 = 0;
		
		if (y2 > Y3)
		{
			__KS108_Swap(X2, X3);
			__KS108_Swap(y2, Y3);
		}
		if (Y1 > y2)
		{
			__KS108_Swap(X1, X2);
			__KS108_Swap(Y1, y2);
		}
		m1 = (double)(X1 - X2) / (Y1 - y2);
		m2 = (double)(X2 - X3) / (y2 - Y3);
		m3 = (double)(X3 - X1) / (Y3 - Y1);
		for(sl = Y1 ; sl <= y2 ; sl++)
		{
			sx1= m1 * (sl - Y1) + X1;
			sx2= m3 * (sl - Y1) + X1;
			if (sx1> sx2)
			__KS108_Swap(sx1, sx2);
			KS108_DrawLine(sx1, sl, sx2, sl, Color);
		}
		for (sl = y2 ; sl <= Y3 ; sl++)
		{
			sx1= m2 * (sl - Y3) + X3;
			sx2= m3 * (sl - Y1) + X1;
			if (sx1 > sx2)
				__KS108_Swap(sx1, sx2);
			KS108_DrawLine(sx1, sl, sx2, sl, Color);
		}
	}
}

void KS108_FillCircle(const uint8_t CenterX, const uint8_t CenterY, const uint8_t Radius, enum Color_t Color)
{
	if (((CenterX + Radius) < __KS108_Screen_Width) &&
	((CenterY + Radius) < __KS108_Screen_Height))
	{
		int8_t f, ddF_x, ddF_y;
		uint8_t  x, y;
		f = 1 - Radius;
		ddF_x = 1;
		ddF_y = -2 * Radius;
		x = 0;
		y = Radius;
		
		
		//Fill in the center between the two halves
		KS108_DrawLine(CenterX, CenterY - Radius, CenterX, CenterY + Radius, Color);

		while(x < y)
		{
			//ddF_x = 2 * x + 1;
			//ddF_y = -2 * y;
			//f = x*x + y*y - radius*radius + 2*x - y + 1;
			if (f >= 0)
			{
				y--;
				ddF_y += 2;
				f += ddF_y;
			}
			x++;
			ddF_x += 2;
			f += ddF_x;

			//Now draw vertical lines between the points on the circle rather than
			//draw the points of the circle. This draws lines between the
			//perimeter points on the upper and lower quadrants of the 2 halves of the circle.
			KS108_DrawVLine(CenterY + y, CenterY - y, CenterX + x, Color);
			KS108_DrawVLine(CenterY + y, CenterY - y, CenterX - x, Color);
			KS108_DrawVLine(CenterY + x, CenterY - x, CenterX + y, Color);
			KS108_DrawVLine(CenterY + x, CenterY - x, CenterX - y, Color);
		}
	}
}

void KS108_InvertScreen(void)
{
    for (uint16_t i = 0; i < __KS108_Screen_Width*__KS108_Screen_Height/8; i++)
    {
    	__KS108_Buffer[i] = ~__KS108_Buffer[i];
    }
}

void KS108_InvertRect(uint8_t X1, uint8_t Y1, uint8_t X2, uint8_t Y2)
{
	uint8_t width, height, offset, mask, h, i, data;

	width = X2 - X1 + 1;
	height = Y2 - Y1 + 1;
	offset = Y1 % __KS108_Screen_Line_Height;
	Y1 -= offset;
	mask = 0xFF;
	data = 0;

	//Calculate mask for top fractioned region
	if (height < (__KS108_Screen_Line_Height - offset))
	{
		mask >>= (__KS108_Screen_Line_Height - height);
		h = height;
	}
	else
		h = __KS108_Screen_Line_Height - offset;
	mask <<= offset;
	
	//Draw fractional rows at the top of the region
	KS108_GotoXY(X1, Y1);
	for (i = 0 ; i < width ; i++)
	{
		data = KS108_BufferRead(__KS108.X, __KS108.Y);
		data = ((~data) & mask) | (data & (~mask));
		KS108_BufferWrite(__KS108.X++, __KS108.Y, data);
	}

	//Full rows
	while ((h + __KS108_Screen_Line_Height) <= height)
	{
		h += __KS108_Screen_Line_Height;
		Y1 += __KS108_Screen_Line_Height;
		KS108_GotoXY(X1, Y1);
		
		for (i=0 ; i < width ; i++)
		{
			data = ~KS108_BufferRead(__KS108.X, __KS108.Y);
			KS108_BufferWrite(__KS108.X++, __KS108.Y, data);
		}
	}

	//Fractional rows at the bottom of the region
	if (h < height)
	{
		mask = ~(0xFF<<(height - h));
		KS108_GotoXY(X1, (Y1 + __KS108_Screen_Line_Height));

		for (i = 0 ; i < width ; i++)
		{
			data = KS108_BufferRead(__KS108.X, __KS108.Y);
			data = ((~data) & mask) | (data & (~mask));
			KS108_BufferWrite(__KS108.X++, __KS108.Y, data);
		}
	}
}


// scroll display buffer to the right by 's' pixels
void KS108_ScrollRight(uint8_t s)
{
  s &= 0x7F;
  while (s--) {
    for(uint8_t p = 0; p < 8; p++) {
      uint8_t msbyte = __KS108_Buffer[ ((p + 1) * __KS108_Screen_Width) - 1 ];
      for(uint8_t col = (__KS108_Screen_Width - 1); col > 0; col--) {
    	  __KS108_Buffer[ (p * __KS108_Screen_Width) + col ] = __KS108_Buffer[ (p * __KS108_Screen_Width) + col - 1 ];
      }
      __KS108_Buffer[ (p * __KS108_Screen_Width) ] = msbyte;
    }
  }
}
// scroll display buffer to the left by 's' pixels
void KS108_ScrollLeft(uint8_t s)
{
  s &= 0x7F;
  while (s--) {
    for(uint8_t p = 0; p < 8; p++) {
      uint8_t lsbyte = __KS108_Buffer[ p * __KS108_Screen_Width ];
      for(uint8_t col = 0; col < (__KS108_Screen_Width - 1); col++) {
    	  __KS108_Buffer[ (p * __KS108_Screen_Width) + col ] = __KS108_Buffer[ (p * __KS108_Screen_Width) + (col + 1) ];
      }
      __KS108_Buffer[ ((p + 1) * __KS108_Screen_Width) - 1 ] = lsbyte;
    }
  }
}
// scroll display buffer down by 's' pixels
void KS108_ScrollDown(uint8_t s)
{
  s &= 0x3F;
  while (s--) {
    for(uint8_t col = 0; col < __KS108_Screen_Width; col++) {
      uint8_t msbit = __KS108_Buffer[ (7 * __KS108_Screen_Width) + col ] & 0x80;  // save lcd buffer ms bit (very last bit in the display)
      for(uint8_t p = 7; p > 0; p--) {
    	 __KS108_Buffer[ (p * __KS108_Screen_Width) + col ] = (__KS108_Buffer[ (p * __KS108_Screen_Width) + col ] << 1);  // shift left by 1
        uint8_t p_msb = __KS108_Buffer[ ((p-1) * __KS108_Screen_Width) + col ] & 0x80;  // save page byte ms bit
        __KS108_Buffer[ (p * __KS108_Screen_Width) + col ] |= (p_msb >> 7);  // update page byte ls bit
      }
      // first page byte update
      __KS108_Buffer[col] = (__KS108_Buffer[col] << 1);
      __KS108_Buffer[col] |= (msbit >> 7);
    }
  }
}
// scroll display buffer up by 's' pixels
void KS108_ScrollUp(uint8_t s)
{
  s &= 0x3F;
  while (s--) {
    for(uint8_t col = 0; col < __KS108_Screen_Width; col++) {
      uint8_t lsbit = __KS108_Buffer[col] & 0x01;  // save lcd buffer ls bit (very first bit in the display)
      for(uint8_t p = 0; p < 7; p++) {
    	  __KS108_Buffer[ (p * __KS108_Screen_Width) + col ] = (__KS108_Buffer[ (p * __KS108_Screen_Width) + col ] >> 1);  // shift right by 1
        uint8_t p_lsb = __KS108_Buffer[ ((p+1) * __KS108_Screen_Width) + col ] & 0x01;  // save page byte ls bit
        __KS108_Buffer[ (p * __KS108_Screen_Width) + col ] |= (p_lsb << 7);  // update page byte ls bit
      }
      // first page byte update
      __KS108_Buffer[ (7 * __KS108_Screen_Width) + col ] = (__KS108_Buffer[ (7 * __KS108_Screen_Width) + col ] >> 1);
      __KS108_Buffer[ (7 * __KS108_Screen_Width) + col ] |= (lsbit << 7);
    }
  }
}





void KS108_Send(const uint8_t command)
{
	if (pin_dir != OUTPUTS)
	    data_pins_config(OUTPUTS);

	    HAL_GPIO_WritePin(KS108_D0_GPIO_Port,KS108_D0_Pin,(command & 0X01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
		HAL_GPIO_WritePin(KS108_D1_GPIO_Port,KS108_D1_Pin,(command & 0X02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
		HAL_GPIO_WritePin(KS108_D2_GPIO_Port,KS108_D2_Pin,(command & 0X04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
		HAL_GPIO_WritePin(KS108_D3_GPIO_Port,KS108_D3_Pin,(command & 0X08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
		HAL_GPIO_WritePin(KS108_D4_GPIO_Port,KS108_D4_Pin,(command & 0X10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
		HAL_GPIO_WritePin(KS108_D5_GPIO_Port,KS108_D5_Pin,(command & 0X20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
		HAL_GPIO_WritePin(KS108_D6_GPIO_Port,KS108_D6_Pin,(command & 0X40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
		HAL_GPIO_WritePin(KS108_D7_GPIO_Port,KS108_D7_Pin,(command & 0X80) ? GPIO_PIN_SET : GPIO_PIN_RESET);

	Pulse_En();
}

void KS108_WaitBusy(enum Chip_t Chip)
{
	//_delay_us(2);
	  if (Chip != Chip_All) {
	    while ( getStatus(Chip) & 0x80 ) ;
	  }
	  else {
	    while ( getStatus(Chip_1) & 0x80 ) ;    // wait for chip 1 to be ready
	    while ( getStatus(Chip_2) & 0x80 ) ;  // wait for chip 2 to be ready

	  }
}

// read the status register of 1 specified KS0108 chip
// returns 8-bit number with:
// bit 7:    0 - ready   1 - busy
// bit 5:    0 - on      1 - off
// bit 4:    0 - normal  1 - reset
// bit 6 & bits 3-0:  all 0's
uint8_t getStatus(enum Chip_t Chip)
{
  if (pin_dir == OUTPUTS)
    data_pins_config(INPUTS);

  HAL_GPIO_WritePin(KS108_RS_GPIO_Port,KS108_RS_Pin,GPIO_PIN_RESET);
  HAL_GPIO_WritePin(KS108_RW_GPIO_Port,KS108_RW_Pin,GPIO_PIN_SET);
  ChipSelect(Chip);

  HAL_GPIO_WritePin(KS108_EN_GPIO_Port,KS108_EN_Pin,GPIO_PIN_SET);   // raise enable pin for at least 320 ns
  _delay_us();

  uint8_t d = read_byte();

  HAL_GPIO_WritePin(KS108_EN_GPIO_Port,KS108_EN_Pin,GPIO_PIN_RESET);
  ChipdeSelect(Chip);
  return d;
}

// read & return one byte from DB0 --> DB7 pins
uint8_t read_byte(void)
{
  uint8_t _byte_ = 0;

  _byte_= HAL_GPIO_ReadPin(KS108_D0_GPIO_Port,KS108_D0_Pin) ? (_byte_ | 0x01) : (_byte_ & ~0x01);
  _byte_= HAL_GPIO_ReadPin(KS108_D1_GPIO_Port,KS108_D1_Pin) ? (_byte_ | 0x02) : (_byte_ & ~0x02);
  _byte_= HAL_GPIO_ReadPin(KS108_D2_GPIO_Port,KS108_D2_Pin) ? (_byte_ | 0x04) : (_byte_ & ~0x04);
  _byte_= HAL_GPIO_ReadPin(KS108_D3_GPIO_Port,KS108_D3_Pin) ? (_byte_ | 0x08) : (_byte_ & ~0x08);
  _byte_= HAL_GPIO_ReadPin(KS108_D4_GPIO_Port,KS108_D4_Pin) ? (_byte_ | 0x10) : (_byte_ & ~0x10);
  _byte_= HAL_GPIO_ReadPin(KS108_D5_GPIO_Port,KS108_D5_Pin) ? (_byte_ | 0x20) : (_byte_ & ~0x20);
  _byte_= HAL_GPIO_ReadPin(KS108_D6_GPIO_Port,KS108_D6_Pin) ? (_byte_ | 0x40) : (_byte_ & ~0x40);
  _byte_= HAL_GPIO_ReadPin(KS108_D7_GPIO_Port,KS108_D7_Pin) ? (_byte_ | 0x80) : (_byte_ & ~0x80);

  return _byte_;
}

void KS108_BufferWrite(const uint8_t X, const uint8_t Y, const uint8_t Data)
{
	__KS108_Buffer[X + (Y / 8) * __KS108_Screen_Width] = Data;
}

uint8_t KS108_BufferRead(const uint8_t X, const uint8_t Y)
{
	return (__KS108_Buffer[X + (Y / 8) * __KS108_Screen_Width]);
}



void ChipSelect(enum Chip_t Chip)
{
  switch (Chip) {
    case Chip_1:HAL_GPIO_WritePin(KS108_CS1_GPIO_Port,KS108_CS1_Pin,__KS108_ChipSelectActive);break;
    case Chip_2:HAL_GPIO_WritePin(KS108_CS2_GPIO_Port,KS108_CS2_Pin,__KS108_ChipSelectActive);break;
    case Chip_All:
      HAL_GPIO_WritePin(KS108_CS1_GPIO_Port,KS108_CS1_Pin,__KS108_ChipSelectActive);
      HAL_GPIO_WritePin(KS108_CS2_GPIO_Port,KS108_CS2_Pin,__KS108_ChipSelectActive);
  }
}

void ChipdeSelect(enum Chip_t Chip)
{
  switch (Chip) {

    case Chip_1:
      HAL_GPIO_WritePin(KS108_CS1_GPIO_Port,KS108_CS1_Pin,!__KS108_ChipSelectActive);
      break;
    case Chip_2:
    	HAL_GPIO_WritePin(KS108_CS2_GPIO_Port,KS108_CS2_Pin,!__KS108_ChipSelectActive);
      break;
    case Chip_All:
      HAL_GPIO_WritePin(KS108_CS1_GPIO_Port,KS108_CS1_Pin,!__KS108_ChipSelectActive);
      HAL_GPIO_WritePin(KS108_CS2_GPIO_Port,KS108_CS2_Pin,!__KS108_ChipSelectActive);


  }
}

void __KS108_GotoX(const uint8_t X)
{
	if (X < __KS108_Screen_Width)
	{
		uint8_t chip, cmd;
		
		//Update command
		chip = __KS108_XtoChip(X);
		cmd = ((chip == Chip_1) ? (__KS108_Command_Set_Address | X) : (__KS108_Command_Set_Address | (X - __KS108_Screen_Width / __KS108_Screen_Chips)));
		
		//Update tracker
		__KS108.X = X;
		
		//Send command
		KS108_SendCommand(cmd, chip);
	}
}

void __KS108_GotoY(const uint8_t Y)
{
	if (Y < __KS108_Screen_Height)
	{
		uint8_t cmd;
		
		//Update command
		cmd = __KS108_Command_Set_Page | (Y / __KS108_Screen_Line_Height);
				
		//Update tracker
		__KS108.Y = Y;
		
		//Send command
		KS108_SendCommand(cmd, Chip_All);
	}
}

void KS108_DrawHLine(uint8_t X1, uint8_t X2, const uint8_t Y, enum Color_t Color)
{
	if (X1 > X2)
		__KS108_Swap(X1, X2);
	
	while (X1 <= X2)
	{
		KS108_SetPixel(X1, Y, Color);
		X1++;
	}
}

void KS108_DrawVLine(uint8_t Y1, uint8_t Y2, const uint8_t X, enum Color_t Color)
{
	if (Y1 > Y2)
		__KS108_Swap(Y1, Y2);

	KS108_SetPixels(X, Y1, X, Y2, Color);
}


void Pulse_En(void)
{
	HAL_GPIO_WritePin(KS108_EN_GPIO_Port,KS108_EN_Pin,GPIO_PIN_SET);
	_delay_us();
	HAL_GPIO_WritePin(KS108_EN_GPIO_Port,KS108_EN_Pin,GPIO_PIN_RESET);
}

void _delay_us(void)
{
	for(uint8_t i = (SYSTEM_CORE_CLOCK* 2); i > 0; i--)
	{
		__ASM("NOP");
	}
}
