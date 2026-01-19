/*  BEGIN_FILE_HDR
******************************************Copyright(C)*****************************************
*
*                                       YKXH  Technology
*
***********************************File Info***************************************************
*   File Name       @: Compiler.h
************************************************************************************************
*   Project/Product @: 
*   Title           @: 
*   Author          @: zhongliang.Yang 
************************************************************************************************
*   Description     @:This is common module for different driver
*
************************************************************************************************
*   Limitations     @: None
*
************************************************************************************************
*
************************************************************************************************
*   Revision History:
* 
*   Version     Date          Initials           CR#         Descriptions
*   --------    -----------   ----------------   --------    -----------------------
*   1.0         2018/05/29    zhongliang.yang    N/A         Original 
*   1.1         xxxx/xx/xx    xxxxx              N/A         xxxxxxxx 
*     
************************************************************************************************
* END_FILE_HDR*/

#ifndef COMPILER_H
#define COMPILER_H

/* [COMPILER010] The compiler */
#define _WINDRIVER (DIAB)_C_PPCE200WR_
/* [COMPILER043] Published information : sample */
/*******************************************************************************
*   Macro 
*******************************************************************************/
#define COMPILER_VENDOR_ID (11U)
/* AUTOSAR Software Specification Version Information */
#define COMPILER_AR_MAJOR_VERSION (4U)
#define COMPILER_AR_MINOR_VERSION (2U)
#define COMPILER_AR_PATCH_VERSION (2U)
/* Component Version Information */
#define COMPILER_SW_MAJOR_VERSION (0U)
#define COMPILER_SW_MINOR_VERSION (0U)
#define COMPILER_SW_PATCH_VERSION (0U)
/* AUTOMATIC used for the declaration of local pointers */
//#include <Compiler_Cfg.h>
#include "Compiler_Cfg_yk.h"

#define AUTOMATIC  /* [COMPILER046] [COMPILER036] Used for local non static variables */
#define TYPEDEF  /* [COMPILER059] Type definitions where no memory qualifier can be specified. */
#define LIN_APPL_VAR
#define LIN_VAR_NOINIT
#define LIN_VAR_ZERO_INIT
#define LIN_CODE
#define LIN_VAR_REGS
#define LIN_PBCFG
#define LIN_CODE_ISR
#define DIO_CODE
#define DIO_APPL_CONST
#define DIO_CONST
#define RTE_CODE
#define STATIC static /* COMPILER049 */
/*NULL_PTR define with a void pointer to zero definition*/
#ifndef NULL_PTR
	#define NULL_PTR ((void *)0) /* [COMPILER051] */
#endif
/*_INLINE_ define for abstraction of the keyword inline */
/* These macro are empty because we dont suggest to use inline */
#define INLINE  /* [COMPILER057] */
#define LOCAL_INLINE  /* [COMPILER060] */
/* FUNC macro for the declaration and definition of functions, that ensures 
   correct syntax of function declarations
   rettype     return type of the function
   memclass    classification of the function itself*/
#define FUNC(rettype, memclass) rettype memclass /* [COMPILER001] */
/* P2VAR macro for the declaration and definition of pointers in RAM, 
   pointing to variables
   ptrtype     type of the referenced variable memclass
   memclass    classification of the pointer's variable itself
   ptrclass    defines the classification of the pointer's distance
 */
 /* in CW, can not use any key words to locate the memclass 
    we can only use #pragma to locate the memclass which is in MemMap.h
 */
#define P2VAR(ptrtype, memclass, ptrclass) ptrclass ptrtype * memclass /* [COMPILER006] */
/* P2CONST macro for the declaration and definition of pointers in RAM 
   pointing to constants
   ptrtype     type of the referenced data
   memclass    classification of the pointer's variable itself
   ptrclass    defines the classification of the pointer's distance
 */
#define P2CONST(ptrtype, memclass, ptrclass) const ptrclass ptrtype * memclass /* [COMPILER013] */
/* CONSTP2VAR macro for the declaration and definition of constant 
   pointers accessing variables
   ptrtype     type of the referenced data
   memclass    classification of the pointer's variable itself
   ptrclass    defines the classification of the pointer's distance
 */
#define CONSTP2VAR(ptrtype, memclass, ptrclass) ptrclass ptrtype * const memclass /* [COMPILER031] */
/* CONSTP2CONST macro for the declaration and definition of constant pointers 
   accessing constants
   ptrtype     type of the referenced data
   memclass    classification of the pointer's variable itself
   ptrclass    defines the classification of the pointer's distance
 */
#define CONSTP2CONST(ptrtype, memclass, ptrclass) const memclass ptrtype * const ptrclass /* [COMPILER032] */
/* P2FUNC macro for the type definition of pointers to functions
   rettype     return type of the function
   ptrclass    defines the classification of the pointer's distance
   fctname     function name respectivly name of the defined type
 */
#define P2FUNC(rettype, ptrclass, fctname) ptrclass rettype (*fctname) /* [COMPILER039] */
#define CONSTP2FUNC(rettype, ptrclass, fctname) rettype (* const ptrclass fctname) /* [COMPILER065] */
/* CONST macro for the declaration and definition of constants
   type        type of the constant
   memclass    classification of the constant itself
 */
#define CONST(ctype, memclass)  const memclass ctype /* [COMPILER023] */

/* VAR macro for the declaration and definition of variables
   vartype        type of the variable
   memclass    classification of the variable itself
 */
#define VAR(vtype, memclass)  memclass vtype /* [COMPILER026] */
#define FUNC_P2CONST(rettype, ptrclass, memclass) const ptrclass rettype * memclass /* [COMPILER061] [$UKS 1769] */
#define FUNC_P2VAR(rettype, ptrclass, memclass) ptrclass rettype * memclass /* [COMPILER063] [$UKS 1770] */
/**********************************************************************************************************************
 *  GLOBAL FUNCTION MACROS
 *********************************************************************************************************************/


/**********************************************************************************************************************
 *  GLOBAL DATA TYPES AND STRUCTURES
 *********************************************************************************************************************/


/**********************************************************************************************************************
 *  GLOBAL DATA PROTOTYPES
 *********************************************************************************************************************/

 
/**********************************************************************************************************************
 *  GLOBAL FUNCTION PROTOTYPES
 *********************************************************************************************************************/

 
#endif /* COMPILER_H */
