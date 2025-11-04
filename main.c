/*
 * File:   main.c
 * Author: ak
 *
 * Created on October 19, 2021, 4:13 PM
 */


#include <xc.h>

#include <pic18.h> // AK: måske

#include <htc.h>
#include <string.h>
#include <math.h>
#include "PcCommFunctions.h"
#include "i2c.h"

#include "data.h"
#include "main.h"
/*---------------------------------------
Configuration bits (PIC16F24K22):
-----------------------------------------*/
#define CONFIGVALUE1	0x08FF	  		/* osc switchover disable, fail safe clk. mon. disable, int. osc. RA6,7 = port */
#define CONFIGVALUE2	0x3306	  		/* WD postscale 1:4096, BOR: 2,85V, PUT enable*/
//#define CONFIGVALUE3	0x84F9	  //AK: SN947TogE		/* higher power op., port B = dig. I/O, CCP2 -> RB3 */
#define CONFIGVALUE3	0x04FF	  //AK: SN952		/* MCLR disable (RE3 = input), higher power op., port B = dig. I/O, CCP2 -> RB3 */
#define CONFIGVALUE4	0xFF81	  		/* debug disable, ext. inst. disable, LVP disable, STVREN */
#define CONFIGVALUE5	0x8000	  		/* protect BB, code protect, no EEPROM protect */
#define CONFIGVALUE6	0xE00F	  		/* no write protect */
#define CONFIGVALUE7	0xFFFF	  		/* no table read protect */

__PROG_CONFIG( 1, CONFIGVALUE1 );
__PROG_CONFIG( 2, CONFIGVALUE2 );
__PROG_CONFIG( 3, CONFIGVALUE3 );
__PROG_CONFIG( 4, CONFIGVALUE4 );
__PROG_CONFIG( 5, CONFIGVALUE5 );
__PROG_CONFIG( 6, CONFIGVALUE6 );
__PROG_CONFIG( 7, CONFIGVALUE7 );

 /* RS485 kommunikation:
---------------------------------------------------------------------*/
/* Alarm modes ( register 8 ):
---------------------------------------------------------------------------*/ 
#define AMODE_NONE     0
#define AMODE_LOW      1
#define AMODE_HIGH     2
#define AMODE_WIN      3   // under- og overalarm

#define MAX_AMODE      4

int DEF_RSADR         = 26;		/* default RS485 adresse */
/* Setupdata:
-----------------------------------------------------*/  

//SetupType_SN947T Setup_SN947T;
//SetupType_SN947E Setup_SN947E;
//SetupType_SN952  Setup_SN952;

SetupType Setup;

const SetupType Setup_D_SN952 =
                {	
                  OUT_SET,                    /* setpunktsignal på analog output 0 */
                  0, 0,                       /* Aout 1 - min Co2, temp. */
                  100,500,                    /* Aout 1 - max Co2, temp. */
                  0,955,                      /* Aout 1 - min, max analog output */  				
                  OUT_SET,                    /* setpunktsignal på analog output 1 */
                  0, 0,                       /* Aout 0 - min Co2, temp. */
                  100,500,                    /* Aout 0 - max Co2, temp. */
                  0,100,                      /* Aout 0 - min, max analog output */  				

                  -4200,                      /* min input (A/D cnt) fra CO2 sensor */
                  1500,                       /* max input (A/D cnt) fra CO2 sensor */
                  0,                          /* min. input korrektion (offset) */
                  10,                         /* max. input korrektion (gain): 0,1..999.9 gg ( 10: 1,0 gg)  */
                  0, 0,                       /* min CO2, temp (svarende til min sensor input) */
                  100, 100,                   /* max CO2, temp (svarende til max sensor input) */
                  0,                          /* CO2 sensor referencetemp. */

                  220,                        /* referencetemp. i 0,1 grd. C */
                  0,                          /* temperatur offset (korrektion) i 0,1 grd.C */

                  DM_CO2ON,                   /* Display mode: CO2 - altid tændt */
                  OUT_CO2,                    /* CO2 på display */  				
                  MAX_LIGHT,                  /* Display lysniveau */

                  REGM_CO2,                   /* regulatormode: CO2 */
                  60, 210,                  	/* regulatorsetpunkt CO2, temp. */
                  0, 30,                  		/* alarmsetpunkt (relæ) CO2, temp. */
                  10, 50,                  		/* Offset for aktiveret digital indgang - CO2, temp. */  				
                  2, 0,                   		/* min. visning for tryk, temp. */

                  26,//DEF_RSADR,              		/* RS485 adresse */
                  3,//DIOM_IN0,                   /* digital input/output mode: indgang, start / stop ventilator */  				
                  1,                        	/* Tid for DIO-funktioner ON - 1 sek. */
                  5,                      		/* Tid for alarmforsinkelse 5 sek. */
                  1,                    			/* Alarmlyd: on */
                  0,                          /* Combi  måleenhed = 0: ingen  */
                  0,                          /* Amode dummy for SN952*/
                  0,                    			/* access level 0 -> fuld adgang via RS485 */
                  1,                    			/* enable energy mode */
                  1,                    			/* Din: toggle mode */
                  0,                    			/* Slavemode: off */
                  0,                    			/* energimode delay: 0 timer */
                  0,                    			/* PIR delay: 0 min. */
                  INPUTMODE_FLOWINPUT,        /* inputmode: 3    flowinput  */
                  0,                    			/* Tid for dout forsinkelse - 5 sek. */
                  30,                     		/* Alarmforsinkelse efter opstart - 30 sek. */
                  VDD_21V,                  	/* powerfail limit: 15V */
                  ADGAIN_8X,              		/* A/D conv. gain: 8 x  */
                  100,                        /* antal målinger der midles */
                  EEP_SIGNATURE
                };



const SetupType Setup_D_SN947_E =
			{	
  				OUT_SET,			/* setpunktsignal på analog output 0 */
  				0, 0,				/* Aout 1 - min Co2, temp. */
  				100,500,			/* Aout 1 - max Co2, temp. */
  				0,955,				/* Aout 1 - min, max analog output */  				
  				OUT_SET,			/* setpunktsignal på analog output 1 */
  				0, 0,				/* Aout 0 - min Co2, temp. */
  				100,500,			/* Aout 0 - max Co2, temp. */
  				0,955,				/* Aout 0 - min, max analog output */  				
  				
  				0,					/* min input (A/D cnt) fra CO2 sensor */
  				1000,				/* max input (A/D cnt) fra CO2 sensor */
          0,          /* dummy energi*/
          0,          /* dummy energi*/
  				0, 0,				/* min CO2, temp (svarende til min sensor input) */
  				1000, 500,			/* max CO2, temp (svarende til max sensor input) */
  				0,					/* CO2 sensor referencetemp. */
  				
  				220,				/* referencetemp. i 0,1 grd. C */
  				0,					/* temperatur offset (korrektion) i 0,1 grd.C */
  				
  				DM_CO2ON,			/* Display mode: CO2 - altid tændt */
  				OUT_CO2,			/* CO2 på display */  				
  				MAX_LIGHT,			/* Display lysniveau */

  				REGM_CO2,			/* regulatormode: CO2 */
  				100, 210,			/* regulatorsetpunkt CO2, temp. */
  				5, 30,	    		/* alarmsetpunkt (relæ) CO2, temp. */
				10, 50,	    		/* Offset for aktiveret digital indgang - CO2, temp. */  				
  				2, 0,				/* min. visning for tryk, temp. */
				
  				26,//DEF_RSADR,			/* RS485 adresse */
  				DIOM_IN0,			/* digital input/output mode: indgang, Energimode */  				
  				1,					/* Tid for DIO-funktioner ON - 1 sek. */
  				5,					/* Tid for alarmforsinkelse 5 sek. */
  				1,					/* Alarmlyd: on */
          0,            /*dummy */
          0,            /*dummy*/
  				0,					/* access level 0 -> fuld adgang via RS485 */
  				1,					/* enaable energy mode */
  				1,					/* Din: toggle mode */
  				0,					/* Slavemode: off */
  				0,					/* energimode delay: 0 timer */
  				0,					/* PIR delay: 10 min. */
  				PRESSMODE_OFF,		/* pressostatindgang: 0 på indgang -> alarm */
  				0,					/* Tid for dout forsinkelse - 5 sek. */
  				10,					/* Alarmforsinkelse efter opstart - 10 sek. */
                  VDD_21V,                  	/* powerfail limit: 15V */
            0,        /*dummy*/
            0,        /*dummy*/
  	            EEP_SIGNATURE
  	        };

const SetupType Setup_D_SN947_T =
			{	
  				OUT_SET,			/* setpunktsignal på analog output 0 */
  				0, 0,				/* Aout 1 - min Co2, temp. */
  				100,500,			/* Aout 1 - max Co2, temp. */
  				0,955,				/* Aout 1 - min, max analog output */  				
  				OUT_SET,			/* setpunktsignal på analog output 1 */
  				0, 0,				/* Aout 0 - min Co2, temp. */
  				100,500,			/* Aout 0 - max Co2, temp. */
  				0,955,				/* Aout 0 - min, max analog output */  				

  				0,					/* min input (A/D cnt) fra CO2 sensor */
  				938,				/* max input (A/D cnt) fra CO2 sensor */
0,          /* dummy energi*/
0,          /* dummy energi*/
  				0, 0,				/* min CO2, temp (svarende til min sensor input) */
  				100, 500,			/* max CO2, temp (svarende til max sensor input) */
  				0,					/* CO2 sensor referencetemp. */
  				
  				220,				/* referencetemp. i 0,1 grd. C */
  				0,					/* temperatur offset (korrektion) i 0,1 grd.C */
  				
  				DM_CO2ON,			/* Display mode: CO2 - altid tændt */
  				OUT_CO2,			/* CO2 på display */  				
  				MAX_LIGHT,			/* Display lysniveau */

  				REGM_CO2,			/* regulatormode: CO2 */
  				60, 210,			/* regulatorsetpunkt CO2, temp. */
  				5, 30,	    		/* alarmsetpunkt (relæ) CO2, temp. */
				15, 50,	    		/* Offset for aktiveret digital indgang - CO2, temp. */  				
  				2, 0,				/* min. visning for tryk, temp. */
				
  				26,//DEF_RSADR,			/* RS485 adresse */
  				DIOM_INSETPINP,		/* digital input/output mode: indgang, setp.udg=ain */  				
  				1,					/* Tid for DIO-funktioner - 1 sek. */
  				5,					/* Tid for alarmforsinkelse 5 sek. */
  				1,					/* Alarmlyd: on */
  				2,					/* måleenhed = 2: PA */
                AMODE_WIN,          /* alarmmode under+overalarm: 3 */
  				0,					/* access level 0 -> fuld adgang via RS485 */
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
                  VDD_21V,                  	/* powerfail limit: 15V */
0,          /* dummy energi*/
                100,				/* antal målinger der midles */
  	            EEP_SIGNATURE
};

const SetupType Setup_D_SN947_D =
			{	
  				OUT_SET,			/* setpunktsignal på analog output 0 */
  				0, 0,				/* Aout 1 - min Co2, temp. */
  				100,500,			/* Aout 1 - max Co2, temp. */
  				0,955,				/* Aout 1 - min, max analog output */  				
  				OUT_SET,			/* setpunktsignal på analog output 1 */
  				0, 0,				/* Aout 0 - min Co2, temp. */
  				100,500,			/* Aout 0 - max Co2, temp. */
  				0,955,				/* Aout 0 - min, max analog output */  				
  				
  				0,					/* min input (A/D cnt) fra CO2 sensor */
  				938,				/* max input (A/D cnt) fra CO2 sensor */
0,          /* dummy energi*/
0,          /* dummy energi*/
  				0, 0,				/* min CO2, temp (svarende til min sensor input) */
  				100, 500,			/* max CO2, temp (svarende til max sensor input) */
  				0,					/* CO2 sensor referencetemp. */
  				
  				220,				/* referencetemp. i 0,1 grd. C */
  				0,					/* temperatur offset (korrektion) i 0,1 grd.C */
  				
  				DM_CO2ON,			/* Display mode: CO2 - altid tændt */
  				OUT_CO2,			/* CO2 på display */  				
  				MAX_LIGHT,			/* Display lysniveau */

  				REGM_CO2,			/* regulatormode: CO2 */
  				60, 210,			/* regulatorsetpunkt CO2, temp. */
  				5, 30,	    		/* alarmsetpunkt (relæ) CO2, temp. */
				15, 50,	    		/* Offset for aktiveret digital indgang - CO2, temp. */  				
  				2, 0,				/* min. visning for tryk, temp. */
				
  				26,//DEF_RSADR,			/* RS485 adresse */
  				DIOM_INSETPINP,		/* digital input/output mode: indgang, setp.udg=ain */  				
  				1,					/* Tid for DIO-funktioner - 1 sek. */
  				5,					/* Tid for alarmforsinkelse 5 sek. */
  				1,					/* Alarmlyd: on */
  				2,					/* måleenhed = 2: PA */
                AMODE_WIN,          /* alarmmode under+overalarm: 3 */
  				0,					/* access level 0 -> fuld adgang via RS485 */
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
0,          /* dummy energi*/
                  VDD_21V,                  	/* powerfail limit: 15V */
0,          /* dummy energi*/
                100,				/* antal målinger der midles */
  	            EEP_SIGNATURE
};

/* oooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooooo



 Adgangsbegrænsning:
----------------------------------------------------------------------------*/
#define MAX_ACCESSLEVEL     2

#define ACL_FULL            0		/* fuld adgang til alle data og funktioner */
#define ACL_LIMIT           1		/* begrænset setupadgang via RS485 */


#define T0_CNT		4000						/* timertick  xmsek. (clk. 4 MHz) */
#define T0_CNT_H	(65535-T0_CNT) / 256		/* timer 1 periodetid - ca. 1msek. */
#define T0_CNT_L	(65535-T0_CNT) % 256		/* timer 1 periodetid - ca. 1msek. */


/* Timer 1 definitioner:
-------------------------------------------------------------------------------------*/
#define T1_CNT		1000						/* timertick  1msek. (clk. 4 MHz) */
#define T1_CNT_H	(65535-T1_CNT) / 256		/* timer 1 periodetid - ca. 1msek. */
#define T1_CNT_L	(65535-T1_CNT) % 256		/* timer 1 periodetid - ca. 1msek. */


/* Tidsfunktioner:
---------------------------------------------------------------*/
#define TIMER_TICK            1		/* timer 1 tid: ca. 1 msek. */
char MAX_TIMER                = 13;		/* antal timerregistre */


#define RXTIMEOUT			500		/* timeout for modtagelse af telegram */
#define REPEAT_DELAY    	1500	/* tid før gentagelse af tast. */
#define REPEAT_TICK       	50		/* tid for gentagelseshastighed */
#define TASTKODE_TID		3500	/* tid (vindue) for kodeindtastning */
#define OFF_DELAY_SCALE		3600000		/* energimode delay indtastes i timer */
//#define OFF_DELAY_SCALE		1000		/* energimode delay indtastes i sek. - for test only !!!!!!!! */

char cDIOM_OFF        = 0;		// digital input/output: ingen funktion
char cDIOM_INALARM    = 1;		// digital input: alarmvisning 
char cDIOM_INTAVS     = 2;		// digital input: tavs alarm 
char cDIOM_IN0        = 3;		// digital input: sænkning af output til 0 
char cDIOM_INPOWEROK	= 4;		// digital input: Powersupply ok 
char cDIOM_INLOW      = 4;		// digital input: sænkning af output m. offset 
char cDIOM_INHIGH     = 5;		// digital input: forøgelse af output m. offset 
char cDIOM_INSETPINP	= 6;		// digital input: setpunkt sættes = input 
char cDIOM_INSETPINPL	= 7;		// digital input: (DIN =  0V) setpunkt sættes = input 
char cDIOM_OUTON      = 8;		// digital output: udgang aktiveres (+24V) for stigende signal 
char cDIOM_OUTOFF     = 9;   // digital output: udgang deaktiveres (0V) for stigende signal 
   
char DIOM_INP = 0;

/* Menutekster:
 * xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
---------------------------------------------------------------------------*/

typedef const char TekstType[TEXT_LNG];

const char SetupFuncText_SN947T[MAX_SETUPFUNC][TEXT_LNG]  = { {0x6d,0x79,0x78,0x73},  // 'SEtP'	/* setpunkt */
                                                              {0x77,0x3f,0x06,0x38},  // 'AO1L'	/* setupfunktion 1 */
                                                              {0x77,0x3f,0x06,0x76},  // 'AO1H'	
                                                              {0x77,0x3f,0x5b,0x38},  // 'AO2L'	
                                                              {0x77,0x3f,0x5b,0x76},  // 'AO2H'	
                                                              {0x3f,0x71,0x71,0x6d},  // 'OFFS'   /* setupfunktion 5 */
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x77,0x00,0x71,0x1c},  // 'A Fu'   /* setupfunktion 8 */
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x77,0x3f,0x06,0x78},  // 'AO1t'	/* setupfunktion 10 */
                                                              {0x77,0x3f,0x06,0x6d},  // 'AO1S,	
                                                              {0x77,0x3f,0x06,0x79},  // 'AO1E'	
                                                              {0x1c,0x54,0x06,0x78},  // 'unIt'	/* setupfunktion 13 */
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x77,0x3f,0x5b,0x78},  // 'AO2t'	/* setupfunktion 15 */
                                                              {0x77,0x3f,0x5b,0x6d},  // 'AO2S,	
                                                              {0x77,0x3f,0x5b,0x79},  // 'AO2E'	
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x5e,0x06,0x6d,0x73},  // 'dISP'	/* setupfunktion 20 */   
                                                              {0x50,0x79,0x6f,0x00},  // 'rEg '	
                                                              {0x5e,0x06,0x3f,0x00},  // 'dIO '	
                                                              {0x77,0x00,0x38,0x06},  // 'A LI'   /* setupfunktion 23 */   	
                                                              {0x6d,0x79,0x39,0x50},  // 'SECr'	
                                                              {0x77,0x5e,0x5e,0x50},  // 'Addr,	
                                                              {0x38,0x06,0x6f,0x76},  // 'LIgH'	
                                                              {0x5e,0x79,0x38,0x5e},  // 'dELd'
                                                              {0x5e,0x79,0x38,0x77},  // 'dELA'
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x39,0x06,0x54,0x38},  // 'CInL'	/* setupfunktion 30 */
                                                              {0x39,0x06,0x54,0x76},  // 'CInH'	
                                                              {0x39,0x5e,0x06,0x38},  // 'CdIL'	
                                                              {0x39,0x5e,0x06,0x76},  // 'CdIH'	
                                                              {0x77,0x54,0x7c,0x50},  // 'Anbr'	/* setupfunktion 34 */	
                                                              {0x39,0x3f,0x58,0x5c},  // 'COco'	
                                                              {0x39,0x3f,0x00,0x6f},  // 'CO g'	
                                                              {0x77,0x39,0x39,0x6d},  // 'ACCS'	
                                                              {0x00,0x00,0x00,0x00},  // '    '	
                                                              {0x1c,0x79,0x50,0x00},  // 'uEr '	
                                                              {0x78,0x6E,0x73,0x79}}; // 'tYPE'	



const char SetupFuncText_SN947E[MAX_SETUPFUNC][TEXT_LNG] =  { {0x6d,0x79,0x78,0x73},  // 'SEtP'	/* setpunkt */
                                                              {0x77,0x3f,0x06,0x38},  // 'AO1L'	/* setupfunktion 1 */
                                                              {0x77,0x3f,0x06,0x76},  // 'AO1H'	
                                                              {0x5e,0x06,0x54,0x00},  // 'dIn '	/* setupfunktion 3 */	
                                                              {0x6d,0x38,0x77,0x00},  // 'SlA '
                                                              {0x79,0x54,0x3f,0x71},  // 'EnOF'	/* setupfunk. 5 */
                                                              {0x3f,0x71,0x71,0x5e},  // 'OFFd'	
                                                              {0x73,0x06,0x50,0x5e},  // 'PIrd'
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x77,0x3f,0x06,0x78},  // 'AO1t'	/* setupfunktion 10 */
                                                              {0x77,0x3f,0x06,0x6d},  // 'AO1S,	
                                                              {0x77,0x3f,0x06,0x79},  // 'AO1E'	
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x77,0x3f,0x5b,0x78},  // 'AO2t'	/* setupfunktion 15 */
                                                              {0x77,0x3f,0x5b,0x6d},  // 'AO2S,	
                                                              {0x3f,0x54,0x00,0x5e},  // 'On d'	
                                                              {0x73,0x00,0x06,0x54},  // 'P In'	/* setupfunktion 18 */
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x5e,0x06,0x6d,0x73},  // 'dISP'	/* setupfunktion 20 */   
                                                              {0x50,0x79,0x6f,0x00},  // 'rEg '	
                                                              {0x5e,0x06,0x3f,0x00},  // 'dIO '	
                                                              {0x3f,0x71,0x71,0x6d},  // 'OFFS'	
                                                              {0x6d,0x79,0x39,0x50},  // 'SECr'	
                                                              {0x77,0x5e,0x5e,0x50},  // 'Addr,	
                                                              {0x38,0x06,0x6f,0x76},  // 'LIgH'	
                                                              {0x5e,0x79,0x38,0x5e},  // 'dELd'
                                                              {0x5e,0x79,0x38,0x77},  // 'dELA'
                                                              {0x3f,0x71,0x71,0x5e},  // 'OFFd'
                                                              {0x39,0x06,0x54,0x38},  // 'CInL'	/* setupfunktion 30 */
                                                              {0x39,0x06,0x54,0x76},  // 'CInH'	
                                                              {0x39,0x5e,0x06,0x38},  // 'CdIL'	
                                                              {0x39,0x5e,0x06,0x76},  // 'CdIH'	
                                                              {0x78,0x50,0x79,0x71},  // 'trEF'	
                                                              {0x39,0x3f,0x58,0x5c},  // 'COco'	
                                                              {0x39,0x3f,0x00,0x6f},  // 'CO g'	
                                                              {0x77,0x39,0x39,0x6d},  // 'ACCS'	
                                                              {0x00,0x00,0x00,0x00},  // '    '	
                                                              {0x1c,0x79,0x50,0x00},  // 'uEr '	
                                                              {0x78,0x6E,0x73,0x79}}; // 'tYPE'	


