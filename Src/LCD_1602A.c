/*
 * LCD_1602A.c
 *
 *  Created on: May 9, 2026
 *      Author: rsjas
 */

#include "LCD_1602A.h"

static void HAL_LCD1602A_writePins(LCD1602A_HandleDef * LCD1602A_Handle, uint8_t RSval, uint8_t RWval, uint8_t DBval);
static void HAL_LCD1602A_ReadyToSend(LCD1602A_HandleDef * LCD1602A_Handle);

/**
  * @brief  Initialize the device
  * @note	Only call this function after the device is power on and the GPIO pins for the MCU is initialize.
  * 		All the pins must be output mode with 0V.
  * @param  Handle structure for LCD1602A
  * @retval None
  */
void HAL_LCD1602A_Init(LCD1602A_HandleDef * LCD1602A_Handle){

	HAL_LCD1602A_msp(LCD1602A_Handle);

	HAL_LCD1602A_Delay(15000);

	HAL_LCD1602A_SendInstr(LCD1602A_Handle, LCD1602A_Init);
	HAL_LCD1602A_SendInstr(LCD1602A_Handle, LCD1602A_Init);
	HAL_LCD1602A_SendInstr(LCD1602A_Handle, LCD1602A_Init);

	if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_8Bits){
		HAL_LCD1602A_SendInstr(LCD1602A_Handle, LCD1602A_FunctionSet);
	}
	else{
		HAL_LCD1602A_SendInstr(LCD1602A_Handle, LCD1602A_FunctionSet_04Bits);

		HAL_LCD1602A_SendInstr(LCD1602A_Handle, LCD1602A_FunctionSet);

		HAL_LCD1602A_SendInstr(LCD1602A_Handle, LCD1602A_DisplayOff);

		HAL_LCD1602A_SendInstr(LCD1602A_Handle, LCD1602A_DisplayClear);

		HAL_LCD1602A_SendInstr(LCD1602A_Handle, LCD1602A_EnModeSet);

		HAL_LCD1602A_SendInstr(LCD1602A_Handle, LCD1602A_DisplayOn);


	}

}

/**
  * @brief  Send the instruction to the device
  * @param  Handle structure for LCD1602A
  * @param  Instruction code
  * 		This parameter can be any value of @ref LCD1602A_InstrCode in LCD_1602A.h
  * @retval None
  */
