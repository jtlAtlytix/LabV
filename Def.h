/********************************************************************
** NAVN    :   def.h                                               **
** PROJEKT :   SN937 modul.                                        **
** FUNKTION:   Diverse definitioner                                **
** ENTRIES :                                                       **
**                                                                 **
** GLOBALE :   -                                                   **
**                                                                 **
** MODUL TYPE  :   include.                                        **
**                                                                 **
** --------------------------------------------------------------  **
** | VERSION |  DATO     |  ID    | UPDATE                      |  **
** --------------------------------------------------------------  **
** | 1.00    | 03.05.17  | SN     |                             |  **
** --------------------------------------------------------------  **
**                                                                 **
** FIRMA   :   SN Electronics                                      **
********************************************************************/



/*-----------------------------------------------------------
 Diverse definitioner.
-----------------------------------------------------------*/


/*---------------------------------
 Betjenings I/O.
----------------------------------*/
#define PanelPort   PORTB
#define ModeMask    0x07
#define Mode1       RB7
#define Mode2       RB6
#define Mode4       RG2
#define PgmTast     RG1
#define OpTast      Mode2
#define NedTast     Mode4
#define OkLed       RC5 //dummy !!
#define TstLed      RC5 //dummy !!

#define DIN_SLAVEMODE	Mode2 // 1 -> slave mode (for PC komm.)


/*---------------------------------
 Diverse I/O.
----------------------------------*/
#define BUZZER              RA4
#define BUZZER_OPT          RG1     // ekstra (midlertidig) buzzer NB! = PgmTast!!
#define IOMODE_BUZZER_OPT	TRISG1  // NB! = PgmTast !!

/*---------------------------------
 Digitale I/O
----------------------------------*/
//#define DoutPort     PORTD
//#define DoutPort2    PORTE

#define DIO_X1_30       0
#define DIO_X1_31       1
#define DIO_X1_32       2
#define DIO_X1_33       3
#define DIO_X1_34       4
#define DIO_X1_35       5
#define DIO_X1_36       6
#define DIO_X1_37       7

#define DIO_X2_30       8
#define DIO_X2_31       9
#define DIO_X2_32       10
#define DIO_X2_33       11
#define DIO_X2_34       12
#define DIO_X2_35       13
#define DIO_X2_36       14
#define DIO_X2_37       15

/*------------------------------------
Analoge indgange:
-------------------------------------*/
#define AIN_20          10      // Idx = 0 i Ain[]
#define AIN_19           9      // Idx = 1 i Ain[]
#define AIN_18           8      // Idx = 2 i Ain[]
#define AIN_17           7      // Idx = 3 i Ain[]
#define AIN_16           6      // Idx = 4 i Ain[]
#define AIN_15           5      // Idx = 5 i Ain[]
#define AIN_14           4      // Idx = 6 i Ain[]
#define AIN_13           3      // Idx = 7 i Ain[]
#define AIN_12           2      // Idx = 8 i Ain[]
#define AIN_11           1      // Idx = 9 i Ain[]

/*-----------------------------------
Analoge udgange:
------------------------------------*/
#define AO_A1           0
#define AO_A2           1
#define AO_A3           2
#define AO_A4           3


/*---------------------------------
 DIN.
----------------------------------*/
//#define DinPort     PORTE