const char SetupFuncText_SN952[MAX_SETUPFUNC][TEXT_LNG] =   { {0x6d,0x79,0x78,0x73},  // 'SEtP'	/* setpunkt */
                                                              {0x71,0x00,0x38,0x3f},  // 'F LO'	/* setupfunktion 1 */
                                                              {0x71,0x00,0x76,0x06},  // 'F HI'	
                                                              {0x5e,0x06,0x54,0x78},  // 'dInt'	/* setupfunktion 3 */	
                                                              {0x6d,0x38,0x77,0x00},  // 'SlA '
                                                              {0x79,0x54,0x3f,0x71},  // 'EnOF'	/* setupfunk. 5 */
                                                              {0x3f,0x71,0x71,0x5e},  // 'OFFd'	
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x77,0x3f,0x06,0x78},  // 'AO1t'	/* setupfunktion 10 */
                                                              {0x77,0x3f,0x06,0x6d},  // 'AO1S,	
                                                              {0x77,0x3f,0x06,0x79},  // 'AO1E'	
                                                              {0x1c,0x54,0x06,0x78},  // 'unIt'	/* setupfunktion 13 */
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x77,0x3f,0x06,0x38},  // 'AO1L'	/* setupfunktion 15 */
                                                              {0x77,0x3f,0x06,0x76},  // 'AO1H'	
                                                              {0x3f,0x54,0x00,0x5e},  // 'On d'	
                                                              {0x06,0x54,0x73,0x00},  // 'InP '	/* setupfunktion 18 */
                                                              {0x00,0x00,0x00,0x00},  // '    '
                                                              {0x5e,0x06,0x6d,0x73},  // 'dISP'	/* setupfunktion 20 */   
                                                              {0x50,0x79,0x6f,0x00},  // 'rEg '	
                                                              {0x5e,0x06,0x3f,0x00},  // 'dIO '	
                                                              {0x3f,0x71,0x71,0x6d},  // 'OFFS'	
                                                              {0x6d,0x79,0x39,0x50},  // 'SECr'	
                                                              {0x77,0x5e,0x5e,0x50},  // 'Addr,	
                                                              {0x38,0x06,0x6f,0x76},  // 'LIgH'	
                                                              {0x5e,0x79,0x38,0x5e},  // 'dELd'
                                                              {0x5e,0x79,0x38,0x77},  // 'dELA'
                                                              {0x3f,0x71,0x71,0x5e},  // 'OFFd'
                                                              {0x71,0x06,0x54,0x38},  // 'FInL'	/* setupfunktion 30 */
                                                              {0x71,0x06,0x54,0x76},  // 'FInH'	
                                                              {0x71,0x5e,0x06,0x38},  // 'FdIL'	
                                                              {0x71,0x5e,0x06,0x76},  // 'FdIH'	
                                                              {0x77,0x54,0x7c,0x50},  // 'Anbr'	/* setupfunktion 34 */	
                                                              {0x71,0x00,0x58,0x5c},  // 'F co'	
                                                              {0x71,0x00,0x00,0x6f},  // 'F  g'	/* setupfunktion 36 */	
                                                              {0x77,0x39,0x39,0x6d},  // 'ACCS'	
                                                              {0x00,0x00,0x00,0x00},  // '    '	
                                                              {0x1c,0x79,0x50,0x00},  // 'uEr '	
                                                              {0x78,0x6E,0x73,0x79}}; // 'tYPE'	


const char DsplSelText[MAX_DSPLSEL][TEXT_LNG]=  { {0x73,0x50,0x79,0x6d},  // 'PrES'   
                                                  {0x76,0x79,0x77,0x78}};  // 'HEAt'	
                                                //0x6d,0x79,0x78,0x73,  // 'SEtP'	
                                                //0x50,0x79,0x6f,0x00,  // 'rEg '	
                                                //0x6d,0x79,0x54,0x00;  // 'SEn '


const char DsplModeText[MAX_DM][TEXT_LNG]=      { {0x6d,0x79,0x38,0x00},  // 'SEL '   
                                                  {0x73,0x50,0x79,0x6d},  // 'PrES'   
                                                  {0x76,0x79,0x77,0x78},  // 'HEAt'	
                                                  {0x6d,0x79,0x38,0x3f},  // 'SEL0'   
                                                  {0x73,0x50,0x6d,0x3f},  // 'PrS0'   
                                                  {0x76,0x79,0x77,0x3f}};  // 'HEA0'	


const char AoutModeText[MAX_AOUTSEL][TEXT_LNG]= { {0x73,0x50,0x79,0x6d},  // 'PrES'   
                                                  {0x76,0x79,0x77,0x78},  // 'HEAt'	
                                                  {0x6d,0x79,0x78,0x73},  // 'SEtP'	
                                                  {0x50,0x79,0x6f,0x00}};  // 'rEg '	


const char RegModeText[MAX_REGMODE][TEXT_LNG]=  { {0x3f,0x71,0x71,0x00},  // 'OFF '   
                                                  {0x73,0x50,0x79,0x6d},  // 'PrES'   
                                                  {0x73,0x50,0x40,0x76},  // 'Pr-H'	
                                                  {0x76,0x79,0x77,0x78},  // 'HEAt'	
                                                  {0x76,0x40,0x73,0x50}};  // 'H-Pr'	

//xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

const char DioModeText[MAX_DIOMODE][TEXT_LNG]=  { {0x3f,0x71,0x71,0x00},  // 'OFF '   
                                                  {0x06,0x54,0x00,0x77},  // 'In A'	
                                                  {0x06,0x54,0x00,0x6d},  // 'In S'	
                                                  {0x06,0x54,0x00,0x3f},  // 'In 0'	
                                                  {0x06,0x54,0x00,0x38},  // 'In L'	
                                                  {0x06,0x54,0x00,0x76},  // 'In H'	
                                                  {0x06,0x54,0x00,0x79},  // 'In E'	
                                                  {0x06,0x54,0x40,0x79},  // 'In-E'	
                                                  {0x3f,0x00,0x3f,0x54},  // 'O On'	
                                                  {0x3f,0x00,0x3f,0x71}}; // 'O OF'	

const char DioModeText_SN947E[MAX_DIOMODE_SN947E][TEXT_LNG]=  { {0x3f,0x71,0x71,0x00},  // 'OFF '   
                                                                {0x06,0x54,0x00,0x77},  // 'In A'	
                                                                {0x06,0x54,0x00,0x6d},  // 'In S'	
                                                                {0x06,0x54,0x00,0x3f},  // 'In 0'	
                                                                {0x06,0x54,0x00,0x73},  // 'In P'
                                                                {0x06,0x54,0x00,0x38},  // 'In L'	
                                                                {0x06,0x54,0x00,0x76},  // 'In H'	
                                                                {0x06,0x54,0x00,0x79},  // 'In E'	
                                                                {0x06,0x54,0x40,0x79},  // 'In-E'	
                                                                {0x3f,0x00,0x3f,0x54},  // 'O On'	
                                                                {0x3f,0x00,0x3f,0x71}}; // 'O OF'	


const char SetupText[MAX_SETUP][TEXT_LNG]=      { {0x6d,0x79,0x78,0x73},  // 'SEtP'   
                                                  {0x77,0x3f,0x06,0x38},  // 'AO1L'	
                                                  {0x77,0x3f,0x5b,0x38},  // 'AO2L'	
                                                  {0x4f,0x00,0x00,0x00},  // '3   '	
                                                  {0x39,0x3f,0x5e,0x79},  // 'COdE'	
                                                  {0x6d,0x00,0x00,0x00},  // '5   '	
                                                  {0x7d,0x00,0x00,0x00},  // '6   '	
                                                  {0x07,0x00,0x00,0x00}};  // '7   '


//xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx

const char OnOffModeText[MAX_ONOFFMODE][TEXT_LNG]=    { {0x3f,0x71,0x71,0x00},  // 'OFF '   
                                                        {0x3f,0x54,0x00,0x00}};  // 'On  '	

const char ToggleModeText[MAX_TOGGLEMODE][TEXT_LNG]=  { {0x3f,0x71,0x71,0x00},  // 'OFF '   
                                                        {0x3f,0x54,0x00,0x00},  // 'On  '	
                                                        {0x3f,0x54,0x38,0x00},  // 'OnL'   
                                                        {0x3f,0x71,0x71,0x38},  // 'OFFL'   
                                                        {0x5e,0x50,0x71,0x78}}; // 'drFt'

const char EnEnergiModeText[MAX_ENENERGIMODE][TEXT_LNG]={{0x40,0x3f,0x71,0x71},  // '-OFF'   
                                                         {0x00,0x3f,0x71,0x71}};  // ' OFF'	

const char AlarmModeText[MAX_AMODE][TEXT_LNG]=        { {0x3f,0x71,0x71,0x00},  // 'OFF '   
                                                        {0x38,0x3f,0x00,0x00},  // 'LO  '	
                                                        {0x76,0x06,0x00,0x00},  // 'HI  '	
                                                        {0x38,0x3f,0x76,0x06}};  // 'LOHI'	

const char UnitText_SN947T[MAX_PREFIX_SN947T][TEXT_LNG]=  { {0x3f,0x71,0x71,0x00},  // 'OFF '   
                                                            {0x00,0x00,0x00,0x58},  // '   C'   
                                                            {0x00,0x00,0x73,0x77},  // '  PA'	
                                                            {0x00,0x00,0x00,0x73},  // '   P'	
                                                            {0x00,0x00,0x00,0x76}}; // '   H'

const char UnitText_SN952[MAX_PREFIX_SN952][TEXT_LNG]=    { {0x3f,0x71,0x71,0x00},  // 'OFF '   
                                                            {0x00,0x00,0x00,0x58},  // '   C'   
                                                            {0x00,0x00,0x73,0x77},  // '  PA'	
                                                            {0x00,0x00,0x00,0x73}}; // '   P'


const char InputModeText[MAX_INPUTMODE][TEXT_LNG]=    { {0x50,0x66,0x7f,0x6d},  // 'r485'   
                                                        {0x73,0x00,0x38,0x3f},  // 'P LO'   
                                                        {0x73,0x00,0x76,0x06},  // 'P HI'	
                                                        {0x77,0x06,0x54,0x00}}; // 'AIn '	

const char ADgainText[MAX_ADGAIN][TEXT_LNG]=          { {0x6f,0x00,0x00,0x06},  // 'g  1'   
                                                        {0x6f,0x00,0x00,0x5b},  // 'g  2'   
                                                        {0x6f,0x00,0x00,0x66},  // 'g  4'	
                                                        {0x6f,0x00,0x00,0x7f}}; // 'g  8'	

const char AccessLevelText[MAX_ACCESSLEVEL][TEXT_LNG]={ {0x71,0x1c,0x38,0x38},  // 'FuLL'   
                                                        {0x40,0x50,0x6d,0x00}}; // '-rS '	

const char ModuleTypeText[MAX_MODULETYPE][TEXT_LNG]=  { {0x6f,0x66,0x07,0x79},  // '947E'   
                                                        {0x6f,0x66,0x07,0x78},  // '947t'	
                                                        {0x00,0x6f,0x6d,0x5b},  // ' 952'
                                                        {0x6f,0x66,0x07,0x5e}}; // '947d'    


TekstType EnergyText_SN947E[TEXT_LNG] = { 0x00,0x00,0x79,0x00 };  // ' E '
TekstType EnergyText_SN952[TEXT_LNG]  = { 0x3f,0x71,0x71,0x00 };  // 'OFF '   
TekstType PowerFailText[TEXT_LNG]     = { 0x7c,0x77,0x78,0x00 };  // 'bAt '   
TekstType CalibCodeText[TEXT_LNG]     = { 0x73,0x06,0x54,0x39 };  // 'PInC'   
TekstType Co2InitText[TEXT_LNG]       = { 0x39,0x77,0x38,0x00 };  // 'CAL '   
TekstType doorText[TEXT_LNG]          = { 0x5e,0x5c,0x5c,0x50 };  // 'door'
TekstType BusyText[TEXT_LNG]          = { 0x40,0x40,0x40,0x40 };  // '----'   


/*----------------------------------------------------------------------------------
Globale variable:
-----------------------------------------------------------------------------------*/
int MsgData[MAX_SDATA];				/* 	CO2, Temperatur, Setpunkt, Regulator, Sensortemp. */
									/* 	CO2:	displayenheder  xxxx ppm
										Temp.:  displayenheder  xx,x grd.C
										Setp.:  displayenheder  xxxx ppm eller xx,x grd.C
										Reg.:   displayenheder  xxxx ppm eller xx,x grd.C
										Sentmp: AD / DA enheder 0..1023 cnt.  */									
char MsgDataDp[MAX_SDATA] =			/* DP pos. for måledata i var. 'MsgData' */
{ 0, 1, 1, 1, 0};

sSlaveData SlaveData;

char Overload = 0;
char PrefixIdx[MAX_SDATA] = { 2, 1, 1, 1, 0 };		/* Index til 'PrefixList' (Pa, c, c, c, ingen)*/

signed char Key             = 0;			/* aktiveret tast */
char LeadingZeroBlank       = 1;
char DisplayOff             = 0;
char Buffer[5]              = {0x20, 0x20, 0x20, 0x20, 0x20};
float Aout0Gain, Aout1Gain;
float Co2LinGain;
float RegGainL, RegGainH;
int RegOutMin, RegOutMidt, RegOutMax;
int RelHyst;
char Out0Part, Out1Part;
char DisplayActive          = 0;
char Buzzer                 = 0;		/* Buzzer opdateres i int. rutine - for 'blink'  */
char AfstilLyd              = 0;
char TavsAlarm              = 0;
char DoorIndication         = 0;
int MaxRepeatDelay          = REPEAT_DELAY_LANG;
signed char AfstilDir              = 1; //ak char --> signed char
int Energy                  = 0;
char PCMsgData              = 0;             /* måledata ikke modtaget fra PC */
char NySetup                = 0;
char PowerFail              = 0;
int FlowInput               = 0;
char FlowAlarm              = 0;

tModuleType sModuleType;

char i8SelectDevice;

char i2c_DAC_addr;

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void MainInitDefineValues ( void )
{
  if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
  {
    // RS485 kommunikation:
    //---------------------------------------------------------------
    DEF_RSADR = 1;

    cDIOM_OFF         = 0;		// digital input/output: ingen funktion
    cDIOM_INALARM     = 1;		// digital input: alarmvisning 
    cDIOM_INTAVS      = 2;		// digital input: tavs alarm 
    cDIOM_IN0         = 3;		// digital input: sænkning af output til 0 
    cDIOM_INLOW       = 4;		// digital input: sænkning af output m. offset 
    cDIOM_INHIGH      = 5;		// digital input: forøgelse af output m. offset 
    cDIOM_INSETPINP   = 6;		// digital input: setpunkt sættes = input 
    cDIOM_INSETPINPL	= 7;		// digital input: (DIN =  0V) setpunkt sættes = input 
    cDIOM_OUTON       = 8;		// digital output: udgang aktiveres (+24V) for stigende signal 
    cDIOM_OUTOFF      = 9;   // digital output: udgang deaktiveres (0V) for stigende signal       


    // Tidsfunktioner:
    //---------------------------------------------------------------
    MAX_TIMER           = 8;		/* antal timerregistre */

    TIMER_UTIL          = 0;		/* generel timer */
    TIMER_REPEAT        =	1;       /* timer for tastgentagelse */
    TIMER_DISPLAY       = 2;		/* timer for udkobling af display */
    TIMER_SETUP         = 3;		/* timer for udkobling af setupfunktioner */
    TIMER_RAMPE         = 4;		/* timer for div. rampe / delayfunktioner */
    TIMER_TASTKODE      =	5;		/* timer for kodeindtastning */
    TIMER_ALARM         = 6;		/* timer for alarmforsinkelse */
  }
  else if( i8SelectDevice == SW_SN947_E )
  {
    // Digital input/output modes:
    //----------------------------------------------------------------------
    //MAX_DIOMODE     = 11;		/* antal modes for digital input */

    cDIOM_OFF         = 0;		// digital input/output: ingen funktion
    cDIOM_INALARM     = 1;		// digital input: alarmvisning 
    cDIOM_INTAVS      = 2;		// digital input: tavs alarm 
    cDIOM_IN0         = 3;		// digital input: sænkning af output til 0 
    cDIOM_INPOWEROK   = 4;		// digital input: Powersupply ok 
    cDIOM_INLOW       = 5;		// digital input: sænkning af output m. offset 
    cDIOM_INHIGH      = 6;		// digital input: forøgelse af output m. offset 
    cDIOM_INSETPINP   = 7;		// digital input: setpunkt sættes = input 
    cDIOM_INSETPINPL	= 8;		// digital input: (DIN =  0V) setpunkt sættes = input 
    cDIOM_OUTON       = 9;		// digital output: udgang aktiveres (+24V) for stigende signal 
    cDIOM_OUTOFF      = 10;   // digital output: udgang deaktiveres (0V) for stigende signal 



    DIOM_INP = DIOM_INSETPINPL_SN947E;
  }
  else if( i8SelectDevice == SW_SN952 )
  {


    cDIOM_OFF         = 0;		// digital input/output: ingen funktion
    cDIOM_INALARM     = 1;		// digital input: alarmvisning 
    cDIOM_INTAVS      = 2;		// digital input: tavs alarm 
    cDIOM_IN0         = 3;		// digital input: sænkning af output til 0 
    cDIOM_INLOW       = 4;		// digital input: sænkning af output m. offset 
    cDIOM_INHIGH      = 5;		// digital input: forøgelse af output m. offset 
    cDIOM_INSETPINP   = 6;		// digital input: setpunkt sættes = input 
    cDIOM_INSETPINPL	= 7;		// digital input: (DIN =  0V) setpunkt sættes = input 
    cDIOM_OUTON       = 8;		// digital output: udgang aktiveres (+24V) for stigende signal 
    cDIOM_OUTOFF      = 9;   // digital output: udgang deaktiveres (0V) for stigende signal             

    // Tidsfunktioner:
    //---------------------------------------------------------------
    MAX_TIMER           = 12;		/* antal timerregistre */

    TIMER_PCSETPUNKT    = 11;
  }

   DIOM_INP = cDIOM_INSETPINPL;
}

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


/* Output / displaymuligheder:
----------------------------------------------------------*/

const char RegTypeDp[MAX_AOSU] = { 0, 1 };	/* DP pos. for værdier i 'Setup' */

typedef char PrefixType[2];

const PrefixType PrefixList_SN947T[MAX_PREFIX_SN947T] = { {0x00, 0x00},			/* 0  prefix: ingen */
                                                          {0x58, 0x00},			/* 1  prefix: c     */
                                                          {0x73, 0x77},			/* 2  prefix: PA    */
                                                          {0x73, 0x00}, 		/* 3  prefix:  P    */
                                                          {0x76, 0x00}};    /* 4  prefix:  H    */


const PrefixType PrefixList_SN947E[MAX_PREFIX_SN947E] = { {0x00, 0x00},			/* prefix: ingen */
                                                          {0x58, 0x00},			/* prefix: c */
                                                          {0x73, 0x77}};		/* prefix: PA */


const PrefixType PrefixList_SN952[MAX_PREFIX_SN952]   = { {0x00, 0x00},			/* 0  prefix: ingen */
                                                          {0x58, 0x00},			/* 1  prefix: c */
                                                          {0x73, 0x77},			/* 2  prefix: PA */
                                                          {0x73, 0x00}};		/* 3  prefix:  P */

//xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx


/* Set katoder aktive (1: katode aktiv)
---------------------------------------------------------*/
void SetCat (unsigned char CatData)
{
 	CatData = (unsigned char)~CatData;							// active low
	  LATB = CatData;
}

/* Decodning af anode-bit  (-1 -> alle anoder inaktive).
   Kun en anode er aktiv (low) ad gangen.
-------------------------------------------------------------*/
#define ANODE_MASK	0x3b	/* anode: 1 */

void DecodeAnode (char AnodeNo)
{
	//PORTC = PORTB BITOR ANODE_MASK;	  	/* alle anoder = off (1) */
  
  //if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
  //  PORTC = PORTB BITOR ANODE_MASK;	  	/* alle anoder = off (1) */
  
  //if(( i8SelectDevice == SW_SN947_E )||( i8SelectDevice == SW_SN952 ))
  
    CA0 = 1;
    CA1 = 1;
    CA2 = 1;
    CA3 = 1;
    CA4 = 1;
  
  
  switch (AnodeNo)
  {
    case 0:
    CA0 = 0;
      break;
      
    case 1:
    CA1 = 0;
      break;
    case 2:
    CA2 = 0;
      break;
    case 3:
    CA3 = 0;
      break;
    case 4:
    CA4 = 0;
      break;
      
    default:

      ;
  }  	
}