void HAL_LCD1602A_SendInstr(LCD1602A_HandleDef * LCD1602A_Handle, LCD1602A_InstrCode code){
	uint8_t DB = 0;
	if(code == LCD1602A_Init){

		DB = 0b00110000;

		HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
		HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
		HAL_LCD1602A_Delay(5000);
	}
	else if (code == LCD1602A_FunctionSet_04Bits){
		DB = 0b00100000;

		HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
		HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
		HAL_LCD1602A_Delay(40);
	}
	else if (code == LCD1602A_FunctionSet){
		if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){

			DB = 0b00100000;

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

			DB = 0x00;
			DB |= (LCD1602A_Handle->LCD1602A_TypeDef.DisplayLine << 0x07);
			DB |= (LCD1602A_Handle->LCD1602A_TypeDef.DisplayFont << 0x06);

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		else{
			DB = 0b00110000;
			DB |= (LCD1602A_Handle->LCD1602A_TypeDef.DisplayLine << 0x03);
			DB |= (LCD1602A_Handle->LCD1602A_TypeDef.DisplayFont << 0x02);

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
		}
		HAL_LCD1602A_Delay(40);
	}
	else if (code == LCD1602A_DisplayClear){
		if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){


			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

			DB = 0b00010000;

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		else{
			DB = 0x01;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		HAL_LCD1602A_Delay(40);
	}
	else if (code == LCD1602A_DisplayOff){
		if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){


			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

			DB = 0b10000000;

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		else{
			DB = 0b00001000;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		HAL_LCD1602A_Delay(40);
	}
	else if (code == LCD1602A_EnModeSet){
		if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){


			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

			DB = 0b01000000;
			DB |= ((LCD1602A_Handle->LCD1602A_TypeDef.EnModeState >> 0x01) << 0x05);
			DB |= ((LCD1602A_Handle->LCD1602A_TypeDef.EnModeState & 0x01) << 0x04);

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		else{

			DB = 0b00000100;
			DB |= ((LCD1602A_Handle->LCD1602A_TypeDef.EnModeState >> 0x01) << 0x01);
			DB |= ((LCD1602A_Handle->LCD1602A_TypeDef.EnModeState & 0x01) << 0x00);

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
		}
		HAL_LCD1602A_Delay(40);
	}
	else if (code == LCD1602A_DisplayOn || code == LCD1602A_SetCursor){
		if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){


			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

			DB = 0b11000000;
			DB |= ((LCD1602A_Handle->LCD1602A_TypeDef.CursorState >> 0x01) << 0x05);
			DB |= ((LCD1602A_Handle->LCD1602A_TypeDef.CursorState & 0x01) << 0x04);

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		else{

			DB = 0b00001100;
			DB |= ((LCD1602A_Handle->LCD1602A_TypeDef.CursorState >> 0x01) << 0x01);
			DB |= ((LCD1602A_Handle->LCD1602A_TypeDef.CursorState & 0x01) << 0x00);

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
		}
		HAL_LCD1602A_Delay(40);
	}
	else if (code == LCD1602A_ReturnHome){
		if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){


			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

			DB = 0b00100000;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		else{
			DB |= 0b00000010;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
		}
		HAL_LCD1602A_Delay(16000);
	}
	else if (code == LCD1602A_DisplayShiftLeft){
		if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){
			DB = 0b00010000;

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

			DB = 0b10000000;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		else{
			DB = 0b00011000;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
		}
		HAL_LCD1602A_Delay(40);
	}
	else if (code == LCD1602A_DisplayShiftRight){
		if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){
			DB = 0b00010000;

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

			DB = 0b11000000;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		else{
			DB = 0b00011100;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
		}
		HAL_LCD1602A_Delay(40);
	}
	else if (code == LCD1602A_CursorShiftLeft){
		if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){
			DB = 0b00010000;

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

			DB = 0b00000000;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		else{
			DB = 0b00010000;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
		}
		HAL_LCD1602A_Delay(40);
	}
	else if (code == LCD1602A_CursorShiftRight){
		if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){
			DB = 0b00010000;

			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

			DB = 0b00000100;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		}
		else{
			DB = 0b00010100;
			HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, DB);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
		}
		HAL_LCD1602A_Delay(40);
	}

}
/**
  * @brief  Write to the LCD's DDRAM or CGRAM at the address specifier by the AC(Address Counter).
  * @note	To write into CG or DDRAM is determined by the previous specification of the CGRAM or DDRAM
  * 		address setting.
  * 		After a write, the address is automatically incremented or decremented by 1 according
  * 		to entry mode. The entry mode also determines the display shift.
  *
  * 		After reset, AC will contain DDRAM address
  *
  *
  * @param  The LCD1602A Handle structure
  * @param  Address of the data buffer
  * @param 	Length of the data
  * @retval none
  */
void HAL_LCD1602A_Write(LCD1602A_HandleDef * LCD1602A_Handle, uint8_t * buffer, uint8_t len){



	if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_8Bits){
		for (int i=0 ; i< len ; i ++){
			HAL_LCD1602A_writePins(LCD1602A_Handle, 1, 0, *buffer);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
			HAL_LCD1602A_Delay(50);
			buffer++;
		}
	}
	else{

		for (int i=0 ; i< len ; i ++){
			HAL_LCD1602A_writePins(LCD1602A_Handle, 1, 0, *buffer);
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
			HAL_LCD1602A_writePins(LCD1602A_Handle, 1, 0, (*buffer << 0x04));
			HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
			HAL_LCD1602A_Delay(50);
			buffer++;
		}
	}

}
/**
  * @brief  Wait some delay
  * @note	This function is simply a loop simulating a delay. This is not good practice.
  * 		Use a real timer to generate a delay so that you can redefine this function.
  * @param  The waiting time. It is  measured on microseconds (us)
  * @retval none
  */
void __attribute__((weak)) HAL_LCD1602A_Delay(uint32_t timeDelay){
	for(int i=0 ; i < (16 * timeDelay); i++);
}

/**
  * @brief  LCD1602A MSP
  * @note	This function must be redefined to initialize the LCD1602A_GPIOPinsDef.
  * @param  GPIO pins structure
  * @retval none
  */
void __attribute__((weak))  HAL_LCD1602A_msp(LCD1602A_HandleDef * LCD1602A_HandleDef){
	while(1);
}

/**
  * @brief  Write the output of the GPIO pins
  * @param  LCD1602A Handle structure
  * @param  Value of RS
  * @param  Value of RW
  * @param  Value of DBPins[]
  * @retval none
  *
  */
