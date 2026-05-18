/**
  ******************************************************************************
  * @file    LCD_1602A.h
  * @author  Rakotondrabe Miora Fanomezana
  * @brief   Header file of LCD 1602A HAL peripheral
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  *
  ******************************************************************************
  */

#ifndef LCD_1602A_INC_LCD_1602A_H_
#define LCD_1602A_INC_LCD_1602A_H_

#include<stdint.h>
#include<string.h>

/**
  * @brief LCD Init structure definition
  */

typedef struct{
	uint8_t DataLength;		/*!< Specifies the interface data length.
								 This parameter can be any value of @ref LCD1602A_DataLenght_type>*/

	uint8_t DisplayFont;	/*!< Sets the character font.
								 This parameter can be any value of @ref LCD1602A_DisplayFont_type>*/

	uint8_t DisplayLine;	/*!< Sets the number of display lines.
								 This parameter can be any value of @ref LCD1602A_DisplayLines_type>*/

	uint8_t BFState;		/*!< Sets the Busy Flag state.
								 This parameter can be any value of @ref LCD1602A_BFState_type>*/

	uint8_t CursorState;	/*!< Specifies the cursor state.
								 This parameter can be any value of @ref LCD1602A_CursorState_type>*/

	uint8_t EnModeState; /*! < Configures the automatic behavior of the cursor/display after a read/write operation.
								  This parameter can be any value of @ref LCD1602A_EnModeState_type>*/

}LCD1602A_InitTypeDef;

/*
 * @brief LCD GPIO pin structure.
 * 		  This structure will contain the address of GPIOx output used by the device and all the pins.
 * @note		This structure must be initialized by the user.
 * 				The function @ref void LCD1602A_msp(LCD1602A_GPIOPinsDef * LCD1602A_GPIOPins); must be override for this purpose.
 * */

typedef struct{
	uint32_t * GPIOx;		/*! Address of the GPIOx. output >*/
	uint8_t  RSPin;			/*! <pin number for Selecting mode register. >*/
	uint8_t  RWPin;			/*! <pin number for Read and Write register. > */
	uint8_t  EPin;			/*! <pin number for Enable register. >*/
	uint8_t  DBPins[8];		/*! <pins numbers for data bus register. >
								@note if 4 bits display length is selected, only DB[4] to DB[7] will be used*/

}LCD1602A_GPIOPinsDef;

/*
 * @brief LCD Handle structure
 * */

typedef struct{
	LCD1602A_InitTypeDef LCD1602A_TypeDef;
	LCD1602A_GPIOPinsDef  LCD1602A_GPIOPins;

}LCD1602A_HandleDef;

/*
 * @defgroup LCD1602A_DataLength_type LCD1602A Data Length type
 * */
#define LCD1602A_DataLength_4Bits		0x00U
#define LCD1602A_DataLength_8Bits		0x01U

/*
 * @defgroup LCD1602A_DisplayFont_type LCD1602A Display Font type
 * */
#define LCD1602A_DisplayFont_5_8			0x00U	/*! <5 x 8 dots>*/
#define LCD1602A_DisplayFont_5_10			0x01U	/*! <5 x 10 dots>*/

/*
 * @defgroup LCD1602A_DisplayLine_type LCD1602A Display Line type
 * @note 	If the display font value is 5 x 10 dots, the display line value will be automatically 1 line
 * */
#define LCD1602A_DisplayLine_1line			0x00U
#define LCD1602A_DisplayLine_2lines			0x01U

/*
 * @defgroup LCD1602A_BFState_type LCD1602A Busy Flag State
 * */
#define LCD1602A_BFState_OFF				0x00U
#define LCD1602A_BFState_ON					0x01U

/*
 * @defgroup LCD1602A_CursorState_type LCD1602A Cursor State
 * */
#define LCD1602A_CursorState_OFF			0x00U
#define LCD1602A_CursorState_ON_Blink		0x03U
#define LCD1602A_CursorState_ON_NoBlink		0x02U

/*
 * @defgroup LCD1602A_EnModeState_type LCD1602A Entry Mode State
 * */
#define LCD1602A_EnModeState_Inc_NoDS		0x02U	/*! <Increment the cursor but the display will no shift>*/
#define LCD1602A_EnModeState_Inc_DS			0x03U	/*! <Increment the cursor and the display will shift to the left>*/
#define LCD1602A_EnModeState_Decr_NoDS		0x00U   /*! <Decrement the cursor but the display will no shift>*/
#define LCD1602A_EnModeState_Decr_DS		0x01U	/*! <Decrement the cursor and the display will shift to the right>*/


typedef enum{
	LCD1602A_Init = 0x00,
	LCD1602A_FunctionSet_04Bits = 0x01,
	LCD1602A_FunctionSet = 0x02,
	LCD1602A_DisplayOff = 0x03,
	LCD1602A_DisplayOn = 0x04,
	LCD1602A_SetCursor = 0x04,
	LCD1602A_DisplayClear = 0x05,
	LCD1602A_EnModeSet = 0x06,
	LCD1602A_ReturnHome = 0x07,
	LCD1602A_DisplayShiftLeft = 0x08,
	LCD1602A_DisplayShiftRight = 0x09,
	LCD1602A_CursorShiftLeft = 0x0A,
	LCD1602A_CursorShiftRight = 0x0B,

}LCD1602A_InstrCode;

/******************************************************************************************
 *								APIs supported by this driver
 *		 For more information about the APIs check the function definitions
 ******************************************************************************************/

/*Initialization and de-initialization functions*****************************/

void HAL_LCD1602A_Init(LCD1602A_HandleDef * LCD1602A_Handle);
void HAL_LCD1602A_DeInit(LCD1602A_HandleDef * LCD1602A_Handle);

/* Send instruction and write data*/
void HAL_LCD1602A_SendInstr(LCD1602A_HandleDef * LCD1602A_Handle, LCD1602A_InstrCode code);
void HAL_LCD1602A_Write(LCD1602A_HandleDef * LCD1602A_Handle, uint8_t * buffer, uint8_t len);
void HAL_LCD1602A_SetCGRAM(LCD1602A_HandleDef * LCD1602A_Handle, uint8_t  buffer);
void HAL_LCD1602A_SetDDRAM(LCD1602A_HandleDef * LCD1602A_Handle, uint8_t  buffer);

/* Other Peripheral Control APIs*/
void HAL_LCD1602A_Delay(uint32_t timeDelay);
void HAL_LCD1602A_msp(LCD1602A_HandleDef * LCD1602A_HandleDef);



#endif /* LCD_1602A_INC_LCD_1602A_H_ */