/*----------------------------------------------------------------
Interruptrutine.

Anvendelse af timere:
	Timer 0:  (-int. 250 usek)    anvendes ikke
	Timer 1:  (+int. 1 msek)      generelle timere.
	Timer 2:  (-int. 250 usek)    anvendes ikke.
	
Uart.
	PC kommunikation.
----------------------------------------------------------------*/
//long Timer[MAX_TIMER] = {0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L};	/* generelle timere  */ AK: MAX_TIMER must be const
long Timer[13] = {0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L};	/* generelle timere  */


#define MAX_ANODE			5			/* antal anoder */
#define MAX_BLINK_DELAY		250			/* blinkperiode: 250 * 1msek */
#define LED_BOOST           1           /* antal ekstra aktive perioder for LED's */
#define LED_ANODE           4           /* anode for lysdioder */

unsigned char AnodeIdx = 0;
unsigned char MuxEnd = DEFAULT_LIGHT;		/* styring af lysniveau */
char Catode[MAX_ANODE] = {0, 0, 0, 0, 0};     /* catodedata - active high */
char BlinkTab[MAX_ANODE] = {0xff, 0xff, 0xff, 0xff, 0xff};	/* blink data for 'Catode' (active low) */
char CatOut = 0;
char AnodeOut = 0;
unsigned int BlinkDelay = MAX_BLINK_DELAY;
signed char BlinkLys = 0;//ak unsigned char --> signed
signed char LedBoostCnt = LED_BOOST;

void interrupt TimerInt(void)
{  

//  if (RBIF)
//  {  // port B change int.
//   	RxData = PORTB;
//    RBIF = 0;
//  }
  RBIF = 0;
  
  if (TMR1IF)
  {  // Timer 1 timeout
    TMR1IF = 0;
    TMR1ON = 0;
    TMR1L = T1_CNT_L;	/* reload timer */
    TMR1H = T1_CNT_H;
    TMR1ON = 1;

    /* LED (7-segm. + LED) mux (incl blink):
    -------------------------------------------------*/    
    
    CatOut = Catode[AnodeIdx];

    if (BlinkDelay-- <= 1)
    {
      BlinkDelay = (MAX_BLINK_DELAY);
      BlinkLys = !BlinkLys;
    }
    if (!BlinkLys) 
    { 	// ingen lys
      CatOut &= BlinkTab[AnodeIdx];
      if (Buzzer != BUZZER_ON)
          DOUT_BUZZER = 0;
    }
    else
    {
      if (Buzzer) 
        DOUT_BUZZER = 1;
    }

    SetCat(0x00);	/* sluk alle LEDs */

    if (AnodeIdx < MAX_ANODE)
      AnodeOut = AnodeIdx;		// skift anode
    else
      AnodeOut = -1;			// sluk display (lysniveaustyring)

    DecodeAnode(AnodeOut);

    SetCat(CatOut);

    if (AnodeIdx == LED_ANODE)
    {
      if (--LedBoostCnt <= 0)
      AnodeIdx++;
    }
    else  
      AnodeIdx++;

    if (AnodeIdx >= MAX_ANODE )
    {  // end of scan
      AnodeIdx = 0;
      LedBoostCnt = LED_BOOST; 
    }   

    if (Timer[0] > 0)
      Timer[0]--;
    if ( i8SelectDevice != SW_SN947_T )
    {
      if (Timer[0] == 0)
        RxIdx = 0;	/* genstart datamodtagelse */
    }
    if (Timer[1] > 0)
      Timer[1]--;
    if (Timer[2] > 0)
      Timer[2]--;
    if (Timer[3] > 0)
      Timer[3]--;
    if (Timer[4] > 0)
      Timer[4]--;
    if (Timer[5] > 0)
      Timer[5]--;
    if (Timer[6] > 0)
      Timer[6]--;
    if (Timer[7] > 0)
      Timer[7]--;
    if (Timer[8] > 0)
      Timer[8]--;
    if (Timer[9] > 0)
      Timer[9]--;
    if (Timer[10] > 0)
      Timer[10]--;
    if (Timer[11] > 0)
      Timer[11]--;
    if (Timer[12] > 0)
      Timer[12]--;
    DisplayActive = 1;	
  }
  
  if (TXIF && TxOn)
  {  // Uart transmitter int.
    if (TxIdx < TxLng)
    {
      //if(( i8SelectDevice == SW_SN947_E )||( i8SelectDevice == SW_SN952 ))
      {
        if (TxIdx == 0)
          TX9D1 = 1;       //resse -> bit 9 = 1 
        else 
          TX9D1 = 0;					// data -> bit 9 altid = 0 
      }
     // else
     //   TX9D1 = 0;
      
      TXREG = ComBuf.IntCom[TxIdx++];	// load data 
    }
    else 
    {
      TxRdy = 1;
      TXIE = 0;	// disable Tx int. 
      TxOn = 0;
    }
  }
  
  if (RCIF && RxOn)
  {  // Uart receiver int.
    RxParity = RX9D1;
    RxData = RCREG;	
    RxErr = 0;					
    
    /*if (FERR OR OERR )  RxErr = 1;*/
    //if(( i8SelectDevice == SW_SN947_E )||( i8SelectDevice == SW_SN952 ))
      Timer[0] = (long)(RXTIMEOUT / TIMER_TICK);
    
    if (RxParity && !RxErr)
    {	/* bit 9 = 1 -> adresse */
      if (!ADDEN1)
        ADDEN1 = 1;		/* afvent ny adresse hvis adr. bit fejlagtigt er sat !! */      	       
      else if ( (RxData == Setup.Rs485Adr) || (RxData == TEST_ADR)  || (RxData == BROADCAST_ADR) )//AK:(RxData == BROADCAST_ADR) mangler i tryk version
      {
        ComBuf.IntCom[0] = RxData;
        RxIdx = 1;	
        ADDEN1 = 0;		/* adresse ok -> enable int. for data */
      }
    }      	  
    else
    { /* bit 9 = 0 -> data */
      if ( (RxIdx < MAX_COMBUF) && (RxIdx >= 0) && !RxErr )
      {
        ComBuf.IntCom[RxIdx++] = RxData;
        if (RxIdx >= (signed char)sizeof(PcHdrType) )		/* header er indlæst */
        {
          if (RxIdx >= ComBuf.PcHeader.Lng)
          {
            RxRdy = 1;		/* hele telegrammet er indlæst */      	          	    
            ADDEN1 = 1;		/* modtag kun adresse */
          }
      	}
      }
      else
      {
        RxErr = 1;
      }	
	  }
      	        	  
    if (RxRdy OR RxErr)
    {
      RCIE = 0;		/* disable rx int. */
      RxOn = 0;
    }
    if (RxErr)
    {
      CREN1 = 0;
      CREN1 = 1;		/* clear OERR-bit */
    }
  }
    
   
}





/********************************************
Funktioner mv. for generelle timere:
*********************************************/

/*---------------------------------------------
Init. af timer.
(Timer tick = 10 msek. -> 
 max tid: 5965 timer !! )

No:   timer nr.
Tid:  tid i msek.
----------------------------------------------*/

void InitTimer( char No, long Tid )
{
	Timer[No] = Tid / TIMER_TICK;
}


/*------------------------------------------
Check af timerudløb.

No:   timer.
-------------------------------------------*/

char Timeout( char No )
{
  return (Timer[No] == 0)? TRUE:FALSE;
}


/***********************************************
Slut funktioner for generelle timere.
***********************************************/



/*-------------------------------------------
Trig watchdog timer:
--------------------------------------------*/
void TrigWatchDog(void)
{
  _asm
     CLRWDT;
  _endasm
}





/*-----------------------------------------------------
Returnerer værdi for aktiveret og afprellet tast.
------------------------------------------------------*/
signed char KeyDetect = 0;
signed char LastKey = 0;
signed char PrelCount = 0;

signed char KeyActive (long KeyTimeout)
{
  signed char IntKey;
  signed char ReturnKey = 0;

  IntKey = 0;
  
  if (!DIN_KEY_AFSTIL)
      IntKey |= KEY_AFSTIL;
  

// DT_JUST
  
  /*if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) || i8SelectDevice == SW_SN947_E )
  {
    if (!DIN_KEY_DN)
      IntKey |= KEY_DN; 
  }
  if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
  {
    if (!DIN_KEY_UP)
        IntKey |= KEY_UP;

  }*/
 

  if (IntKey && (IntKey == LastKey))
  {
    if (++PrelCount > 6)
    {  // afprelning ok
      if (!KeyDetect)
      {
        ReturnKey = LastKey;
        KeyDetect = 1;
        InitTimer(TIMER_REPEAT, MaxRepeatDelay);
        InitTimer(TIMER_SETUP, KeyTimeout);
        InitTimer(TIMER_DISPLAY, DISPLAY_TIMEOUT);
      }
      if (Timeout(TIMER_REPEAT))
      {
        ReturnKey = LastKey+10;
        InitTimer(TIMER_REPEAT, MaxRepeatDelay);
        InitTimer(TIMER_SETUP, KeyTimeout);
        InitTimer(TIMER_DISPLAY, DISPLAY_TIMEOUT);
      }
      PrelCount = 0;
    }
  }
  else 
  {  // init afprelning
    LastKey = IntKey;
    PrelCount = 0;
    KeyDetect = 0;
    ReturnKey = 0;
    InitTimer(TIMER_REPEAT, MaxRepeatDelay);
  }
  
  return ReturnKey;
}

/*---------------------------------------------------------
Set LED lysniveau.
INPUT PARAM. : -     
RETUR        : -                                        
----------------------------------------------------------*/
void SetLedLight(void)
{
  if (Setup.Dspl.LedLight > MAX_LIGHT)
      Setup.Dspl.LedLight = MAX_LIGHT;
  if (Setup.Dspl.LedLight < MIN_LIGHT)
      Setup.Dspl.LedLight = MIN_LIGHT;

  MuxEnd = MAX_ANODE + (MAX_LIGHT - Setup.Dspl.LedLight);
}

/*---------------------------------------------------
Tænd / sluk lysdiode:
0: sluk LED,
1: tænd LED - konstant lys,
2: tænd LED - blinkende.
----------------------------------------------------*/

const char LedCat[2] =    {	/*  D10 - STOP */ 0x02, /*  D11 - OK   */ 0x01 };
void SetLed (char LedNo, char On)
{
  if (On)
    Catode[4] |= LedCat[LedNo];
  else
    Catode[4] &= ~LedCat[LedNo];
  if (On == LED_BLINK)
    BlinkTab[4] &= ~LedCat[LedNo];	// blinkinfo
  else 
    BlinkTab[4] |= LedCat[LedNo];
}

/*----------------------------------------------------------
Konvertering af displaydata til syv-segment  
data (4 karakterer).   

INPUT PARAM. : 	Data : Display data (-1999..+9999).     
				DpPos:	kommapos. (0..3).
				Prefix: Prefix  0 -> PA
								1 -> c (grd. C)
RETUR        : -                                         
----------------------------------------------------------*/
#define DP_MASK		0x80
#define MINUS_MASKE	0x40
#define BLANK		0x00
#define UNDERFLOW	0x08
#define OVERFLOW	0x01
#define DISPL_0		0x3f

#define DISPL_BLANK		0x14		/* displaydata for 'blank' */
#define DISPL_MIDSCORE	0x12		/* displaydata for '-' */

const char DigitCat[21] =  {/* 0 */ 0x3f,
                          	/* 1 */ 0x06,
                           	/* 2 */ 0x5b,
                           	/* 3 */ 0x4f,
                           	/* 4 */ 0x66,
                           	/* 5 */ 0x6d,
                           	/* 6 */ 0x7d,
                           	/* 7 */ 0x07,
                           	/* 8 */ 0x7f,
                           	/* 9 */ 0x6f,
                           	/* A */ 0x77,
                           	/* b */ 0x7c,
                           	/* C */ 0x39,
                           	/* d */ 0x5e,
                           	/* E */ 0x79,
                           	/* F */ 0x71,
                           	/* (10) overscore  */ 0x01,
                           	/* (11) underscore */ 0x08,
                           	/* (12) midscore   */ 0x40,
                           	/* (13) P          */ 0x73,
                           	/* (14) Blank      */ 0x00
                          };


/*---------------------------------------------------------
 * Funktion for at hente den talværdi som vises i displayet
----------------------------------------------------------*/
int u16DisplayDataStore;

int GetDisplayData()
{
  return u16DisplayDataStore;
}

void Display (int Data, char DpPos, char Prefix)
{
  signed char Idx;
  unsigned char Digit;
  int InData;
  
  signed int VarData_1 = 0;

  InData = Data;
  u16DisplayDataStore = Data;

  if (Data < 0)
    Data = -Data;

  /* Display dekodning (D1..D4):
  ---------------------------------*/
  for (Idx = 0; Idx < (MAX_ANODE-1); Idx++)
  {
    Digit = (unsigned char)(Data % 10);
    Buffer[Idx] = DigitCat [Digit];
    Data /= 10; 
  }


  /* Sæt evt. komma:
  --------------------------*/
  if ((DpPos > 0) && (DpPos < (MAX_ANODE-1)))
    Buffer[DpPos] |= DP_MASK;

  /* Leading zero blanking:
  ------------------------------*/
  if (LeadingZeroBlank)
  {
    for (Idx = MAX_ANODE-2; Idx > 0; Idx--)
    {
      Digit = Buffer[Idx];
      if (Digit == DISPL_0)
        Buffer[Idx] = BLANK;
      else  
        break;
    }
  }


  /* check for max. og min. visning:
  ------------------------------------*/
  if ((InData > MAX_DISPL) OR Overload)
    for (Idx = 0; Idx < (MAX_ANODE-1); Idx++)
      Buffer[Idx] = OVERFLOW;

  if (InData < MIN_DISPL)
    for (Idx = 0; Idx < (MAX_ANODE-1); Idx++)
      Buffer[Idx] = UNDERFLOW;


  /* Prefix:
  ------------------------------------------------------*/
  if (Prefix)
  {
    if (Prefix == 2)	/* tryk */
    {
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
      {
        for (Idx = MAX_ANODE-3; Idx >= 0; Idx--)
        Buffer[Idx+2] = Buffer[Idx];
        Buffer[0] = PrefixList_SN947T[Prefix][1];
        Buffer[1] = PrefixList_SN947T[Prefix][0];

        /* check for max. og min. visning:
        ------------------------------------*/
        if ((InData > 99) || Overload)
        {
          Buffer[2] = OVERFLOW;
          Buffer[3] = OVERFLOW;
        }
        if (InData < -9)
        {
          Buffer[2] = UNDERFLOW;
          Buffer[3] = UNDERFLOW;
        }
      }
      else
      {
        for (Idx = MAX_ANODE-2; Idx >= 0; Idx--)
        Buffer[Idx+1] = Buffer[Idx];
        //Buffer[0] = PrefixList[Prefix][0];
        Buffer[0] = BLANK;
        //Buffer[1] = PrefixList[Prefix][0];

        /* check for max. og min. visning:
        ------------------------------------*/
        if ((InData > 999) OR Overload)
        {
         Buffer[1] = OVERFLOW;
          Buffer[2] = OVERFLOW;
          Buffer[3] = OVERFLOW;
        }
        if (InData < -99)
        {
          Buffer[1] = UNDERFLOW;
          Buffer[2] = UNDERFLOW;
          Buffer[3] = UNDERFLOW;
        }
      }
    }
    else    /* temp. */
    {
      for (Idx = MAX_ANODE-2; Idx >= 0; Idx--)
        Buffer[Idx+1] = Buffer[Idx];

      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Buffer[0] = PrefixList_SN947T[Prefix][0];
      else if( i8SelectDevice == SW_SN947_E ) 
        Buffer[0] = PrefixList_SN947E[Prefix][0];
      else if( i8SelectDevice == SW_SN952 ) 
        Buffer[0] = PrefixList_SN952[Prefix][0];

      /* check for max. og min. visning:
      ------------------------------------*/
      if ((InData > 999) OR Overload)
      {
        Buffer[1] = OVERFLOW;
        Buffer[2] = OVERFLOW;
        Buffer[3] = OVERFLOW;
      }
      if (InData < -99)
      {
        Buffer[1] = UNDERFLOW;
        Buffer[2] = UNDERFLOW;
        Buffer[3] = UNDERFLOW;
      }
    }
  }

/* Fortegn:
---------------------*/
  if (InData < 0)
    Buffer[MAX_ANODE-2] |= MINUS_MASKE;



/* Overfør (sync.) data til int.rutine:
--------------------------------------------------*/
  DisplayActive = 0;
  
  if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    VarData_1 = -1;
  
  while (DisplayActive == 0);
  for (Idx = 0; Idx < (MAX_ANODE-1); Idx++)
  {
    Catode[Idx] = Buffer[Idx];  
  }
}



/*----------------------------------------------------------
Visning af data direkte på display.   

Data hentes i global var. 'Buffer'. Index 0 vises i D4 (MSD).

INPUT PARAM. : -
RETUR        : -                                         
--------------------------------------------------------------*/
void DisplayDirect(void)
{
  signed char CatIdx;
  signed char BufIdx;

/* Display dekodning og overførsel(sync.)til char.rutine:
---------------------------------------------------------*/
  DisplayActive = 0;
 
  while (DisplayActive == 0);
  
  CatIdx = 0;
  for (BufIdx = MAX_ANODE-2; BufIdx >= 0; BufIdx--)
  {
    Catode[CatIdx] = Buffer[BufIdx];
    CatIdx++;
  }
}



/*-------------------------------------------------------------
Display tekst i specificeret tidsrum (DsplTime).
Hvis DsplTime = 0, forlades funktion omgående.
--------------------------------------------------------------*/
void DisplayText( TekstType *Tekst, int DsplTime )
{
  memcpy(Buffer,Tekst,TEXT_LNG);
  DisplayDirect();
  InitTimer(TIMER_UTIL, DsplTime);
  do
  {
    TrigWatchDog();
  } while ( !Timeout(TIMER_UTIL) );
}
  


/*--------------------------------------------------------
Aktiverer blink på de specificerede segmenter:
---------------------------------------------------------*/
const char BlinkOff[MAX_ANODE] = { 0xff, 0xff, 0xff, 0xff, 0xff };
const char BlinkAll[MAX_ANODE] = { 0x00, 0x00, 0x00, 0x00, 0x00 };

void DisplayBlink( const char Code[] )
{
  char Idx;

  for (Idx = 0; Idx < MAX_ANODE-1; Idx++)
  {
    BlinkTab[Idx] = Code[Idx];
  }
}
  




/*------------------------------------------------------
Dataindtastning:
-------------------------------------------------------*/
void Indtast( int *Data, char DpPos, int Min, int Max, char RollOver )
{	
  do
  {  
    TrigWatchDog();
    Display( *Data, DpPos, 0 );
    Key = KeyActive(SETUP_TIMEOUT);
    if  (Key == KEY_AFSTIL)
    {
      if (AfstilDir)
      {
        if (++(*Data) > Max)
        {
          if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
          {
            *Data = Max;
          }
          else
          {
            if (RollOver)
              *Data = Min;
            else 
              *Data = Max;
          }
        }
      }
      else
      {
        if (--(*Data) < Min)
          *Data = Min;
      }                
    }
    
    if  (Key == KEY_AFSTIL_CNT)
      AfstilDir = !AfstilDir;	  
  
    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    {
      if  (Key == KEY_UP)
          if (++(*Data) > Max)
                  *Data = Max;
      if (Key == KEY_DN)
          if (--(*Data) < Min)
              *Data = Min;
    }   
    
  } while (!Timeout(TIMER_SETUP) );  	
}


/*---------------------------------------------------------------------
Datavalg.
Aktivering af taster afventets ikke.
----------------------------------------------------------------------*/
void DataValg( int *Data, char DpPos, int Min, int Max, char DsplOn )
{
  TrigWatchDog();
  
  if (DsplOn)	Display( *Data, DpPos, 0 );

  Key = KeyActive(SETUP_TIMEOUT);
  
  if  (Key == KEY_AFSTIL)
  {
    if (AfstilDir)
    {
      if (++(*Data) > Max)
      {
        if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
          *Data = Max;
        else
          *Data = Min;
      }
    }
    else
    {
      if (--(*Data) < Min)
      {
        if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
          *Data = Min;
        else
          *Data = Max;
      }
    }                
  }
  
  if  (Key == KEY_AFSTIL_CNT)
        AfstilDir = !AfstilDir;	  
 
  if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
  {
    if(Key == KEY_UP)
      if(++(*Data) > Max)
        *Data = Max;
    if (Key == KEY_DN)
      if (--(*Data) < Min)
        *Data = Min;
  }
}



/*-------------------------------------------------------------
Datavalg via tekster.

Input:	*Data , pointer til data der skal ændres.
        *Tekst, pointer til teksttabel.
retur:  -
--------------------------------------------------------------*/
void TekstValg(char *Data, TekstType *Tekst, char MaxValg)
{
  int Entry;

  Entry = (int)*Data;
  do
  {
    DataValg(&Entry, 0, 0, MaxValg, 0);
    memcpy(Buffer,Tekst+Entry,TEXT_LNG);
    DisplayDirect();
  } while ( !Timeout(TIMER_SETUP) );

  *Data = (char)Entry;
}