static void HAL_LCD1602A_writePins(LCD1602A_HandleDef * LCD1602A_Handle, uint8_t RSval, uint8_t RWval, uint8_t DBval){
	uint8_t RSShift = LCD1602A_Handle->LCD1602A_GPIOPins.RSPin;
	uint8_t RWShift = LCD1602A_Handle->LCD1602A_GPIOPins.RWPin;

	(*(LCD1602A_Handle->LCD1602A_GPIOPins.GPIOx)) &= ~(1 <<  RSShift);
	(*(LCD1602A_Handle->LCD1602A_GPIOPins.GPIOx)) |= (RSval <<  RSShift);


	(*(LCD1602A_Handle->LCD1602A_GPIOPins.GPIOx)) &= ~(1 <<  RWShift);
	(*(LCD1602A_Handle->LCD1602A_GPIOPins.GPIOx)) |= (RWval <<  RWShift);
	for(int i=0 ; i <4; i++){

		if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_8Bits){
			(*(LCD1602A_Handle->LCD1602A_GPIOPins.GPIOx)) &= ~(1 <<  LCD1602A_Handle->LCD1602A_GPIOPins.DBPins[i]);
			(*(LCD1602A_Handle->LCD1602A_GPIOPins.GPIOx)) |= (((DBval >> i) & 0x01) <<  LCD1602A_Handle->LCD1602A_GPIOPins.DBPins[i]);
		}

		//*(LCD1602A_Handle->LCD1602A_GPIOPins->DBPins[i]) = ((DBval >> i) & 0x01);
		(*(LCD1602A_Handle->LCD1602A_GPIOPins.GPIOx)) &= ~(1 <<  LCD1602A_Handle->LCD1602A_GPIOPins.DBPins[i+4]);
		(*(LCD1602A_Handle->LCD1602A_GPIOPins.GPIOx)) |= (((DBval >> (i+4)) & 0x01) <<  LCD1602A_Handle->LCD1602A_GPIOPins.DBPins[i+4]);
	}
}

/**
  * @brief  Trigger the pin Enable of the LCD
  * @param  LCD1602A Handle structure
  * @retval none
  */
static void HAL_LCD1602A_ReadyToSend(LCD1602A_HandleDef * LCD1602A_Handle){
	uint8_t EShift = LCD1602A_Handle->LCD1602A_GPIOPins.EPin;
	(*(LCD1602A_Handle->LCD1602A_GPIOPins.GPIOx)) |= (1 <<  EShift);
	HAL_LCD1602A_Delay(230);
	(*(LCD1602A_Handle->LCD1602A_GPIOPins.GPIOx)) &= ~(1 <<  EShift);
}

/**
  * @brief  Sets the DDRAM address binary AAAAAAA into the address counter(AC)
  * @note	Data is then written to or read from the MPU for DDRAM.
  * 		However, when display line is 1, AAAAAAA can be 0x00 to 0x4F. When display line is 2,
  * 		AAAAAAA can be 0x00 to 0x27 for the first line, and 0x40 to 0x67 for the second line
  * @param  LCD1602A Handle structure
  * @param  Address of the DDRAM: The first 7 least significant bits.
  * @retval none
  */
void HAL_LCD1602A_SetDDRAM(LCD1602A_HandleDef * LCD1602A_Handle, uint8_t  buffer){

	buffer |= (1 << 7);
	if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){
		HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, buffer);
		HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		buffer = buffer << 4;

		HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, buffer);
		HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
	}
	else{
		HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, buffer);
		HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
	}

	HAL_LCD1602A_Delay(40);
}

/**
  * @brief  Sets the CGRAM address binary AAAAAA into the address counter(AC)
  * @note	Data is then written to or read from the MPU for CGRAM.
  * 		The possible addresses are from 0x00 to 0x3F.
  * 		For a 5*8 display font, the 3 most significants bits represent one character, while the
  * 		remaining 3 bits represent each line to form the character. And for a 5*10 display font, the
  * 		2 most significants bits represent one character, while the remaining 4 bits represent each line to form the character.
  * @param  LCD1602A Handle structure
  * @param  Address of the DDRAM: The first 6 least significant bits.
  * @retval none
  */
void HAL_LCD1602A_SetCGRAM(LCD1602A_HandleDef * LCD1602A_Handle, uint8_t  buffer){

	buffer |= (1 << 6);
	buffer &= ~(1 << 7);
	if(LCD1602A_Handle->LCD1602A_TypeDef.DataLength == LCD1602A_DataLength_4Bits){
		HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, buffer);
		HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);

		buffer = buffer << 4;

		HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, buffer);
		HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
	}
	else{
		HAL_LCD1602A_writePins(LCD1602A_Handle, 0, 0, buffer);
		HAL_LCD1602A_ReadyToSend(LCD1602A_Handle);
	}

	HAL_LCD1602A_Delay(40);

}