/*-----------------------------------------------------------
 * Set DAC value MCP4716
 * DAC value is 10bit 0-2.495V
-----------------------------------------------------------*/
#define MCP4716_ADR		0xC0
#define MCP4716_CONFIG	0x50	/* Command 010, Ref voltage 10, Power Down 00, Gain 0 */

void SetDACOutput (int u16_DAC_Value)
  {
	//TMR1IE = 0;
	i2c_WriteTo( MCP4716_ADR + i2c_DAC_addr );
	i2c_PutByte( MCP4716_CONFIG );
	i2c_PutByte( u16_DAC_Value >> 2 );
	i2c_PutByte( ( u16_DAC_Value & 0x02 ) << 6 );
	i2c_Stop();	
	TMR1IE = 1;
  }

// Find the I2C address of the MCP4716
// Must be called before setting the DAC
void FindDACAddr ( void )
  {
  char addr_cnt = 0;
  char i2c_ok;
  
  //TMR1IE = 0;
  do
  {
    i2c_ok = i2c_WriteTo( MCP4716_ADR + ( addr_cnt << 1 ) );
    addr_cnt++;
  }
  while ( ( i2c_ok == TRUE ) && ( addr_cnt < 8 ) );
  // No error handling if detection fails
  i2c_DAC_addr = ( addr_cnt - 1 ) << 1;
  i2c_Stop();	
  TMR1IE = 1;
  }

/*-------------------------------------------------------
Init Analog outp. (PWM):
-------------------------------------------------------*/
void InitAout(void)
{
  TMR2IE = 0;		// disable Timer 2 int. 
  T2CON = 0x00;	// post- og prescale = 1:1, timer 2 OFF 
  PR2 = 0xff;		// PWM frekv. (4MHZ xtal) 3,9KHz   
  
  if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
  {
    CCP1CON = 0x0C;	// PWM mode (CCP1)  
  }
  else
  {
   CCP1CON = 0x00;	// RS485 driver mont.  
  }  
  
  CCP2CON = 0x00;	// PWM mode OFF (CCP2)  
  TRISC2 = 0;		// CCP1-pin = output  
  //TRISC1 = 0;		// CCP2-pin = output  
  TMR2ON = 1;		// start timer 2  
}
 
int GetAin (unsigned char Kanal)
{
  unsigned char AdMux;
  char Delay;
  int Data;
  
  if ( ( Kanal == AIN_DIN ) || ( Kanal == AIN_VDD ) ) // Internal ADC
    {
      ADCON1 = ADCON1_INIT;
      ADCON2 = ADCON2_INIT;
      AdMux = Kanal << 2;
      ADCON0 = (ADCON0_INIT | AdMux);
      ADIE = 0;

      for (Delay = 0; Delay < 100; Delay++);	/* acq. time, min 40 usek. */

      GO_DONE = 1;		/* start A/D conv. */
      while (GO_DONE);	/* afvent A/D conv. afsluttet */

      Data = ADRESH;	/* læs resultat */
      Data = Data << 8;
      Data += ADRESL;
    }
    else
    {
      long adc_3425_data = GetAinMCP() * 1000l;
      Data = adc_3425_data / 29361; // Magic number for having same output value for both ADC's
    }

  return Data;  	
}

int xGetAin (unsigned char Kanal)
{
  unsigned char AdMux;
  char Delay;
  int Data;
  
  if( ((i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D)) || (i8SelectDevice == SW_SN952) )
  {

  }
  else if( i8SelectDevice == SW_SN947_E )
  {
    ADCON1 = ADCON1_INIT;
    ADCON2 = ADCON2_INIT;
    AdMux = Kanal << 2;
    ADCON0 = (ADCON0_INIT | AdMux);
    ADIE = 0;

    for (Delay = 0; Delay < 100; Delay++);	/* acq. time, min 40 usek. */

    GO_DONE = 1;		/* start A/D conv. */
    while (GO_DONE);	/* afvent A/D conv. afsluttet */

    Data = ADRESH;	/* læs resultat */
    Data = Data << 8;
    Data += ADRESL;
  }

  return Data;  	
}


/*-----------------------------------------------------------
Int. af A/D conv. MCP3425

-----------------------------------------------------------*/
#define MCP3425_ADR		0xd0
//#define MCP3425_CONFIG	0x94	/* cont. conv. 14 bit */
#define MCP3425_CONFIG	0x98	/* cont. conv. 16 bit, gain: 1 X, cont. mode */
//#define MCP3425_CONFIG	0x9b	/* cont. conv. 16 bit, gain: 8 X, cont. mode */

void InitAinMCP (void)
  {
	//TMR1IE = 0;
	i2c_WriteTo(MCP3425_ADR);
	i2c_PutByte(MCP3425_CONFIG + Setup.ADgain);
	i2c_Stop();	
	TMR1IE = 1;
  }


/*-----------------------------------------------------------
Checker om der er nye A/D data:
Aflæsning af A/D conv. synkroniseres med timer int. rutinen.
-----------------------------------------------------------*/
char ADmcpOk(void)
  {
	int ADData;
	signed char Config;
	char Ok;
	
	//TMR1IE = 0;
	while (i2c_ReadFrom(MCP3425_ADR)) ;
	ADData = i2c_GetByte( 1);
	ADData = ADData << 8;
	ADData = ADData BITAND 0xff00;
	ADData = ADData + i2c_GetByte( 1);
	Config = i2c_GetByte(0);
	i2c_Stop();
	//TMR1IE = 1;
	
	if (Config >= 0)
	    Ok = 1;
	else Ok = 0;
	
  	return Ok;
  }


/*-----------------------------------------------------------
Henter A/D-værdi fra ekstern MCP3425.
Afventer ikke nye data.
Aflæsning af A/D conv. synkroniseres med timer int. rutinen.
-----------------------------------------------------------*/
int GetAinMCP(void)
  {
	int ADData;
	signed char Config;

    //TMR1IE = 0;
    while (i2c_ReadFrom(MCP3425_ADR)) ;
	    ADData = i2c_GetByte( 1);
	    TMR1IE = 1;
	    ADData = ADData << 8;
	    ADData = ADData BITAND 0xff00;
	    //TMR1IE = 0;
	    ADData = ADData + i2c_GetByte( 1);
	    Config = i2c_GetByte(0);
	    //i2c_GetString(&ADData, sizeof ADData);
	    i2c_Stop();
    	TMR1IE = 1;
	
  	return ADData;
  }




/*-----------------------------------------
Init. af midling.
------------------------------------------*/
#define MAX_COUNT   100  	/* tot. antal målinger for filtrering */
#define NEW_COUNT   80  	/* antal målinger for ny værdi (8/10) */
#define MAX_AVG		3		/* antal midlingsfunktioner */
int AvgNbr[MAX_AVG] = { 200, 200, 200 };	/* antal målinger der midles (temp., Co2, sentemp.) */
const int AvgWin[MAX_AVG] = { 20, 200, 20 };	/* vindue for midling */

int UsedAvg[MAX_AVG] = { 0, 0, 0 };
float NewAvg[MAX_AVG] = { 0, 0, 0 };
signed char NewMidCount[MAX_AVG] = { 0, 0, 0 };
signed char AllCount[MAX_AVG] = { 0, 0, 0 };
int LastNewMid[MAX_AVG] = { 0, 0, 0 };



void InitAvg ( int InitData, char Ch )
  {
  	UsedAvg[Ch] = InitData;
  	NewAvg[Ch] = (float)InitData;
  }


/*---------------------------------------------------------------------
Midling af analog værdi.
-----------------------------------------------------------------------*/
int NewAvgInt[MAX_AVG];



int Avg (int InData, char Ch, char Res, char FilterOn)
  {
    float FInData;
    
	/* Udregn ny middelværdi.
	--------------------------------------*/
	NewAvg[Ch] += ((float)InData - NewAvg[Ch]) / (float)AvgNbr[Ch];
    NewAvgInt[Ch] = (int)(NewAvg[Ch]/* + 0.5*/);    

	/* Hvis forskellen mellem ny analog værdi og
	sidst anvendte midlede værdi er større end vindue -
	overskrives middelværdi med ny analog værdi:
	---------------------------------------------------*/
    if ( ((InData - UsedAvg[Ch]) >= AvgWin[Ch]) OR ((UsedAvg[Ch] - InData) >= AvgWin[Ch]) )
      {
      	FInData = (float)InData;
  	    NewAvg[Ch] = FInData;
  	    NewAvgInt[Ch] = InData;
      }


	/* Hvis forskellen mellem sidst anvendte middelværdi og
	   ny middelværdi er større end '1 deling' -
	   opdateres anvendt middelværdi umiddelbart:
	---------------------------------------------------------*/
	if ( ((UsedAvg[Ch] - NewAvgInt[Ch]) > Res) OR
	     ((NewAvgInt[Ch] - UsedAvg[Ch]) > Res) OR !FilterOn )
	  {
		  UsedAvg[Ch] = NewAvgInt[Ch];
		  AllCount[Ch] = 0;
		  NewMidCount[Ch] = 0;
	  }
	else
	  {
		// Hvis forskellen mellem ny middelværdi og
		// gammel middelværdi er '1 deling' (eller 0) -
		// opdateres middelværdien kun hvis den ny analoge værdi
		// forekommer oftere end den gamle middelværdi:
		//-------------------------------------------------------
		if ( NewAvgInt[Ch] != UsedAvg[Ch])
		  {
		    LastNewMid[Ch] = NewAvgInt[Ch];
		    NewMidCount[Ch]++;
		  }
		if (++AllCount[Ch] >= MAX_COUNT)
		  {
			if (NewMidCount[Ch] >= NEW_COUNT)
			  {
			    UsedAvg[Ch] = LastNewMid[Ch];
			  }
			AllCount[Ch] = 0;
			NewMidCount[Ch] = 0;
		  }
	  }


	return UsedAvg[Ch];
  }



  
/*------------------------------------------------------
Indlæs og skaler rumtemperatur.

LM35 føler: 10mV / grd.C
A/D ref. 2,5V -> A/D full scale = 2500mV.
A/D full scale i grd. C: 2500mV / 10mV = 250.
Opløsning: 250 grd. / 1023 = 0,24 grd.C pr. count.
--------------------------------------------------------*/
#define AD_FSGRD	250			/* A/D conv. full scale i grd.C */
#define TEMP_SCALE	10			/* temperatur skalering - xx,x grd.C */

int GetRoomTemp(void)
  {
  	long Temp = 0;

// 	Temp = (long)Avg( GetAin(AIN_TMP), AVG_TEMP, 1, 1);	/* midlet temperatur i count */
// 	Temp = (Temp * TEMP_SCALE * AD_FSGRD) / AIO_FS;		/* temp. i 0,1 grd.C */
// 	Temp += (long)Setup.TempSU.Offset;					/* korrektion */
// 	Temp /= TEMP_RES;
// 	Temp *= TEMP_RES;									/* afrund til ønsket opløsning: 0,5 grd */
  	return Temp;
  }



/*------------------------------------------------------
Returnerer værdi for evt. reguleringstype -
d.v.s. Co2 eller temperatur (m/u regulering).
Hvis Setup.Reg.Mode = REGM_OFF og Index = OUT_TEMP,
returneres AOSU_TEMP.
-------------------------------------------------------*/
char GetRegType( void )
{
 	char cRegType;
  	
	switch (Setup.Reg.Mode)
  {
  	case REGM_OFF:
  	  if (Setup.AoutSU0.Mode == OUT_TEMP)
 	      cRegType = AOSU_TEMP;
  	  else cRegType = AOSU_CO2;
	  	  break;

    case REGM_CO2:
	  case REGM_CO2TEMP:
	  	  cRegType = AOSU_CO2;
	  break;
	  
    case REGM_TEMP:
	  case REGM_TEMPCO2:
	    cRegType = AOSU_TEMP;
	  break;
	  
    default:
	    cRegType = AOSU_CO2;
	  }
  
	return cRegType;
}
  


/*---------------------------------------------------------
Udregning af CO2 gain:
---------------------------------------------------------*/
#define MAX_CO2TABEL_IN 	 1000
#define MAX_CO2TABEL_OUT  	10000

#define CO2_SEGM		11	/* antal segmenter i CO2 tabel */
#define CO2TABEL_STEP   100			/* MAX_CO2TABEL_IN / (CO2_SEGM-1)  */


void UdregnCo2Gain( void )
  {
  	Co2LinGain = (float)(Setup.CO2SU.MaxDisplay[GetRegType()] - Setup.CO2SU.MinDisplay[GetRegType()]) / (Setup.CO2SU.MaxInput - Setup.CO2SU.MinInput);	
  }

/*---------------------------------------------------------------------
Indlæs og skaler CO2 værdi.

----------------------------------------------------------------------*/
int GetCo2(void)
{
  int Co2Signal;


  if( i8SelectDevice != SW_SN952 )
  {
    Co2Signal = GetAin(AIN_PRES); 
  }
  else
  {
    Co2Signal = xGetAin(AIN_PRES);
  }

  return Co2Signal;
}
  
  
/*-------------------------------------------------------
Justering af aout - værdi:
--------------------------------------------------------*/
void JusterAout( int *Data, char Ch )
{
	do
  {  
		TrigWatchDog();
		
    //SetAout( *Data, Ch );
    SetDACOutput(*Data);
    
		Display( *Data, 0, 0 );
		Key = KeyActive(SETUPAO_TIMEOUT);

		if (Key == KEY_AFSTIL)
	  {
		  if (AfstilDir)
		  {
		    if (++(*Data) > AIO_FS)
            *Data = AIO_FS;
      }
      else
      {
		    if (--(*Data) < 0)
          *Data = 0;
      }                
    }
		
    if  (Key == KEY_AFSTIL_CNT)
		  AfstilDir = !AfstilDir;	  
		
    if  (Key == KEY_UP)
		  if (++(*Data) > AIO_FS)
			    *Data = AIO_FS;
		
    if (Key == KEY_DN)
			if (--(*Data) < 0)
		    *Data = 0;
	  
  } while (!Timeout(TIMER_SETUP) );
}

/*------------------------------------------------------
Returnerer værdi for analog outputtype -
d.v.s. Co2 eller temperatur (m/u regulering).
-------------------------------------------------------*/
char GetAoType( char Ch )
{
	char cRegType;
 	char Mode;
  	
 	if (Ch == 0)
    Mode = Setup.AoutSU0.Mode;
 	else
    Mode = Setup.AoutSU1.Mode;
  	
  	if (Mode > OUT_TEMP)
  	  cRegType = GetRegType();		/* udgangssignal er regulatoroutput */
  	else 
      cRegType = Mode;
  	    
	return cRegType;
}

/*---------------------------------------------------------
Skaler og load Aout:
----------------------------------------------------------*/
#define MAX_OUTPART		100		/* max spjældpos. (Aout): 100 % */

/*---------------------------------------------------------
 * Funktion for at hente hvad der sendes ud på den analoge udgang i 0,1V
----------------------------------------------------------*/
int u16OutputDataStore;

int GetOutputValue()
{
  return (int)( (float)u16OutputDataStore * ( 2.495f / 1024.0f * 4.33333f * 10.0f ) );
}

void LoadAout ( void )
{
  int OutData;
  char MsgIdx;
  char cRegType;

  if( (i8SelectDevice == SW_SN947_T) || (i8SelectDevice == SW_SN947_D) )
  {
    MsgIdx = Setup.AoutSU1.Mode;
    cRegType = GetAoType(1);
    OutData = MsgData[MsgIdx] - Setup.AoutSU1.Min[cRegType];
    OutData = (int)(OutData * Aout1Gain + 0.5);
  
    if (OutData < 0)
  	  OutData = 0;
  	
    Out1Part = (char)( (float)OutData / (Setup.AoutSU1.MaxOut - Setup.AoutSU1.MinOut) * 100 );
    if (Out1Part > MAX_OUTPART)
      Out1Part = MAX_OUTPART;
  	
    OutData += Setup.AoutSU1.MinOut;
    if (OutData > Setup.AoutSU1.MaxOut)
      OutData = Setup.AoutSU1.MaxOut;
  
  }
  else if(i8SelectDevice == SW_SN947_E) // || (i8SelectDevice == SW_SN952) )
  {
    MsgIdx = Setup.AoutSU0.Mode;
    cRegType = GetAoType(0);
    
    OutData = MsgData[MsgIdx] - Setup.AoutSU0.MinOut; 
    
    OutData = (int)(OutData * Aout0Gain + 0.5);

    if (OutData < 0)
      OutData = 0;

    Out0Part = (char)( (float)OutData / (Setup.AoutSU0.MaxOut - Setup.AoutSU0.MinOut) * 100 );
    if (Out0Part > MAX_OUTPART)
      Out0Part = MAX_OUTPART;

    OutData += Setup.AoutSU0.MinOut;
    if (OutData > Setup.AoutSU0.MaxOut)
      OutData = Setup.AoutSU0.MaxOut;

    if (MsgData[MsgIdx] < 0)		// værdi = -1: aout går på 0 (ikke min) 
      OutData = 0;
  }
  else if ( i8SelectDevice == SW_SN952 )
  {
    MsgIdx = Setup.Dspl.Select;
    OutData = MsgData[MsgIdx];

    OutData = Setup.AoutSU0.MinOut + (int)( (float)OutData * ( Setup.AoutSU0.MaxOut - Setup.AoutSU0.MinOut ) / 100 );
    if (OutData > Setup.AoutSU0.MaxOut)
      OutData = Setup.AoutSU0.MaxOut;
    
  // Convert 0-1000 equal to 0-10V to DAC ticks 0-1023 equal to 0-2.495. Analog buffer gain x4.33
    // 1 DAC tick = 2.495/1024*4.3333 = 0.010558
    OutData = (int)( (float) OutData * 1024 / ( 10 * 2.495f * 4.33333f ) + 0.5f );
  }
  
  u16OutputDataStore = OutData;
  
  SetDACOutput(OutData);
}

/*-----------------------------------------------------------
Load display:
Hvis mode med aouto sluk er valgt, blankes display
ved timeout af 'TIMER_DISPLAY'.
------------------------------------------------------------*/
void LoadDisplay( void )
{
	char MsgIdx;
    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    {
      MsgIdx = Setup.Dspl.Select;
      
      if ( Setup.Dspl.Mode > LAST_DMON )
      {
        if ( Timeout(TIMER_DISPLAY) ) 
          DisplayOff = 1;
        else 
          DisplayOff = 0;
      }
      Display( MsgData[MsgIdx], MsgDataDp[MsgIdx], Setup.Unit /*PrefixIdx[MsgIdx]*/ );
    }
    else if( i8SelectDevice == SW_SN947_E )
    {
      if (Energy)
      {
        DisplayText( EnergyText_SN947E, 0 );
      }
      else
      {
        MsgIdx = Setup.Dspl.Select;
        if ( Setup.Dspl.Mode > LAST_DMON )
        {
          if ( Timeout(TIMER_DISPLAY) ) 
            DisplayOff = 1;
          else 
            DisplayOff = 0;
        }

        if ((Setup.DioMode == cDIOM_IN0) OR (Setup.DioMode == cDIOM_INPOWEROK))
          Display( MsgData[MsgIdx], MsgDataDp[MsgIdx], 0 );
        else
          Display( MsgData[MsgIdx], MsgDataDp[MsgIdx], PrefixIdx[MsgIdx] );
      }
    }
    else if( i8SelectDevice == SW_SN952 )
    {
  	  if (Energy)
  	    DisplayText( EnergyText_SN952, 0 );
  	  else
  	  {
	      MsgIdx = Setup.Dspl.Select;
	      if ( Setup.Dspl.Mode > LAST_DMON )
        {
	        if ( Timeout(TIMER_DISPLAY) ) 
            DisplayOff = 1;
		      else 
            DisplayOff = 0;
        }

        Display( MsgData[MsgIdx], MsgDataDp[MsgIdx], Setup.Unit /*PrefixIdx[MsgIdx]*/ ); 
  	  }
    }
}





/*-----------------------------------------------------
Opdatering af setpunkt.
------------------------------------------------------*/
void LoadSetpunkt(void)
{
  if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
  {
    MsgData[OUT_SET] = Setup.Reg.Setpunkt[GetRegType()];
    MsgDataDp[OUT_SET] = RegTypeDp[GetRegType()];
    MsgDataDp[OUT_REG] = RegTypeDp[GetRegType()];
    PrefixIdx[OUT_SET] = GetRegType();
    PrefixIdx[OUT_REG] = GetRegType();
  }
  else if( i8SelectDevice == SW_SN947_E )
  {
    if ((Setup.DioMode == cDIOM_IN0) OR (Setup.DioMode == cDIOM_INPOWEROK))
      MsgData[OUT_SET] = Setup.EnEnergyMode;
    else
      MsgData[OUT_SET] = Setup.Reg.Setpunkt[GetRegType()];

    MsgDataDp[OUT_SET] = RegTypeDp[GetRegType()];
    MsgDataDp[OUT_REG] = RegTypeDp[GetRegType()];
    PrefixIdx[OUT_SET] = GetRegType();
    PrefixIdx[OUT_REG] = GetRegType();
  }
  else if( i8SelectDevice == SW_SN952 )
  {
    if ( (Setup.DioMode == cDIOM_IN0) OR (Setup.DioMode == cDIOM_OUTON) OR (Setup.DioMode == cDIOM_OUTOFF))
      MsgData[OUT_SET] = Setup.EnEnergyMode;
    else
      MsgData[OUT_SET] = Setup.Reg.Setpunkt[GetRegType()];

    MsgDataDp[OUT_SET] = RegTypeDp[GetRegType()];
    MsgDataDp[OUT_REG] = RegTypeDp[GetRegType()];
    PrefixIdx[OUT_SET] = GetRegType();
    PrefixIdx[OUT_REG] = GetRegType();
  } 
}






/* TODO Missing ------------------------------------------------------------
Check digital input (hvis input modes) -
eller opdater digital output (relæ) og LEDs.
-------------------------------------------------------------*/
/*  ------------------------------------------------------------
Check digital input (hvis input modes) -
eller opdater digital output (relæ) og LEDs.
-------------------------------------------------------------*/
char AlarmDelayStartet  = 0;
char DinInvert          = 0;

void CheckDIO( void )
{
  char cRegType;
  char SetpEqAin;
  int SetpunktKorr;
  
  static char cRequest_LED_RED = LED_OFF;
  static char cRequest_LED_GREEN = LED_OFF;
  static char cRequest_Buzzer = 0;
//  static char cRequest_AfstilLyd = 0;
  static const char *pRequest_DisplayBlink = BlinkOff;

  cRegType = GetRegType();
  SetpEqAin = 0;
  SetpunktKorr = Setup.Reg.Setpunkt[cRegType];

  if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
  {
  	switch (Setup.DioMode)
  	  {
  	  	case DIOM_INALARM:
  	  	case DIOM_INTAVS:
  	  	case DIOM_IN0:
  	  	case DIOM_INLOW:
  	  	case DIOM_INHIGH:
  	  	case DIOM_INSETPINP:
  	  	  if (GetAin(AIN_DIN) < 512)
  	  	      InitTimer(TIMER_RAMPE, (long)Setup.DinTO * DIN_TIMERSCALE);	// DIN aktiveret
  	  	  if ( !Timeout(TIMER_RAMPE) )
  	  	    {
  	  	      switch(Setup.DioMode)
  	  	        {
	  	  	      case DIOM_INALARM:
  	  	            cRequest_LED_RED = LED_OFF; //SetLed( LED_RED, LED_OFF );
  	  	            cRequest_LED_GREEN = LED_ON; //SetLed( LED_GREEN, LED_ON );
  	  	            pRequest_DisplayBlink = BlinkOff; //DisplayBlink(BlinkOff);
  	  	            cRequest_Buzzer = 0; //Buzzer = 0;
                    if ( PowerFail == 0 ) //Hack, do not allow AfstilLyd during power fail
                    {
    	  	            AfstilLyd = 0;
                    }
	  	  	        break;
	  	  	      case DIOM_INTAVS:
	  	  	        TavsAlarm = 1;
	  	  	        break;
  	  	          case DIOM_IN0:
		            MsgData[OUT_REG]  = -1;
  	  	            break;
  	  	          case DIOM_INLOW:
                    if (Setup.AoutSU0.Mode == OUT_SET)
                      {
  	  	                MsgData[OUT_SET] = Setup.Reg.Setpunkt[cRegType] - Setup.Reg.DinOffset[cRegType];
                        SetpunktKorr = MsgData[OUT_SET];
                      }
                    else
                      {
  	  	                MsgData[OUT_REG] -= Setup.Reg.DinOffset[cRegType];
  	  	                if (MsgData[OUT_REG] < 0)
  	  	                    MsgData[OUT_REG] = 0;
                      }
  	  	            break;
  	  	          case DIOM_INHIGH:
                    if (Setup.AoutSU0.Mode == OUT_SET)
                      {
  	  	                MsgData[OUT_SET] = Setup.Reg.Setpunkt[cRegType] + Setup.Reg.DinOffset[cRegType];
                        SetpunktKorr = MsgData[OUT_SET];
                      }
                    else
                      {
  	  	                MsgData[OUT_REG] += Setup.Reg.DinOffset[cRegType];
  	  	                if (MsgData[OUT_REG] > MAX_DISPL)
  	  	                    MsgData[OUT_REG] = MAX_DISPL;
                      }
  	  	            break;
  	  	          case DIOM_INSETPINP:
  	  	            MsgData[OUT_SET] = MsgData[OUT_CO2];
  	  	            SetpEqAin = 1;
  	  	            break;
  	  	          default:;
  	  	        }
  	  	    }
  	  	  else
  	  	    {	// DIN (+delay) ikke aktiv	  	  	   
  	  	      switch(Setup.DioMode)
  	  	        {
	  	  	      case DIOM_INALARM:
  	  	            cRequest_LED_RED = LED_BLINK; //SetLed( LED_RED, LED_BLINK );
  	  	            cRequest_LED_GREEN = LED_OFF; //SetLed( LED_GREEN, LED_OFF );
  	  	            pRequest_DisplayBlink = BlinkAll; //DisplayBlink(BlinkAll);
                    if (Setup.AlarmLyd && !AfstilLyd)
                        cRequest_Buzzer = BUZZER_BLINK; //Buzzer = BUZZER_BLINK;
                    else cRequest_Buzzer = 0; //Buzzer = 0;
	  	  	        break;
                  case DIOM_INLOW:
                  case DIOM_INHIGH:
  	  	          case DIOM_INSETPINP:
  	  	            LoadSetpunkt();
  	  	            break;
  	  	          default:;
  	  	        }
	  	  	}
  	  	  break;

  	  	case DIOM_INSETPINPL:
  	  	  if (GetAin(AIN_DIN) > 512)
  	  	      InitTimer(TIMER_RAMPE, (long)Setup.DinTO * DIN_TIMERSCALE);
  	  	  if ( !Timeout(TIMER_RAMPE) )
  	  	    {
  	  	      switch(Setup.DioMode)
  	  	        {
  	  	          case DIOM_INSETPINPL:
  	  	            MsgData[OUT_SET] = MsgData[OUT_CO2];
  	  	            SetpEqAin = 1;
  	  	            break;
  	  	          default:;
  	  	        }
  	  	    }
  	  	  else
  	  	    {	// DIN (+delay) ikke aktiv	  	  	   
  	  	      switch(Setup.DioMode)
  	  	        {
  	  	          case DIOM_INSETPINPL:
  	  	            LoadSetpunkt();
  	  	            break;
  	  	          default:;
  	  	        }
	  	  	}
  	  	  break;


  	  	case DIOM_OUTON:
  	  	case DIOM_OUTOFF:
  	  	  break;

  	  	default:;
      } // switch (Setup.DioMode).....
        
     /* Check om alarmgrænse er overskredet:  
     -------------------------------------------------*/
     if (Setup.DioMode != DIOM_INALARM)
        {
  	  	  if ( ( (MsgData[cRegType] >= SetpunktKorr + Setup.Reg.Limit[cRegType]) && ((Setup.Amode == AMODE_HIGH) || (Setup.Amode == AMODE_WIN)) ) ||
  	  	       ( (MsgData[cRegType] <= SetpunktKorr - Setup.Reg.Limit[cRegType]) && ((Setup.Amode == AMODE_LOW ) || (Setup.Amode == AMODE_WIN)) ) )
  	  	    {
  	  	      if (!AlarmDelayStartet)
  	  	        {
  	  	          InitTimer(TIMER_ALARM, (long)Setup.AlarmDelay * DIN_TIMERSCALE);
  	  	          AlarmDelayStartet = 1;
  	  	        }
  	  	      if ( Timeout(TIMER_ALARM) )
  	  	        {
  	  	          cRequest_LED_RED = LED_BLINK; //SetLed( LED_RED, LED_BLINK );
  	  	          cRequest_LED_GREEN = LED_OFF; //SetLed( LED_GREEN, LED_OFF );
  	  	          SetpEqAin = 0;
  	  	          pRequest_DisplayBlink = BlinkAll; //DisplayBlink(BlinkAll);
                  if (Setup.AlarmLyd && !AfstilLyd && !TavsAlarm)
                      cRequest_Buzzer = BUZZER_BLINK; //Buzzer = BUZZER_BLINK;
                  else cRequest_Buzzer = 0; //Buzzer = 0;
  	  	          
  	  	          if (Setup.DioMode == DIOM_OUTON)
  	  	              DOUT_ALARM = 1;
  	  	          else if (Setup.DioMode == DIOM_OUTOFF) 
  	  	              DOUT_ALARM = 0;
  	  	        }
  	  	    }
  	  	  else 
  	  	    {
	  	  	  if (!SetpEqAin)
	  	  	    {
  	  	          cRequest_LED_RED = LED_OFF; //SetLed( LED_RED, LED_OFF );
  	  	          cRequest_LED_GREEN = LED_ON; //SetLed( LED_GREEN, LED_ON );
  	  	        }
  	  	      pRequest_DisplayBlink = BlinkOff; //DisplayBlink(BlinkOff);
  	  	      cRequest_Buzzer = 0; //Buzzer = 0;
              if ( PowerFail == 0 ) //Hack, do not allow AfstilLyd during power fail
              {
    	  	      AfstilLyd = 0;
              }
  	  	      if (Setup.DioMode == DIOM_OUTON)
  	  	         DOUT_ALARM = 0;
  	  	      else if (Setup.DioMode == DIOM_OUTOFF)
  	  	         DOUT_ALARM = 1;
  	  	      AlarmDelayStartet = 0;
  	  	    }
  	  	}
  	 if (SetpEqAin)
  	   {
  	     cRequest_LED_RED = LED_ON; //SetLed( LED_RED, LED_ON );
  	     cRequest_LED_GREEN = LED_OFF; //SetLed( LED_GREEN, LED_OFF );
  	   }
  }
  else if( i8SelectDevice == SW_SN947_E )
  {
  	switch (Setup.DioMode)
  	  {
  	  	case DIOM_INALARM_SN947E:
  	  	case DIOM_INTAVS_SN947E:
  	  	case DIOM_IN0_SN947E:
  	  	case DIOM_INPOWEROK_SN947E:
        case DIOM_INLOW_SN947E:
  	  	case DIOM_INHIGH_SN947E:
  	  	case DIOM_INSETPINP_SN947E:
  	  	  if (!DIN_DIGINP)
  	  	      InitTimer(TIMER_RAMPE, (long)Setup.DinTO * DIN_TIMERSCALE);	// DIN aktiveret
  	  	  if ( !Timeout(TIMER_RAMPE) )
  	  	  {
            switch(Setup.DioMode)
            {
              case DIOM_INALARM_SN947E:
                  cRequest_LED_RED = LED_OFF; //SetLed( LED_RED, LED_OFF );
                  cRequest_LED_GREEN = LED_ON; //SetLed( LED_GREEN, LED_ON );
                  pRequest_DisplayBlink = BlinkOff; //DisplayBlink(BlinkOff);
                  cRequest_Buzzer = 0; //Buzzer = 0;
                  if ( PowerFail == 0 ) //Hack, do not allow AfstilLyd during power fail
                  {
                    AfstilLyd = 0;
                  }
              break;
              case DIOM_INTAVS_SN947E:
                TavsAlarm = 1;
              break;
              case DIOM_IN0_SN947E:
                //MsgData[OUT_REG]  = -1;
                if (Setup.DinToggle)
                {
                  if (!DinInvert)
                    {
                    DinInvert = 1;
                    Energy = !Energy;
                  }
                }
                else Energy = 0;			
                  break;
              case DIOM_INPOWEROK_SN947E:
                PowerFail = 0;
              break;
              case DIOM_INLOW_SN947E:
                MsgData[OUT_REG] -= Setup.Reg.DinOffset[cRegType];
                  if (MsgData[OUT_REG] < 0)
                      MsgData[OUT_REG] = 0;
              break;
              case DIOM_INHIGH_SN947E:
                MsgData[OUT_REG] += Setup.Reg.DinOffset[cRegType];
                if (MsgData[OUT_REG] > MAX_DISPL)
                  MsgData[OUT_REG] = MAX_DISPL;
                break;
              case DIOM_INSETPINP_SN947E:
                MsgData[OUT_SET] = MsgData[OUT_CO2];
                SetpEqAin = 1;
              break;
                default:;
            }
  	  	  }
  	  	  else
          {	// DIN (+delay) ikke aktiv	  	  	   
            switch(Setup.DioMode)
            {
              case DIOM_INALARM_SN947E:
                  cRequest_LED_RED = LED_BLINK; //SetLed( LED_RED, LED_BLINK );
                  cRequest_LED_GREEN = LED_OFF; //SetLed( LED_GREEN, LED_OFF );
                  pRequest_DisplayBlink = BlinkAll; //DisplayBlink(BlinkAll);
                  if (Setup.AlarmLyd && !AfstilLyd)
                      cRequest_Buzzer = BUZZER_BLINK; //Buzzer = BUZZER_BLINK;
                  else cRequest_Buzzer = 0; //Buzzer = 0;
              break;
              case DIOM_INSETPINP_SN947E:
                LoadSetpunkt();
              break;
              case DIOM_IN0_SN947E:
                if (!Setup.DinToggle)
                  Energy = 1;
                DinInvert = 0;
              //LoadSetpunkt();
              break;
              case DIOM_INPOWEROK_SN947E:
                PowerFail = 1;
              break;
            
              default:;
            }
          }
        break;

  	  	case DIOM_INSETPINPL_SN947E:
  	  	  if (DIN_DIGINP)
  	  	      InitTimer(TIMER_RAMPE, (long)Setup.DinTO * DIN_TIMERSCALE);
  	  	  if ( !Timeout(TIMER_RAMPE) )
  	  	    {
  	  	      switch(Setup.DioMode)
  	  	        {
  	  	          case DIOM_INSETPINPL_SN947E:
  	  	            MsgData[OUT_SET] = MsgData[OUT_CO2];
  	  	            SetpEqAin = 1;
  	  	            break;
  	  	          default:;
  	  	        }
  	  	    }
  	  	  else
  	  	    {	// DIN (+delay) ikke aktiv	  	  	   
  	  	      switch(Setup.DioMode)
  	  	        {
  	  	          case DIOM_INSETPINPL_SN947E:
  	  	            LoadSetpunkt();
  	  	            break;
  	  	          default:;
  	  	        }
	  	  	}
  	  	  break;


  	  	case DIOM_OUTON_SN947E:
  	  	case DIOM_OUTOFF_SN947E:
  	  	  break;

  	  	default:;
      } // switch (Setup.DioMode).....
        
     /* Check om alarmgrænse er overskredet:  
     -------------------------------------------------*/
     if ( ( Setup.DioMode != DIOM_INALARM_SN947E ) && !Energy )
       {
  	  	  if (  (MsgData[cRegType] >= Setup.Reg.Setpunkt[cRegType] + Setup.Reg.Limit[cRegType]) ||
  	  	        ( (MsgData[cRegType] <= Setup.Reg.Setpunkt[cRegType] - Setup.Reg.Limit[cRegType]) && (Setup.DioMode != DIOM_IN0_SN947E) && (Setup.DioMode != DIOM_INPOWEROK_SN947E) )
                 && Timeout(TIMER_ONDELAY) )
  	  	    {
  	  	      if (!AlarmDelayStartet)
  	  	        {
  	  	          InitTimer(TIMER_ALARM, (long)Setup.AlarmDelay * DIN_TIMERSCALE);
  	  	          AlarmDelayStartet = 1;
  	  	        }
  	  	      if ( Timeout(TIMER_ALARM) )
  	  	        {
  	  	          cRequest_LED_RED = LED_BLINK; //SetLed( LED_RED, LED_BLINK );
  	  	          cRequest_LED_GREEN = LED_OFF; //SetLed( LED_GREEN, LED_OFF );
  	  	          SetpEqAin = 0;
  	  	          pRequest_DisplayBlink = BlinkAll; //DisplayBlink(BlinkAll);
                  if (Setup.AlarmLyd && !AfstilLyd && !TavsAlarm)
                      cRequest_Buzzer = BUZZER_BLINK; //Buzzer = BUZZER_BLINK;
                  else cRequest_Buzzer = 0; //Buzzer = 0;
  	  	          
  	  	          if (Setup.DioMode == DIOM_OUTON_SN947E)
  	  	              DOUT_ALARM = 1;
  	  	          else if (Setup.DioMode == DIOM_OUTOFF_SN947E) 
  	  	              DOUT_ALARM = 0;
  	  	        }
  	  	    }
  	  	  else 
  	  	    {
	  	  	  if (!SetpEqAin)
	  	  	    {
  	  	          cRequest_LED_RED = LED_OFF; //SetLed( LED_RED, LED_OFF );
  	  	          cRequest_LED_GREEN = LED_ON; //SetLed( LED_GREEN, LED_ON );
  	  	        }
  	  	      pRequest_DisplayBlink = BlinkOff; //DisplayBlink(BlinkOff);
  	  	      cRequest_Buzzer = 0; //Buzzer = 0;
              if ( PowerFail == 0 ) //Hack, do not allow AfstilLyd during power fail
              {
    	  	      AfstilLyd = 0;
              }
  	  	      if (Setup.DioMode == DIOM_OUTON_SN947E)
  	  	         DOUT_ALARM = 0;
  	  	      else if (Setup.DioMode == DIOM_OUTOFF_SN947E)
  	  	         DOUT_ALARM = 1;
  	  	      AlarmDelayStartet = 0;
  	  	    }
  	  	}
  	 if (SetpEqAin)
  	   {
  	     cRequest_LED_RED = LED_ON; //SetLed( LED_RED, LED_ON );
  	     cRequest_LED_GREEN = LED_OFF; //SetLed( LED_GREEN, LED_OFF );
  	   }
		
	 if (Energy)
	   {
		 if ( ((Setup.DioMode == DIOM_IN0_SN947E) || (Setup.DioMode == DIOM_INPOWEROK_SN947E)) && Timeout(TIMER_DOUTOFFDELAY) )
		     DOUT_ALARM = 0;
  	  	 cRequest_LED_RED = LED_ON; //SetLed( LED_RED, LED_ON );
  	  	 cRequest_LED_GREEN = LED_OFF; //SetLed( LED_GREEN, LED_OFF );
  	  	 pRequest_DisplayBlink = BlinkOff; //DisplayBlink(BlinkOff);
  	  	 //Buzzer = 0;
		 LoadSetpunkt();
		 if ( Timeout(TIMER_ENERGI) )
		   {
         cRequest_Buzzer = 0; //Buzzer = 0;
		   }
		 else
		   {
          if (Setup.AlarmLyd)
            cRequest_Buzzer = BUZZER_BLINK; //Buzzer = BUZZER_BLINK;
          else 
            cRequest_Buzzer = 0; //Buzzer = 0;
		   }
		 InitTimer(TIMER_ONDELAY, Setup.OnDelay * 1000);
		 InitTimer(TIMER_OFFDELAY, (long)Setup.EnergyModeDelay * OFF_DELAY_SCALE);
	   }
	  else 
	    {
		  LoadSetpunkt();
		  if ((Setup.DioMode == DIOM_IN0_SN947E) || (Setup.DioMode == DIOM_INPOWEROK_SN947E))
		      DOUT_ALARM = 1;
		  InitTimer(TIMER_DOUTOFFDELAY, (long)Setup.DoutOffDelay * 1000);
		  InitTimer(TIMER_ENERGI, 2000);
		}
  }
  else if( i8SelectDevice == SW_SN952 )
  {
  	switch (Setup.DioMode)
  	  {
  	  	case DIOM_INALARM:
  	  	case DIOM_INTAVS:
  	  	case DIOM_IN0:
  	  	case DIOM_INLOW:
  	  	case DIOM_INHIGH:
  	  	case DIOM_INSETPINP:
  	  	case DIOM_OUTON:
  	  	case DIOM_OUTOFF:
  	  	  if (!DIN_DIGINP)
            {
              if ( ( Setup.DioMode == DIOM_IN0 ) && ( ( Setup.DinToggle == TOGGLEMODE_OFFL) || ( Setup.DinToggle == TOGGLEMODE_ONL ) ) )
                      InitTimer(TIMER_RAMPE, (long)Setup.DinTO * DIN_TIMERSCALEL);	// DIN aktiveret - tid i min.
  	  	      else InitTimer(TIMER_RAMPE, (long)Setup.DinTO * DIN_TIMERSCALE);	// DIN aktiveret - tid i se.
            }
  	  	  if ( !Timeout(TIMER_RAMPE) )
  	  	    {
  	  	      switch(Setup.DioMode)
  	  	        {
                  case DIOM_INALARM:
  	  	            cRequest_LED_RED = LED_OFF; //SetLed( LED_RED, LED_OFF );
  	  	            cRequest_LED_GREEN = LED_ON; //SetLed( LED_GREEN, LED_ON );
  	  	            pRequest_DisplayBlink = BlinkOff; //DisplayBlink(BlinkOff);
  	  	            cRequest_Buzzer = 0; //Buzzer = 0;
                    if ( PowerFail == 0 ) //Hack, do not allow AfstilLyd during power fail
                    {
                      AfstilLyd = 0;
                    }
	  	  	        break;
                  case DIOM_INTAVS:
                    TavsAlarm = 1;
	  	  	        break;
  	  	          case DIOM_IN0:
  	  	          case DIOM_OUTON:
                  case DIOM_OUTOFF:
		            //MsgData[OUT_REG]  = -1;
                    if ( ( Setup.DinToggle == TOGGLEMODE_ON ) || ( Setup.DinToggle == TOGGLEMODE_ONL ) )
                      {
                        if (!DinInvert)
                          {
                          DinInvert = 1;
                          Energy = !Energy;
                        }
                      }
                    else 
                      Energy = 0;			
  	  	          break;
  	  	          case DIOM_INLOW:
  	  	            MsgData[OUT_REG] -= Setup.Reg.DinOffset[cRegType];
  	  	            if (MsgData[OUT_REG] < 0)
  	  	                MsgData[OUT_REG] = 0;
  	  	            break;
  	  	          case DIOM_INHIGH:
  	  	            MsgData[OUT_REG] += Setup.Reg.DinOffset[cRegType];
  	  	            if (MsgData[OUT_REG] > MAX_DISPL)
  	  	                MsgData[OUT_REG] = MAX_DISPL;
  	  	            break;
  	  	          case DIOM_INSETPINP:
  	  	            MsgData[OUT_SET] = MsgData[OUT_CO2];
  	  	            SetpEqAin = 1;
  	  	            break;
  	  	          default:;
  	  	        }
  	  	    }
  	  	  else
  	  	    {	// DIN (+delay) ikke aktiv	  	  	   
  	  	      switch(Setup.DioMode)
  	  	        {
	  	  	      case DIOM_INALARM:
  	  	            cRequest_LED_RED = LED_BLINK; //SetLed( LED_RED, LED_BLINK );
  	  	            cRequest_LED_GREEN = LED_OFF; //SetLed( LED_GREEN, LED_OFF );
  	  	            pRequest_DisplayBlink = BlinkAll; //DisplayBlink(BlinkAll);
                    if (Setup.AlarmLyd && !AfstilLyd)
                        cRequest_Buzzer = BUZZER_BLINK; //Buzzer = BUZZER_BLINK;
                    else cRequest_Buzzer = 0; //Buzzer = 0;
	  	  	        break;
  	  	          case DIOM_INSETPINP:
  	  	            LoadSetpunkt();
  	  	            break;
   	  	          case DIOM_IN0:
   	  			  case DIOM_OUTON:
  	  			  case DIOM_OUTOFF:
  	  	            if ( ( Setup.DinToggle == TOGGLEMODE_OFF ) || ( Setup.DinToggle == TOGGLEMODE_OFFL ) )
   	  	                Energy = 1;
		            DinInvert = 0;
		            //LoadSetpunkt();
  	  	            break;
 	  	          default:;
  	  	        }
	  	  	}
  	  	  break;

  	  	case DIOM_INSETPINPL:
  	  	  if (DIN_DIGINP)
  	  	      InitTimer(TIMER_RAMPE, (long)Setup.DinTO * DIN_TIMERSCALE);
  	  	  if ( !Timeout(TIMER_RAMPE) )
  	  	    {
  	  	      switch(Setup.DioMode)
  	  	        {
  	  	          case DIOM_INSETPINPL:
  	  	            MsgData[OUT_SET] = MsgData[OUT_CO2];
  	  	            SetpEqAin = 1;
  	  	            break;
  	  	          default:;
  	  	        }
  	  	    }
  	  	  else
  	  	    {	// DIN (+delay) ikke aktiv	  	  	   
  	  	      switch(Setup.DioMode)
  	  	        {
  	  	          case DIOM_INSETPINPL:
  	  	            LoadSetpunkt();
  	  	            break;
  	  	          default:;
  	  	        }
	  	  	}
  	  	  break;
  	  
  	  	default:;
      } // switch (Setup.DioMode).....
        
     /* Check om alarmgrænse er overskredet:  
     -------------------------------------------------*/
     if ( ( Setup.DioMode != DIOM_INALARM ) && !Energy )
     {
  	  	if ( ( ( ( MsgData[cRegType] >= Setup.Reg.Setpunkt[cRegType] + Setup.Reg.Limit[cRegType] ) && ( Setup.DioMode != DIOM_IN0 ) && ( Setup.DioMode != DIOM_OUTON ) && ( Setup.DioMode != DIOM_OUTOFF ) ) OR	// > grænse
  	  	         ( MsgData[cRegType] <= Setup.Reg.Setpunkt[cRegType] - Setup.Reg.Limit[cRegType] ) ) &&
                   Timeout(TIMER_ONDELAY) )		// < grænse
  	  	{
  	  	  if (!AlarmDelayStartet)
  	  	  {
  	  	    InitTimer(TIMER_ALARM, (long)Setup.AlarmDelay * DIN_TIMERSCALE);
  	  	    AlarmDelayStartet = 1;
  	  	  }
  	  	  if ( Timeout(TIMER_ALARM) )
  	  	  {
  	  	    cRequest_LED_RED = LED_BLINK; //SetLed( LED_RED, LED_BLINK );
  	  	    cRequest_LED_GREEN = LED_OFF; //SetLed( LED_GREEN, LED_OFF );
  	  	    SetpEqAin = 0;
  	  	    pRequest_DisplayBlink = BlinkAll; //DisplayBlink(BlinkAll);
            if (Setup.AlarmLyd && !AfstilLyd && !TavsAlarm)
              cRequest_Buzzer = BUZZER_BLINK; //Buzzer = BUZZER_BLINK;
            else cRequest_Buzzer = 0; //Buzzer = 0;
  	  	          
  	  	    if (Setup.DioMode == DIOM_OUTON)
  	  	      DOUT_ALARM = 1;
  	  	    else if (Setup.DioMode == DIOM_OUTOFF) 
  	  	      DOUT_ALARM = 0;
  	  	    FlowAlarm = 1;
  	  	    }
  	  	  }
  	  	  else 
  	  	    {
	  	  	  if (!SetpEqAin)
	  	  	    {
  	  	          cRequest_LED_RED = LED_OFF; //SetLed( LED_RED, LED_OFF );
  	  	          cRequest_LED_GREEN = LED_ON; //SetLed( LED_GREEN, LED_ON );
  	  	        }
  	  	      pRequest_DisplayBlink = BlinkOff; //DisplayBlink(BlinkOff);
  	  	      cRequest_Buzzer = 0; //Buzzer = 0;
              if ( PowerFail == 0 ) //Hack, do not allow AfstilLyd during power fail
              {
    	  	      AfstilLyd = 0;
              }
  	  	      if (Setup.DioMode == DIOM_OUTON)
  	  	         DOUT_ALARM = 0;
  	  	      else if (Setup.DioMode == DIOM_OUTOFF)
  	  	         DOUT_ALARM = 1;
  	  	      AlarmDelayStartet = 0;
  	  	      FlowAlarm = 0;
  	  	    }
  	  	}
  	 if (SetpEqAin)
  	   {
  	     cRequest_LED_RED = LED_ON; //SetLed( LED_RED, LED_ON );
  	     cRequest_LED_GREEN = LED_OFF; //SetLed( LED_GREEN, LED_OFF );
  	   }
		
	 if (Energy)
	   {
		 if ( (Setup.DioMode == DIOM_IN0) && Timeout(TIMER_DOUTOFFDELAY) )
		     DOUT_ALARM = 0;
  	  	 if (Setup.DioMode == DIOM_OUTON)
  	  	    DOUT_ALARM = 0;
  	  	 else if (Setup.DioMode == DIOM_OUTOFF)
  	  	    DOUT_ALARM = 1;
  	  	 cRequest_LED_RED = LED_ON; //SetLed( LED_RED, LED_ON );
  	  	 cRequest_LED_GREEN = LED_OFF; //SetLed( LED_GREEN, LED_OFF );
  	  	 pRequest_DisplayBlink = BlinkOff; //DisplayBlink(BlinkOff);
  	  	 cRequest_Buzzer = 0; //Buzzer = 0;
		 LoadSetpunkt();
		 InitTimer(TIMER_ONDELAY, Setup.OnDelay * 1000);
		 InitTimer(TIMER_OFFDELAY, (long)Setup.EnergyModeDelay * OFF_DELAY_SCALE);
	   }
	  else 
	    {
		  LoadSetpunkt();
		  if (Setup.DioMode == DIOM_IN0)
		      DOUT_ALARM = 1;
		  InitTimer(TIMER_DOUTOFFDELAY, (long)Setup.DoutOffDelay * 1000);
		}
  }  
  // Setup LED, buzzer and blink
  // Powerfail overrule normal operation
    
  if ( PowerFail == 1 )
  {
    SetLed( LED_RED, LED_BLINK );
    SetLed( LED_GREEN, LED_OFF );
    DisplayBlink( BlinkAll );
    if ( Setup.AlarmLyd && !AfstilLyd )
      Buzzer = BUZZER_BLINK;
    else
      Buzzer = 0;
  }
  else
  {
    SetLed( LED_RED, cRequest_LED_RED );
    SetLed( LED_GREEN, cRequest_LED_GREEN );
    DisplayBlink( pRequest_DisplayBlink );
    Buzzer = cRequest_Buzzer;
    //AfstilLyd = cRequest_AfstilLyd;
  }
}




    
/*--------------------------------------------------------------------------------
Skriver 'Number' databytes i EEPROM - startende fra 'Adr'.
Data hentes på adr. 'str'
---------------------------------------------------------------------------------*/

void EepPutString(unsigned char *str, unsigned int Number, unsigned int Adr)
{
  unsigned int Idx;
  unsigned char LastGie;

  EEIE = 0;
  WREN = 1;
  EEPGD = 0;
  CFGS = 0;
  //LastGie = GIE;

  for (Idx = 0; Idx < Number; Idx++)
  {
    TrigWatchDog();
    //eeprom_write(Adr + Idx, *str);

    while (WR) ;
    GIE = 0;
    //EEADRH = (Adr + Idx)>>8;
    EEADR = Adr + Idx;
    EEDATA = *str;
    EECON2 = 0x55;
    EECON2 = 0xAA;
    WR = 1;

    /*#asm		// asm-code ikke ok for PIC18F65K90
      MOVLW	55h
      MOVWF	_EECON2
      MOVLW	0AAh
      MOVWF	_EECON2
      BSF		_EECON1, 1
    #endasm
    */
    //GIE = LastGie;
    GIE = 1;

    str++;
  }
  WREN = 0;
}



/*-------------------------------------------------------
Skriver setupdata til EEPROM.
Data hentes i 'Setup'.
--------------------------------------------------------*/
#define EEPDATA_ADR	0x00
signed char *Ptr;

void WriteSetup(void)
{

  if( ((i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D)) || (i8SelectDevice == SW_SN947_E) )
  {
    unsigned char LastGie;
    unsigned char Idx;

    DisplayText( BusyText, 0 );
    Setup.Signature = EEP_SIGNATURE;
    Ptr = (signed char *)&Setup;
    EEIE = 0;
    EEPGD = 0;
    WREN = 1;
    CFGS = 0;
    LastGie = GIE;
    
    for (Idx = 0; Idx < (char)sizeof Setup; Idx++)
    {
      TrigWatchDog();
      while (WR != 0)
          continue;
      GIE = 0;
      EEADR = EEPDATA_ADR + Idx;
      EEDATA = *Ptr;
      EECON2 = 0x55;
      EECON2 = 0xAA;
      WR = 1;
      /*
      #asm
        MOVLW	55h
        MOVWF	_EECON2
        MOVLW	0AAh
        MOVWF	_EECON2
        BSF		_EECON1, 1
      #endasm
      */
      GIE = LastGie;
      Ptr++;
    }
    WREN = 0;
    if(i8SelectDevice == SW_SN947_E)
    {
      NySetup = 1;
    }
  }
  else
  {
    EepPutString((unsigned char *)&Setup, (unsigned int)sizeof Setup, EEPDATA_ADR);
    //EepPutString((unsigned char *)&System, (unsigned int)sizeof System, EEP_START+sizeof(Setup));
  }
}
/*
void xxWriteSetup(void)
{
  unsigned int Idx;

  Setup.Signature = EEP_SIGNATURE;
  Ptr = (signed char *)&Setup;

  for (Idx = 0; Idx < (char)sizeof Setup; Idx++)
  {
    TrigWatchDog();
    eeprom_write(EEPDATA_ADR + Idx, *Ptr);
    Ptr++;
  }
}
*/

/*
void xWriteSetup(void)
{
  unsigned char LastGie;
  unsigned char Idx;

  DisplayText( BusyText, 0 );
  Setup.Signature = EEP_SIGNATURE;
  Ptr = (signed char *)&Setup;
  EEIE = 0;
  EEPGD = 0;
  WREN = 1;
  CFGS = 0;
  LastGie = GIE;
  
  for (Idx = 0; Idx < (char)sizeof Setup; Idx++)
  {
    TrigWatchDog();
    while (WR != 0)
        continue;
    GIE = 0;
    EEADR = EEPDATA_ADR + Idx;
    EEDATA = *Ptr;
    EECON2 = 0x55;
    EECON2 = 0xAA;
    WR = 1;
    
    //#asm
    //  MOVLW	55h
    //  MOVWF	_EECON2
    //  MOVLW	0AAh
    //  MOVWF	_EECON2
    //  BSF		_EECON1, 1
    //#endasm
    
    GIE = LastGie;
    Ptr++;
  }
  WREN = 0;
  NySetup = 1;
}
*/

/*---------------------------------------------------
Læser data i PIC16F876's interne EEPROM.
Antal bytes i EEPROM: 256.
----------------------------------------------------*/
void EepRd (unsigned char *DataAddr, unsigned char EepAddr,	unsigned char AntalBytes)
{
  if( ((i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D)) || (i8SelectDevice == SW_SN947_E) )
  {
    char ByteCount;
    unsigned char LastGie;

    /* læs databytes :
    ----------------------------------*/
    LastGie = GIE;
    GIE = 0;
    for (ByteCount = 0; ByteCount < AntalBytes; ByteCount++)
    {
      EEADR = EepAddr+ByteCount;
      EEPGD = 0;
      CFGS = 0;
      RD = 1;		
      RD = 1;		
      *DataAddr = EEDATA;
      DataAddr++;
    }
    GIE = LastGie;
  }
  else
  {
    unsigned int ByteCount;
    unsigned char LastGie;
    //LastGie = GIE;
    /* læs databytes :
    ----------------------------------*/
    EEIE = 0;
    //LastGie = GIE;
    GIE = 0;
    for (ByteCount = 0; ByteCount < AntalBytes; ByteCount++)
    {
      TrigWatchDog();
      //*DataAddr = eeprom_read((unsigned int)(EepAddr+ByteCount));

      //EEADRH = (EepAddr+ByteCount)>>8;
      EEADR = EepAddr+ByteCount;
      EEPGD = 0;
      CFGS = 0;
      RD = 1;
      *DataAddr = EEDATA;		// delay
      *DataAddr = EEDATA;

      DataAddr++;
    }
    GIE = 1;    
  }
}

/*
void xxEepRd (unsigned char *DataAddr, unsigned char EepAddr,	unsigned char AntalBytes)
{
	unsigned int ByteCount;

	// læs databytes :
	
	for (ByteCount = 0; ByteCount < AntalBytes; ByteCount++)
  {
		*DataAddr = eeprom_read(EepAddr+ByteCount);
		DataAddr++;
  }
}
*/

/*
void xEepRd (unsigned char *DataAddr, unsigned char EepAddr, unsigned char AntalBytes)
{
	char ByteCount;
 	unsigned char LastGie;

	// læs databytes :
	----------------------------------
  LastGie = GIE;
  GIE = 0;

	for (ByteCount = 0; ByteCount < AntalBytes; ByteCount++)
  {
		EEADR = EepAddr+ByteCount;
		EEPGD = 0;
		CFGS = 0;
		RD = 1;		
		RD = 1;		
		*DataAddr = EEDATA;
		DataAddr++;
  }
  GIE = LastGie;
}
*/

/*-------------------------------------------------------
Henter setupdata i EEPROM.
Data leveres i 'Setup'.
Hvis signaturdel af data ikke er ok, returneres FALSE -
ellers returneres TRUE.
--------------------------------------------------------*/
char ReadSetup(void)
{
  InitTimer(TIMER_UTIL, 500);

  while (!Timeout(TIMER_UTIL))
  {
      TrigWatchDog();
  }

    if((DIN_KEY_UP == 0) && (DIN_KEY_DN == 0))
    {		// default setup for 
        if ( ( i8SelectDevice == SW_SN947_D ) || ( i8SelectDevice == SW_SN947_T ) )
        {
            Setup.Rs485Adr = 80; // Default for digital trykvisning
        }
        WriteSetup();
    }
    else 
    {
      EepRd((unsigned char *)&Setup,EEPDATA_ADR, sizeof Setup);
    }
  
  if (Setup.Signature == EEP_SIGNATURE)
  {
    return TRUE;
  }
  else 
  {
    return FALSE;
  }
}



/*--------------------------------------------------------------------
 * Læs moduletype fra EEPROM
 * Hvis typen eller signaturen er invalid, gemmes og returneres type 0
 * Typen ligger efter setup data
 * ----------------------------------------------------------------------*/

char getModuleType( void )
{
  char cReturnValue;
  
  EepRd((unsigned char *)&sModuleType, (unsigned int)sizeof Setup, sizeof sModuleType);
  
  if ( ( sModuleType.ModuleType < MAX_MODULETYPE ) && ( sModuleType.Signature == EEP_SIGNATURE ) )
  {
    cReturnValue = sModuleType.ModuleType;
  }
  else
  {
    // Setup default and save to EEPROM
    sModuleType.ModuleType = SW_SN947_E;
    sModuleType.Signature = EEP_SIGNATURE;
    EepPutString((unsigned char *)&sModuleType, (unsigned int)sizeof sModuleType, (unsigned int)sizeof Setup );
    cReturnValue = sModuleType.ModuleType;
  }
  
  return cReturnValue;
}


/*--------------------------------------------------------------------
Beregning af parametre for regulator.
Hvis begge analoge udgange er regulatorudgange, anvendes min. og max.
værdierne fra Aout 0 (-> fælles for begge udgange).
Parametrene beregnes selv om ingen af udgangene er regulatorudgange.
Setpunkt begrænses til regulatorens temp.-arbejdsområde.
----------------------------------------------------------------------*/
void GetRegParametre(void)
{
  AoutSUType *RegCh;
  char cRegType;

  if (Setup.AoutSU0.Mode == OUT_REG)
  {
      RegCh = &Setup.AoutSU0;
  }
  else 
  {
    RegCh = &Setup.AoutSU1;
  }
  
  cRegType = GetRegType();

  RegOutMin = (*RegCh).Min[cRegType];
  RegOutMax = (*RegCh).Max[cRegType];

  if (MsgData[OUT_SET] < RegOutMin)
  {
      MsgData[OUT_SET] = RegOutMin;
  }
  if (MsgData[OUT_SET] > RegOutMax)
  {
      MsgData[OUT_SET] = RegOutMax;
  }

  RegOutMidt = RegOutMin + ((RegOutMax - RegOutMin) / 2);
  RegGainL = (float)(RegOutMidt - RegOutMin) / (MsgData[OUT_SET] - RegOutMin);
  RegGainH = (float)(RegOutMax - RegOutMidt) / (RegOutMax - MsgData[OUT_SET]);

}
    
/* TODO missing -----------------------------------------------------xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
Skalering af analoge indgangssignaler
NB! Der er kun 1 analog indgang.
-------------------------------------------------------*/


/*------------------------------------------------------
Beregning af regulatoroutput.
-------------------------------------------------------*/
int GetRegOutput(int Input)
{
  int Output;

  if (Input >= MsgData[OUT_SET])
  {
    Output = (int)( (Input - MsgData[OUT_SET]) * RegGainH );
    Output += RegOutMidt;
  }
  else
  {
    Output = (int)( (Input - RegOutMin) * RegGainL );
    Output += RegOutMin;
  }
  return Output;
}

/*-----------------------------------------------------
Reguleringsfunktion:
Displayenheder skaleres om til DA count (0..1023).
------------------------------------------------------*/
void Regulator( void )
{
  switch (Setup.Reg.Mode)
  {
    case REGM_OFF:
      MsgData[OUT_REG] = 0;
    break;

    case REGM_CO2:
      MsgData[OUT_REG] = GetRegOutput(MsgData[OUT_CO2]);
    break;

    case REGM_CO2TEMP:
      MsgData[OUT_REG] = GetRegOutput(MsgData[OUT_CO2]);
    break;

    case REGM_TEMP:
      MsgData[OUT_REG] = GetRegOutput(MsgData[OUT_TEMP]);
    break;

    case REGM_TEMPCO2:
      MsgData[OUT_REG] = GetRegOutput(MsgData[OUT_TEMP]);
    break;

    default: ;
  }
}

/*-------------------------------------------
Init setupdata:
--------------------------------------------*/
char InitSetup( void )
{
  char cRegType;

  if (Setup.DioMode <= DIOM_INP)
  {
    DOUT_ALARM = 0;		/* input modes - frigiv digital input */
  }

  cRegType = GetAoType(0);
  Aout0Gain = (float)(Setup.AoutSU0.MaxOut - Setup.AoutSU0.MinOut) / (Setup.AoutSU0.Max[cRegType] - Setup.AoutSU0.Min[cRegType]);
  cRegType = GetAoType(1);
  Aout1Gain = (float)(Setup.AoutSU1.MaxOut - Setup.AoutSU1.MinOut) / (Setup.AoutSU1.Max[cRegType] - Setup.AoutSU1.Min[cRegType]);

  RelHyst = (int)( (REL_HYST * (long)Setup.Reg.Limit[cRegType]) / 100 );

  UdregnCo2Gain();

  LoadSetpunkt();
  GetRegParametre();
  InitTimer(TIMER_DISPLAY, DISPLAY_TIMEOUT);
  SetLedLight();

  if( ((i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D)) || (i8SelectDevice == SW_SN952))
  {
    AvgNbr[0] = Setup.AvgNbr;
    AvgNbr[1] = Setup.AvgNbr;
    AvgNbr[2] = Setup.AvgNbr;
    
// DT_JUST    if(i8SelectDevice == SW_SN952)
    {
      InitAinMCP();	// anvender Setup.ADgain  
    }
  }
        
  return TRUE;
}








/*-----------------------------------------------------
Skalering af analoge indgangssignaler
NB! Der er kun 1 analog indgang.
-------------------------------------------------------*/
#define CO2_RES		1			/* tryk opløsning */
#define TEMP_RES	1			/* temp. opløsning */

void ScaleAin(void)
{
  int Pres;
  int Flow;

  if(i8SelectDevice != SW_SN947_D)
  {
    Pres = GetCo2();
  
    Flow = Pres;

    Pres -= Setup.CO2SU.MinInput;
    Pres = (int)((Pres * Co2LinGain) + 0.5);	/* sensorsignal 0..1000 cnt. */  	      	  
    Pres /= CO2_RES;
    Pres *= CO2_RES;					/* afrunding til ønsket opløsning: 1 ppm */
    Pres = Avg( Pres, AVG_CO2, CO2_RES, 1);  	    
    Pres += Setup.CO2SU.MinDisplay[AOSU_CO2];
    Pres /= CO2_RES;
    Pres *= CO2_RES;					/* afrunding til ønsket opløsning: 1 ppm */

    if( i8SelectDevice == SW_SN947_T  )
    {
      if (Pres >= 0)
        {	// positivt tryk
          if (Pres <= Setup.Reg.SecWindow[AOSU_CO2])
              Pres = 0;
        }  
      else 
        {	// negativt tryk
          if (Pres >= -Setup.Reg.SecWindow[AOSU_CO2])
              Pres = 0;
        }   
    }
    else
    {
      if (Pres <= Setup.Reg.SecWindow[AOSU_CO2])
        Pres = 0;
    }



    Flow -= Setup.CO2SU.MinInput;
    Flow = (int)((Flow * Co2LinGain) + 0.5);	/* sensorsignal 0..1000 cnt. */  	      	  
    //Flow /= TEMP_RES;
    //Flow *= TEMP_RES;					/* afrunding til ønsket opløsning: 1  */
    Flow = Avg( Flow, AVG_TEMP, TEMP_RES, 1);  	    
    Flow += Setup.CO2SU.MinDisplay[AOSU_TEMP];
    //Flow /= TEMP_RES;
    //Flow *= TEMP_RES;					/* afrunding til ønsket opløsning: 1  */

    if( i8SelectDevice == SW_SN947_T)
    {
      if (Flow >= 0)
      {
        if (Flow <= Setup.Reg.SecWindow[AOSU_TEMP])
          Flow = 0;
      }  
      else 
      {
        if (Flow >= -Setup.Reg.SecWindow[AOSU_TEMP])
          Flow = 0;
      }
    }
    else
    {
      if (Flow <= Setup.Reg.SecWindow[AOSU_TEMP])
        Flow = 0;
    }
  }
  else
  {
    Pres = SlaveData.Data / 10; // Change unit 1/1000 send from Sumboks to 1/100 used in this software
    Flow = Pres;
  }
  
  MsgData[OUT_CO2] = Pres;
  MsgData[OUT_TEMP] = Flow;
}


/*-------------------------------------------------------------
Dekodning og eksekvering af setupfunktioner.
--------------------------------------------------------------*/
void SetupFunc( char FuncCode)
{
  char cRegType;
  int CalibCode;
  float Cor;
  int Idx;

	InitTimer(TIMER_SETUP, SETUP_TIMEOUT);  
 	SetLed( LED_GREEN, LED_BLINK );
 	DisplayBlink(BlinkOff);
  
  if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    DisplayText( SetupFuncText_SN947T+FuncCode, TEXT_TIME );
  else if( i8SelectDevice == SW_SN947_E )
    DisplayText( SetupFuncText_SN947E+FuncCode, TEXT_TIME );
  else if( i8SelectDevice == SW_SN952 )
    DisplayText( SetupFuncText_SN952+FuncCode, TEXT_TIME ); 
  
  
	
  cRegType = GetRegType();
  MaxRepeatDelay = REPEAT_DELAY_KORT;
	
 	switch(FuncCode)
  {
  	case 0:
      if( i8SelectDevice == SW_SN947_E )
      {
        Indtast( &Setup.Reg.Setpunkt[cRegType], MsgDataDp[OUT_SET], RegOutMin, RegOutMax, 0 );
      }
      else
      {
        Indtast( &Setup.Reg.Setpunkt[cRegType], MsgDataDp[OUT_SET], MIN_DISPL, MAX_DISPL, 0 );
      }
 	  break;
  	case 1:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        JusterAout(&Setup.AoutSU0.MinOut, 0);
      else if( i8SelectDevice == SW_SN952 )
        Indtast( &Setup.CO2SU.MinInputKorr, 0, MIN_DISPL, MAX_DISPL, 0);
	  break;
  	case 2:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        JusterAout(&Setup.AoutSU0.MaxOut, 0);
      else if( i8SelectDevice == SW_SN952 )
        Indtast( &Setup.CO2SU.MaxInputKorr, 1, 1, 1000, 0);
		break;
  	case 3:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        JusterAout(&Setup.AoutSU1.MinOut, 1);
      else if( i8SelectDevice == SW_SN947_E )
        TekstValg(&Setup.DinToggle, OnOffModeText, MAX_ONOFFMODE-1);
      else if( i8SelectDevice == SW_SN952 )
        TekstValg(&Setup.DinToggle, ToggleModeText, MAX_TOGGLEMODE-1);
 	  break;
  	case 4:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        JusterAout(&Setup.AoutSU1.MaxOut, 1);
      else 
        TekstValg(&Setup.ShadowMode, OnOffModeText, MAX_ONOFFMODE-1);
 	  break;
  	case 5:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Indtast( &Setup.Reg.DinOffset[cRegType], RegTypeDp[cRegType], MIN_DISPL, MAX_DISPL,0);
      else
        TekstValg(&Setup.EnEnergyMode, EnEnergiModeText, MAX_ENENERGIMODE-1);
  	break;
  	case 6:
      if( i8SelectDevice == SW_SN947_E )
        Indtast( &Setup.EnergyModeDelay, 0, 0, 100, 1);
      else if( i8SelectDevice == SW_SN952 )
      {
        Indtast( &Setup.EnergyModeDelay, 0, 0, 100, 1);
        if (Setup.EnergyModeDelay == 0)
          InitTimer(TIMER_OFFDELAY, 0);
      }
  	break;
    case 7:
      Indtast( &Setup.PirDelay, 0, 0, 150, 1);
    break;
    case 8:
      TekstValg(&Setup.Amode, AlarmModeText, MAX_AMODE-1);
    break;
  	case 10:
  	  TekstValg(&Setup.AoutSU0.Mode, AoutModeText, MAX_AOUTSEL-1);
    break;
   	case 11:
      Indtast( &Setup.AoutSU0.Min[GetAoType(0)], RegTypeDp[GetAoType(0)], MIN_DISPL, MAX_DISPL,0);
      break;
   	case 12:
      Indtast( &Setup.AoutSU0.Max[GetAoType(0)], RegTypeDp[GetAoType(0)], MIN_DISPL, MAX_DISPL,0);
      break;
   	case 13:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        TekstValg(&Setup.Unit, UnitText_SN947T, MAX_PREFIX_SN947T-1);
      else if( i8SelectDevice == SW_SN952 )
        TekstValg(&Setup.Unit, UnitText_SN952, MAX_PREFIX_SN952-1);
    break;
    case 15:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        TekstValg(&Setup.AoutSU1.Mode, AoutModeText, MAX_AOUTSEL-1);
      else if (i8SelectDevice == SW_SN952)
        JusterAout(&Setup.AoutSU0.MinOut, 0);
      break;
    case 16:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Indtast( &Setup.AoutSU1.Min[GetAoType(1)], RegTypeDp[GetAoType(1)], MIN_DISPL, MAX_DISPL,0);
      else if (i8SelectDevice == SW_SN952)
        JusterAout(&Setup.AoutSU0.MaxOut, 0);
      break;
    case 17:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Indtast( &Setup.AoutSU1.Max[GetAoType(1)], RegTypeDp[GetAoType(1)], MIN_DISPL, MAX_DISPL,0);
      else
        Indtast( &Setup.OnDelay, 0, 1, MAX_DISPL-1, 0);
 	  break;
  	case 18:
      if( i8SelectDevice == SW_SN947_E )
      {
        CalibCode = Setup.PressMode;
        Indtast( &CalibCode, 0, PRESSMODE_OFF, PRESSMODE_HIGHALARM, 0);
        Setup.PressMode = CalibCode;
      }
      else if( i8SelectDevice == SW_SN952 )
        TekstValg(&Setup.PressMode, InputModeText, MAX_INPUTMODE-1);
 	  break;
  	case 19:
	    Indtast( &Setup.PowerFailLimit, 0, 0, 1023, 0);
 	  break;
  	case 20:
  	  TekstValg(&Setup.Dspl.Mode, DsplModeText, MAX_DM-1);
      switch (Setup.Dspl.Mode)
      {
        case DM_CO2ON:
        case DM_CO2OFF:
          Setup.Dspl.Select = OUT_CO2;
        break;
        case DM_TEMPON:
        case DM_TEMPOFF:
          Setup.Dspl.Select = OUT_TEMP;
        break;
        default:;
      }
  	break;
  	case 21:
      TekstValg(&Setup.Reg.Mode, RegModeText, MAX_REGMODE-1);
		  if (Setup.Reg.Mode == REGM_CO2)
		  {
		    Setup.Dspl.Mode = DM_CO2ON;
        Setup.Dspl.Select = OUT_CO2;
        /*Setup.AoutSU0.Mode = OUT_CO2;*/
      }
		  if (Setup.Reg.Mode == REGM_TEMP)
		  {
		    Setup.Dspl.Mode = DM_TEMPON;
        Setup.Dspl.Select = OUT_TEMP;
        /*Setup.AoutSU0.Mode = OUT_TEMP;*/
      }
  	break;
  	case 22:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) || i8SelectDevice == SW_SN952)
		    TekstValg(&Setup.DioMode, DioModeText, MAX_DIOMODE-1);
      else
        TekstValg(&Setup.DioMode, DioModeText_SN947E, MAX_DIOMODE_SN947E-1);
      
  	break;
  	case 23:
      if( ( i8SelectDevice == SW_SN952 ) && ( ( Setup.DioMode == DIOM_INLOW ) OR ( Setup.DioMode == DIOM_INHIGH ) ) )
      {
        Indtast( &Setup.Reg.DinOffset[cRegType], RegTypeDp[cRegType], 0, MAX_DISPL, 0);
      }
      else
      {
        Indtast( &Setup.Reg.Limit[cRegType], RegTypeDp[cRegType], 0, MAX_DISPL, 0);
      }
		break;
  	case 24:
      Indtast( &Setup.Reg.SecWindow[cRegType], RegTypeDp[cRegType], 0, MAX_DISPL-1, 0);
    break;
  	case 25:
      Indtast( &Setup.Rs485Adr, 0, MIN_RSADR, MAX_RSADR, 0);
  	break;
  	case 26:
      LeadingZeroBlank = 0;
    	do
	  	{  
	      TrigWatchDog();
  	    DataValg( &Setup.Dspl.LedLight, 0, MIN_LIGHT, MAX_LIGHT, 1);
  	    SetLedLight();
	    } while ( !Timeout(TIMER_SETUP) );  	
	    LeadingZeroBlank = 1;
  	break;
  	case 27:
      Indtast( &Setup.DinTO, 0, 1, MAX_DISPL-1, 0);
  	break;
  	case 28:
      Indtast( &Setup.AlarmDelay, 0, 1, MAX_DISPL-1, 0);
  	break;
  	case 29:
      if( (i8SelectDevice == SW_SN947_E) || (i8SelectDevice == SW_SN952) )
        Indtast( &Setup.DoutOffDelay, 0, 1, MAX_DISPL-1, 0);
  	break;

    // Kræver pin code
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 40:
      AfstilDir = 1;
      DisplayText( CalibCodeText, TEXT_TIME );
		  CalibCode = 0;
      
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Indtast( &CalibCode, 0, 0, MAX_DISPL,0);
      else
        Indtast( &CalibCode, 0, 0, MAX_DISPL, 1);
		        
      InitTimer(TIMER_SETUP, SETUP_TIMEOUT);
		  if (CalibCode == CALIB_CODE)
		  {
			  switch(FuncCode)
				{					
		  	  case 30:	// registerer min CO2
		  
            if( i8SelectDevice == SW_SN952 )
              InitAvg ( GetAinMCP(), AVG_CO2 );
            else
              InitAvg ( GetAin(AIN_PRES), AVG_CO2 );
            
       	  	for (Idx = 0; Idx < 200; Idx++)
		  	    {
       	  	  TrigWatchDog();
              if( i8SelectDevice == SW_SN952 )
              {
                if (ADmcpOk()) 
                  Setup.CO2SU.MinInput = Avg( GetAinMCP(), AVG_CO2, 1, 0);
              }
              else
                Setup.CO2SU.MinInput = Avg( GetAin(AIN_PRES), AVG_CO2, 1, 0);
		  	  	}
  	  	  break;
  	  		case 31:	// registerer max CO2
            if( i8SelectDevice == SW_SN952 )
              InitAvg ( GetAinMCP(), AVG_CO2 );
            else
              InitAvg ( GetAin(AIN_PRES), AVG_CO2 );
			  		for (Idx = 0; Idx < 200; Idx++)
			  	  {
				   	  TrigWatchDog();
              if( i8SelectDevice == SW_SN952 )
              {
				   	    if (ADmcpOk())
                  Setup.CO2SU.MaxInput = Avg( GetAinMCP(), AVG_CO2, 1, 0);
              }
              else
                Setup.CO2SU.MaxInput = Avg( GetAin(AIN_PRES), AVG_CO2, 1, 0);
				   	}
  	  	  break;
  	  		case 32:
            if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
              Indtast( &Setup.CO2SU.MinDisplay[cRegType], 0, MIN_DISPL, MAX_DISPL, 0);
            else if( i8SelectDevice == SW_SN947_E )
              Indtast( &Setup.CO2SU.MinDisplay[cRegType], 0, 0, MAX_DISPL, 0);
            else if( i8SelectDevice == SW_SN952 )            
              Indtast( &Setup.CO2SU.MinDisplay[cRegType], 0, MIN_DISPL, MAX_DISPL, 0);
  	  	  break;
  	  		case 33:
            if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
              Indtast( &Setup.CO2SU.MaxDisplay[cRegType], 0, MIN_DISPL, MAX_DISPL, 0);
            else if( i8SelectDevice == SW_SN947_E )
              Indtast( &Setup.CO2SU.MaxDisplay[cRegType], 0, 0, MAX_DISPL, 0);
            else if( i8SelectDevice == SW_SN952 )
              Indtast( &Setup.CO2SU.MaxDisplay[cRegType], 0, MIN_DISPL, MAX_DISPL, 0);
  	  	  break;
  	  		case 34:
            if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
              Indtast( &Setup.AvgNbr, 0, 1, 500, 0);
            else if( i8SelectDevice == SW_SN947_E )
            {
              Indtast( &Setup.TempSU.Ref, 1, 0, MAX_DISPL, 0);
              Setup.TempSU.Offset += Setup.TempSU.Ref - GetRoomTemp();
            }
            else if( i8SelectDevice == SW_SN952 )            
    	  		  Indtast( &Setup.AvgNbr, 0, 1, 500, 0);
  	  		break;
				  case 35:
				    CalibCode = 100;	/* kalib. faktor 1,00 */
            if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
              Indtast( &CalibCode, 2, 0, MAX_DISPL, 0);
            else
				      Indtast( &CalibCode, 2, 0, MAX_DISPL, 0);
            
				    Cor = (float)CalibCode / CO2COR_SCALE;
				    Setup.CO2SU.MaxInput = (int)(Setup.CO2SU.MaxInput / Cor);
				  break;

	  		  case 36:  // A/D gain gainindstilling
            if( i8SelectDevice == SW_SN952 )
              TekstValg(&Setup.ADgain, ADgainText, MAX_ADGAIN-1);
		  		break;
  			  case 37:
 	  		    TekstValg(&Setup.AccessLevel, AccessLevelText, MAX_ACCESSLEVEL-1);
  	  			break;
              case 40:
                TekstValg( &sModuleType.ModuleType, ModuleTypeText, MAX_MODULETYPE-1 );
                if ( sModuleType.ModuleType != i8SelectDevice )
                {
                  EepPutString((unsigned char *)&sModuleType, (unsigned int)sizeof sModuleType, (unsigned int)sizeof Setup );
                  RESET();
                }
                break;
              default:;
            }		
	    }
  	  break;
  	  	  
  	  case 39:
        CalibCode = SW_VER;
        Indtast( &CalibCode, 2, 0, MAX_DISPL, 0);
        break;
		  
  	  	default:;
  	}
    MaxRepeatDelay = REPEAT_DELAY_LANG;
    SetLed( LED_GREEN, LED_OFF );
    SetLed( LED_RED, LED_OFF );
            
    /* Udregn div. gain m.v. og skriv data til EEPROM:
    -------------------------------------------------------------------*/			
  InitSetup();	  		
	WriteSetup();
 
  InitTimer(TIMER_UTIL, 500);
	
  while (!Timeout(TIMER_UTIL))
    TrigWatchDog();      	  

}

// TODO   xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx missing code xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx



/*-------------------------------------------
Init. af div. I/O:
--------------------------------------------*/
void InitIO()
{    						
  STATUS = 0x00;

  /* OSC:
  ----------------------------------------------------*/
  OSCTUNE = 0x00;     // centerfrekvens
  OSCCON = 0x52;      // 4 MHz, intern osc.
  BAUDCON = 0x00;

  TRISA = 0x22;		
  PORTA = 0x22; 			/* buzzer OFF og DOUT OFF */

  TRISB = 0x00;
  //PORTB = 0xff;		
  LATB = 0xFF;

  //TRISC = 0xc0;     // uden RS485 driver mont.
  //PORTC = 0xff;		

  TRISC = 0xB0;       // med RS485 driver mont.
  PORTC = 0x4f;		

  //ADCON0  = 0x01;     /* ADC on */ // DT-JUST
  //ADCON1  = 0x07;
  //ANSELA = 0x03;    /* RA0 og 1: analog, resten digital input buffer enablet */
  ANSELA = 0x00;      /* digital input buffer enablet */
  //ANSELB = 0x00;      /* digital input buffer enablet */
  ANSELC = 0x20;      /* digital input buffer enablet, RC5 = ain */

  TXSTA = 0x04;       /* UART: High speed, async. mode, Tx disable */
  RCSTA = 0x90;       /* UART: ser. port enable, cont. rec. enable */

  T0CON = 0x08; 
  TMR0H = T0_CNT_H;
  TMR0L = T0_CNT_L;
  TMR0ON = 0;         /* Stop timer 0 */
  
  T1CON = 0x00;       /* Timer 1 config.: int. clock, 1:1 prescale, stoppet */
  TMR1H = T1_CNT_H;
  TMR1L = T1_CNT_L;
  TMR1ON = 1;         /* start timer 1 */

  TrigWatchDog();  
  PSA = 1;            /* prescaler anvendes ikke */
  RBPU  = 1;//0;          /* port B pull-up enable */

  TMR0IE = 0;         /* Disable timer 0 interrupt  */
  TMR2IE = 0;         /* Disable timer 2 interrupt  */
  TMR1IE = 1;         /* Enable timer 1 interrupt  */

  GIE = 1;            /* Enable global interrupt. (incl. perif. int.)  */
  PEIE = 1;
}

void Displayupdate( void )
{
    if ( PowerFail )
    {
        DisplayText( PowerFailText, 0 );
    }
    // Skriver DOOR kun hvis SN947 er valgt Analog og Digital
    else if( (DoorIndication == 0xF0) && (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )// hvis door skal være individuelt så skal sumboks kode ændres 
    {
        DisplayText( doorText, 0);
    }
    else
    {
        LoadDisplay();
    }
}

/*========================================================
Hovedfunktion:
========================================================*/
void main()
  {
    int FuncCode = 0;
    char Kode = 0;
    char InitKode = 0;
    char SetupFunktion = 0;
    char FoersteAfstil = 1;
    char PcInEnergyMode = 0;
    char PcEnergyModeDetected = 0;
	
    SlaveData.Data = 10;

    i8SelectDevice = getModuleType();
  
    MainInitDefineValues();//AK
    InitIO();
        
    FindDACAddr();
    /*========================================================
     SN947 Trykvisning
    ========================================================*/
    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    {
        Setup = Setup_D_SN947_D;
        if(i8SelectDevice == SW_SN947_T)
        Setup = Setup_D_SN947_T;
     
        if (ReadSetup())
          {	// EEPROM-data er ok. 
            SetLed( LED_GREEN, LED_ON );
            InitTimer(TIMER_UTIL, 1000);
            while (!Timeout(TIMER_UTIL))
                TrigWatchDog();
          }
        SetLed( LED_GREEN, LED_OFF );        
        SetLed( LED_RED, LED_OFF );        
        Key = KeyActive(SETUP_TIMEOUT); 
        InitSetup();
        PcStartRx();
        MaxRepeatDelay = REPEAT_DELAY_LANG;
        
        // Set pin for analog 0-10V input
        SW_AMODE = 1;

        while (1)
          {
            TrigWatchDog(); 
            Overload = 0;
            //TavsAlarm = 0;

            if (GetAin(AIN_VDD) < (Setup.PowerFailLimit * 35) )
                PowerFail = 1;
            else PowerFail = 0;
            
            ScaleAin();  
            Regulator();
            MsgDataDp[OUT_TEMP] = 1;	/* dp for temp. bliver overskrevet et sted !! */
            CheckDIO();

            //LoadDisplay();
            Displayupdate();
            
            LoadAout();
 
            // included as in future data is received over communication, action taken when 947_D was implemented
            if (PcOnline())
            {
                if ( PcDataOk() )
                {
                    PcDataDecode();
                }
            }
            /* Håndtering af kodeindtastning:
            ----------------------------------------------*/
            if (Timeout(TIMER_TASTKODE) && InitKode)
              {
                switch (InitKode)
                  {
                    case 1:
                        switch (Kode)
                          {
                            case KODE1:
                            case KODE2:
                            case KODE3:
                            case KODE4:
                            case KODE5:
                                SetupFunktion = Kode;
                                Kode = 0;
                                InitKode = 2;
                                InitTimer(TIMER_TASTKODE, TASTKODE_TID);
                                break;
                            default: InitKode = 0;
                          }
                        break;
                    case 2:
                        if (Kode == 0)
                          {
                            if (SetupFunktion == KODE1)  
                              {
                                SetLed( LED_RED, LED_ON );
                                SetLed( LED_GREEN, LED_ON );
                                DisplayText( SetupText+4, TEXT_TIME );
                                DisplayBlink(BlinkAll);
                                MaxRepeatDelay = REPEAT_DELAY_KORT;
                                Indtast( &FuncCode, 0, MIN_SETUPFUNC, MAX_SETUPFUNC,0);
                                SetupFunc(FuncCode);
                              }
                            else if (SetupFunktion == KODE2)
                                SetupFunc(0);					// alarmsetpunkt  (7)
                            else if (SetupFunktion == KODE3)
                                SetupFunc(23);					// alarmgrænse  (9)
                            else if (SetupFunktion == KODE4)
                                SetupFunc(2);					// lysniveau  (11)
                            else if (SetupFunktion == KODE5)
                                SetupFunc(26);					// max Aout  (13)
                          }
                        InitKode = 0;
                        break;
                    default: InitKode = 0;
                  }
              }


            Key = KeyActive(SETUP_TIMEOUT); 
            if (Key /*AND !DisplayOff*/)
              {			
                SetLed( LED_RED, LED_ON );
                Overload = 0;
                DisplayOff = 0;

                switch (Key)
                  {
                    case KEY_AFSTIL: 		// Afstil lyd
                      AfstilLyd = 1;
                      if (InitKode == 0)
                        {
                          InitKode = 1;
                          InitTimer(TIMER_TASTKODE, TASTKODE_TID);
                          Kode = 0;
                        }
                      Kode++;
                      break; 
                    case KEY_AFSTIL_CNT:	// Permanent ind/udkobling af lyd	
                       if (FoersteAfstil)
                         {
                           FoersteAfstil = 0;
                           if ( Setup.AlarmLyd )
                               Setup.AlarmLyd = 0;
                           else Setup.AlarmLyd = 1;
                           if (Setup.AlarmLyd)
                               AfstilLyd = 0;
                            WriteSetup();
                          }
                      break;
                    case KEY_UP: 		// setupkode
                      SetLed( LED_RED, LED_ON );
                      SetLed( LED_GREEN, LED_ON );
                      DisplayText( SetupText+4, TEXT_TIME );
                      DisplayBlink(BlinkAll);
                      MaxRepeatDelay = REPEAT_DELAY_KORT;
                      Indtast( &FuncCode, 0, MIN_SETUPFUNC, MAX_SETUPFUNC, 0);
                      SetupFunc(FuncCode);

                      break; 

                    default: ;
                  }		    
              }	// if (Key.....        
            else FoersteAfstil = 1;

          }	// while (1.....            
    }
    
    /*========================================================
     SN947 EnergiPanel
    ========================================================*/
	else if( i8SelectDevice == SW_SN947_E )
    {
        Setup = Setup_D_SN947_E;
        if (ReadSetup())
          {	// EEPROM-data er ok. 
            SetLed( LED_GREEN, LED_ON );
            InitTimer(TIMER_UTIL, 1000);
            while (!Timeout(TIMER_UTIL))
                TrigWatchDog();
          }
        SetLed( LED_GREEN, LED_OFF );        
        SetLed( LED_RED, LED_OFF );        
        Key = KeyActive(SETUP_TIMEOUT); 
        InitSetup();
        PcStartRx();
        MaxRepeatDelay = REPEAT_DELAY_LANG;
        InitTimer(TIMER_ONDELAY, Setup.OnDelay * 1000);
        InitTimer(TIMER_OFFDELAY, (long)Setup.EnergyModeDelay * OFF_DELAY_SCALE);


        //Test:
        //-------------------------------------------*/
        SetLed( LED_GREEN, LED_ON );
        SetLed( LED_RED, LED_ON );
        Buzzer = BUZZER_ON;
        InitTimer(TIMER_UTIL, 300);
        while (!Timeout(TIMER_UTIL))
            TrigWatchDog();
        SetLed( LED_GREEN, LED_OFF );        
        SetLed( LED_RED, LED_OFF );        
        Buzzer = 0;


        while (1)
          {
            TrigWatchDog(); 
            Overload = 0;
            //TavsAlarm = 0;
            //Energy = 0;

            if (PcOnline())
                if ( PcDataOk() )
                  {
                    PcDataDecode();
                  }
            if ( Setup.DioMode != DIOM_INPOWEROK_SN947E ) // Only check analog voltage if DI powerfail is disabled
            {
              if (GetAin(AIN_VDD) < (Setup.PowerFailLimit * 35) )
                  PowerFail = 1;
              else PowerFail = 0;
            }
            
            if ( PCMsgData OR (Setup.PressMode != PRESSMODE_OFF) )
              { // Måledata modtaget fra master:
                  if (Timeout(TIMER_PCSETPUNKT))
                    {
                      SlaveData.Data = 100;	// ingen kommunikation med master 
                      TavsAlarm = 0;
                    }
                  if (SlaveData.Data >= ENERGY_MODE)	// > 10000
                      {
                        if (!PcInEnergyMode)
                          {
                            if (!PcEnergyModeDetected)
                                InitTimer(TIMER_OFFDELAY, (long)Setup.EnergyModeDelay * OFF_DELAY_SCALE);
                            PcEnergyModeDetected = 1;
                          }
                        PcInEnergyMode = 1;
                      }

                  else 
                      {
                        PcInEnergyMode = 0;
                        Energy = 0;
                      }

                  if ( PcEnergyModeDetected && Setup.EnEnergyMode && Timeout(TIMER_OFFDELAY))
                      {
                        Energy = 1;
                        PcEnergyModeDetected = 0;
                      }
                  else 
                    {
                      MsgData[OUT_CO2] = SlaveData.Data;
                      if (PcInEnergyMode)
                          MsgData[OUT_CO2] -= ENERGY_MODE;
                      if (Setup.PressMode != PRESSMODE_OFF)
                        {	// pressostatindgang anvendes
                          if (Setup.PressMode == PRESSMODE_LOWALARM)
                            {
                              if (DIN_PRESSOSTAT)
                                  MsgData[OUT_CO2] = 100;
                              else MsgData[OUT_CO2] = 0;
                            }
                          else
                            {	// PRESSMODE_HIGHALARM
                              if (DIN_PRESSOSTAT)
                                  MsgData[OUT_CO2] = 0;
                              else MsgData[OUT_CO2] = 100;
                            }
                        }
                      MsgData[OUT_CO2] = (int)((MsgData[OUT_CO2] * Co2LinGain) + 0.5);
                      MsgData[OUT_TEMP] = MsgData[OUT_CO2] /*SlaveData.Data*/;
                    }
              }
            else
              {
                  //ScaleAin();
                  SlaveData.Data = 10;
                  MsgData[OUT_CO2] = SlaveData.Data;
                  TavsAlarm = 0;
              }

            Regulator();
            MsgDataDp[OUT_TEMP] = 1;	/* dp for temp. bliver overskrevet et sted !! */
            if (PowerFail)
              {
                if ((Setup.DioMode == DIOM_IN0_SN947E) OR (Setup.DioMode == DIOM_INPOWEROK_SN947E))
                    MsgData[OUT_CO2] = 9999;
                else MsgData[OUT_CO2] = 0;
              }
            CheckDIO();
            
            Displayupdate();
            
            /* Håndtering af kodeindtastning:
            ----------------------------------------------*/
            if (Timeout(TIMER_TASTKODE) && InitKode)
              {
                switch (InitKode)
                  {
                    case 1:
                        switch (Kode)
                          {
                            case KODE1:
                            case KODE2:
                            case KODE3:
                            case KODE4:
                            case KODE5:
                                SetupFunktion = Kode;
                                Kode = 0;
                                InitKode = 2;
                                InitTimer(TIMER_TASTKODE, TASTKODE_TID);
                                break;
                            default: InitKode = 0;
                          }
                        break;
                    case 2:
                        if (Kode == 0)
                          {
                            if (SetupFunktion == KODE1)  	// funktionskode (5)
                              {
                                SetLed( LED_RED, LED_ON );
                                SetLed( LED_GREEN, LED_ON );
                                DisplayText( SetupText+4, TEXT_TIME );
                                DisplayBlink(BlinkAll);
                                MaxRepeatDelay = REPEAT_DELAY_KORT;
                                Indtast( &FuncCode, 0, MIN_SETUPFUNC, MAX_SETUPFUNC, 1);
                                SetupFunc(FuncCode);
                              }
                            else if (SetupFunktion == KODE2)
                                SetupFunc(5);					// OFF enable  (7)
                            else if (SetupFunktion == KODE3)
                                SetupFunc(6);					// OFF delay  (9)
                            else if (SetupFunktion == KODE4)
                                SetupFunc(7);					// PIR delay  (11)
                            else if (SetupFunktion == KODE5)
                                SetupFunc(26);					// lysniveau  (13)
                          }
                        InitKode = 0;
                        break;
                    default: InitKode = 0;
                  }
              }


            Key = KeyActive(SETUP_TIMEOUT); 
            if (Key /*AND !DisplayOff*/)
              {			
                SetLed( LED_RED, LED_ON );
                Overload = 0;
                DisplayOff = 0;

                switch (Key)
                  {
                    case KEY_AFSTIL: 		// Afstil lyd
                      AfstilLyd = 1;
                      if (InitKode == 0)
                        {
                          InitKode = 1;
                          InitTimer(TIMER_TASTKODE, TASTKODE_TID);
                          Kode = 0;
                        }
                      Kode++;
                      break; 
                    case KEY_AFSTIL_CNT:	// Permanent ind/udkobling af lyd	
                       if (FoersteAfstil)
                         {
                           FoersteAfstil = 0;
                           if ( Setup.AlarmLyd )
                               Setup.AlarmLyd = 0;
                           else Setup.AlarmLyd = 1;
                           if (Setup.AlarmLyd)
                               AfstilLyd = 0;
                            WriteSetup();
                          }
                      break;
                    case KEY_UP: 		// setupkode
                      SetLed( LED_RED, LED_ON );
                      SetLed( LED_GREEN, LED_ON );
                      DisplayText( SetupText+4, TEXT_TIME );
                      DisplayBlink(BlinkAll);
                      MaxRepeatDelay = REPEAT_DELAY_KORT;
                      Indtast( &FuncCode, 0, MIN_SETUPFUNC, MAX_SETUPFUNC, 1);
                      SetupFunc(FuncCode);

                      break; 

                    default: ;
                  }		    
              }	// if (Key.....        
            else FoersteAfstil = 1;

          }	// while (1.....         
    }
    /*========================================================
     SN952
    ========================================================*/
    else if( i8SelectDevice == SW_SN952 )
    {
        TRISB7 = 1;		// RB7 = input for default setup mulighed
     
        Setup = Setup_D_SN952; 
        
        if (ReadSetup())
          {	// EEPROM-data er ok. 
            SetLed( LED_GREEN, LED_ON );
            InitTimer(TIMER_UTIL, 2000);
            while (!Timeout(TIMER_UTIL))
                TrigWatchDog();
          }
        
        TRISB7 = 0;		//	RB7 = output for display drive
        SetLed( LED_GREEN, LED_OFF );        
        SetLed( LED_RED, LED_OFF );        
        Key = KeyActive(SETUP_TIMEOUT); 
        InitSetup();
        PcStartRx();
        MaxRepeatDelay = REPEAT_DELAY_LANG;
        InitTimer(TIMER_ONDELAY, Setup.OnDelay * 1000);
        InitTimer(TIMER_OFFDELAY, (long)Setup.EnergyModeDelay * OFF_DELAY_SCALE);
        InitAvg ( GetAinMCP(), AVG_CO2 );

        //Test:
        //-------------------------------------------*/
        SetLed( LED_GREEN, LED_ON );
        SetLed( LED_RED, LED_ON );
        Buzzer = BUZZER_ON;
        InitTimer(TIMER_UTIL, 300);
        while (!Timeout(TIMER_UTIL))
            TrigWatchDog();
        SetLed( LED_GREEN, LED_OFF );        
        SetLed( LED_RED, LED_OFF );        
        Buzzer = 0;


        while (1)
          {
            TrigWatchDog(); 
            Overload = 0;
            //TavsAlarm = 0;
            //Energy = 0;

            if (PcOnline())
                if ( PcDataOk() )
                  {
                    PcDataDecode();
                  }

            if (GetAin(AIN_VDD) < (Setup.PowerFailLimit * 35) )
            {
              PowerFail = 1;
            }
            else
            { 
              PowerFail = 0;
            }

            if (ADmcpOk())
              {
                FlowInput = GetAinMCP();

                FlowInput -= Setup.CO2SU.MinInput;
                FlowInput = (int)((FlowInput * Co2LinGain * Setup.CO2SU.MaxInputKorr / 10) + 0.5);
                FlowInput = Avg( FlowInput, AVG_CO2, CO2_RES, 0);  	// ingen displayfilter    
                FlowInput += Setup.CO2SU.MinDisplay[AOSU_CO2];
                FlowInput += Setup.CO2SU.MinInputKorr;
                if (FlowInput > Setup.CO2SU.MaxDisplay[AOSU_CO2])
                  {
                    FlowInput = Setup.CO2SU.MaxDisplay[AOSU_CO2];
                    InitAvg ( FlowInput - (Setup.CO2SU.MinDisplay[AOSU_CO2] + Setup.CO2SU.MinInputKorr), AVG_CO2 );
                  }
                if (FlowInput < Setup.CO2SU.MinDisplay[AOSU_CO2])
                  {
                    FlowInput = Setup.CO2SU.MinDisplay[AOSU_CO2];
                    InitAvg ( FlowInput - (Setup.CO2SU.MinDisplay[AOSU_CO2] + Setup.CO2SU.MinInputKorr), AVG_CO2 );
                  }
              }  


            if ( PCMsgData OR (Setup.PressMode == INPUTMODE_PRESSLOALARM) OR (Setup.PressMode ==INPUTMODE_PRESSHIALARM) )
              { // Måledata modtaget fra master eller presostatmode:
                  if (Timeout(TIMER_PCSETPUNKT))
                    {
                      SlaveData.Data = 0;	// ingen kommunikation med master 
                      TavsAlarm = 0;
                    }
                  if (SlaveData.Data >= ENERGY_MODE)	// > 10000
                      {
                        if (!PcInEnergyMode)
                          {
                            if (!PcEnergyModeDetected)
                                InitTimer(TIMER_OFFDELAY, (long)Setup.EnergyModeDelay * OFF_DELAY_SCALE);
                            PcEnergyModeDetected = 1;
                          }
                        PcInEnergyMode = 1;
                      }

                  else 
                      {
                        PcInEnergyMode = 0;
                      }

                  if ( PcEnergyModeDetected && Setup.EnEnergyMode && Timeout(TIMER_OFFDELAY))
                      {
                        Energy = 1;
                        PcEnergyModeDetected = 0;
                      }
                  else 
                    {
                      if (Setup.PressMode == INPUTMODE_RS485)
                        {
                          MsgData[OUT_CO2] = SlaveData.Data;
                          if (PcInEnergyMode)
                              MsgData[OUT_CO2] -= ENERGY_MODE;
                        }
                      else if (Setup.PressMode == INPUTMODE_FLOWINPUT)
                        {
                          MsgData[OUT_CO2] = FlowInput;
                        }
                      if ( (Setup.PressMode ==INPUTMODE_PRESSLOALARM) OR (Setup.PressMode ==INPUTMODE_PRESSHIALARM) )
                        {	// pressostatindgang anvendes
                          if (Setup.PressMode == INPUTMODE_PRESSLOALARM)
                            {
                              if (DIN_PRESSOSTAT)
                                  MsgData[OUT_CO2] = 100;
                              else MsgData[OUT_CO2] = 0;
                            }
                          else
                            {	// INPUTMODE_PRESSHIALARM)
                              if (DIN_PRESSOSTAT)
                                  MsgData[OUT_CO2] = 0;
                              else MsgData[OUT_CO2] = 100;
                            }
                        }
                    }
              }
            else
              {
                  MsgData[OUT_CO2] = FlowInput;              
                  TavsAlarm = 0;
              }

            Regulator();
            MsgDataDp[OUT_TEMP] = 1;	/* dp for temp. bliver overskrevet et sted !! */

            Displayupdate();
            
            CheckDIO();
            LoadAout();

            /* Håndtering af kodeindtastning:
            ----------------------------------------------*/
            if (Timeout(TIMER_TASTKODE) && InitKode)
              {
                switch (InitKode)
                  {
                    case 1:
                        switch (Kode)
                          {
                            case KODE1:
                            case KODE2:
                            case KODE3:
                            case KODE4:
                            case KODE5:
                                SetupFunktion = Kode;
                                Kode = 0;
                                InitKode = 2;
                                InitTimer(TIMER_TASTKODE, TASTKODE_TID);
                                break;
                            default: InitKode = 0;
                          }
                        break;
                    case 2:
                        if (Kode == 0)
                          {
                            if (SetupFunktion == KODE1)  	// funktionskode (5)
                              {
                                SetLed( LED_RED, LED_ON );
                                SetLed( LED_GREEN, LED_ON );
                                DisplayText( SetupText+4, TEXT_TIME );
                                DisplayBlink(BlinkAll);
                                MaxRepeatDelay = REPEAT_DELAY_KORT;
                                Indtast( &FuncCode, 0, MIN_SETUPFUNC, MAX_SETUPFUNC, 1);
                                SetupFunc(FuncCode);
                              }
                            else if (SetupFunktion == KODE2)
                                SetupFunc(5);					// OFF enable  (7)
                            else if (SetupFunktion == KODE3)
                                SetupFunc(6);					// OFF delay  (9)
                            //else if (SetupFunktion == KODE4)
                            //    SetupFunc(2);					// max aout  (11)
                            else if (SetupFunktion == KODE5)
                                SetupFunc(26);					// lysniveau  (13)
                          }
                        InitKode = 0;
                        break;
                    default: InitKode = 0;
                  }
              }


            Key = KeyActive(SETUP_TIMEOUT); 
            if (Key /*AND !DisplayOff*/)
              {			
                SetLed( LED_RED, LED_ON );
                Overload = 0;
                DisplayOff = 0;

                switch (Key)
                  {
                    case KEY_AFSTIL: 		// Afstil lyd
                      AfstilLyd = 1;
                      if (InitKode == 0)
                        {
                          InitKode = 1;
                          InitTimer(TIMER_TASTKODE, TASTKODE_TID);
                          Kode = 0;
                        }
                      Kode++;
                      break; 
                    case KEY_AFSTIL_CNT:	// Permanent ind/udkobling af lyd	
                       if (FoersteAfstil)
                         {
                           FoersteAfstil = 0;
                           if ( Setup.AlarmLyd )
                               Setup.AlarmLyd = 0;
                           else Setup.AlarmLyd = 1;
                           if (Setup.AlarmLyd)
                               AfstilLyd = 0;
                            WriteSetup();
                          }
                      break;
                    case KEY_UP: 		// setupkode
                      SetLed( LED_RED, LED_ON );
                      SetLed( LED_GREEN, LED_ON );
                      DisplayText( SetupText+4, TEXT_TIME );
                      DisplayBlink(BlinkAll);
                      MaxRepeatDelay = REPEAT_DELAY_KORT;
                      Indtast( &FuncCode, 0, MIN_SETUPFUNC, MAX_SETUPFUNC, 1);
                      SetupFunc(FuncCode);

                      break; 

                    default: ;
                  }		    
              }	// if (Key.....        
            else FoersteAfstil = 1;

          }	// while (1.....            
    }

  }