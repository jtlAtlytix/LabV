/************************************************************************************
SN949: Spjældmotorstyring m. korrektion for differenstryk.
     - version med analog og digital I/O.


Oprindelse:		SN915-2, version 5.2. (herefter SN923-2).

version 1.0		dato: 2001.12.07  (CS: FFA8)
        CPU: PIC16F876

version 1.01:	dato: 2001.12.09  (CS: xxxx)
        Ny tryktabel.
				
version 1.02:	dato: 2001.12.10  (CS: 3BE4)
        Ny tryktabel (færre indgange).

version 1.03:	dato: 2001.12.11  (CS: 3BE0)
        Ny 'fin' neutralzone.

version 1.04:	dato: 2001.12.13  (CS: 3BF5)
        Ny 'fin' neutralzone.

version 1.05:	dato: 2001.12.16  (CS: xxxx)
        Ventilstepfunktion ændret for at kunne give kraftigere step-pulser.

version 1.06:	dato: 2002.08.07  (CS: xxxx)
        Konstant 'MOTORSLIP' ændret til 2.

version 1.07:	dato: 2002.08.30  (CS: xxxx)
        Konstant 'AIN_SETP_UP/DN' ændret til 15.
        Konstant 'AVG_NBR' ændret til 250.

version 1.08:	dato: 2002.11.04  (CS: xxxx)
        Ny Configvalue for CPU: PIC16F876A.

version 1.09:	dato: 2004.02.17  (CS: xxxx)
        Ændret (forøget) hastighed indenfor grov neutralzone (pulser).

version 1.10:	dato: 2004.09.26  (CS: xxxx)
        Timing i forb. med aflæsning af A/D konverter ændret.

version 1.11:	dato: 2007.10.31  (CS: xxxx)
        Ved Alarm (for lidt luft) udlæses 0 på Aout.

version 1.20:	dato: 2008.03.25  (CS: xxxx)
        Funktion (UP+PGM) for online - finjustering af motor min pos. indført.
        Funktion afsluttes ved aktivering af PGM.
        (Funktion for justering af setpunktlin. fjernet).
				
2012.06.24:		Ver. 2.0 
        Ny hardware: ver 2.0  (herefter type: SN949)
        Ny CPU: PIC18F24K22.

2013.03.04:		Ver. 2.1 
        Ny hardware: ver 2.1
				
2014.05.01:		Ver. 2.20
        Ny hardware: ver 2.2
        Ny CPU: PIC18F25K22.
        1. softwareversion.
        Hardwaretest kan ikke aktiveres.
        Div. setupfunktioner for RS485 styring mangler.
        Trykkor. tabel udviddet til 7 søjler (ventil 411 / 4000m3).

2014.05.02:		Ver. 2.21
        LED_OK lyser når tryk er ok og setpunktsignal er indefor området for ventilstørrelsen.
        LED_PGM lyser når tastatur er låst op.
        LED_PGM blinker når setupfunktion aktiveres.

2014.10.16:		Ver. 2.22
        Ny register ( 20) tilføjet for skrivning til "PCSetpunktModtaget" via PcRcvIreg.
        PCSetpunktModtaget aftiveres ikke af funktioner for modtagelse af data fra PC.

2014.12.08:		Ver. 2.23
                MOTORSLIP ændret fra 2 til 0.
                Datastruktur 'PcRcvCtlRetType' ændret (som SN937 v. 4.07).
                Alarm status sendesretur til master via PcRxCtl.
        Default RS485 adr.: 100.
                Fejl i forb. med at RS485 control on/off ikke gemmes i EEPROM - udbedret.
                Nyt register (20) for visning af programtype (1 / 2100 / 4000) tilføjet.
                
2015.02.02:		Ver. 2.24
        Ved udløb af forcertid (8sek.) genstartes ventil-timeout (5 sek.), hvorefter 
        ventilen forsøger at køre i 5 sek.

2015.05.05		ver. 2.25
        Port B pull up disablet
        MCLR input disablet.
        Funktion 'WriteEeprom()' tilpasset PIC18F25K22.
        Max Ventil: ny defaultværdi.

2015.05.06		ver. 2.26
        Konstanter for midling af setpunktsignal ændret fra 15 til 1.
        PROP_F og PROP_B ændret fra 50% til 60%.
				
2015.06.24		ver. 2.27
        Ingen alarm mere for setpunkt < min. setpunkt.
				
2016.05.26		ver. 2.30
                Modificeret for compilering med XC8 (MPLABX).
                Com 2 tilføjet (adgang via pgm conn. og tilhørende kantconn.)
                På skærmbillede for SN937utl vises programtype i felt: Antal AIN for sum).


2016.05.30		ver. 2.31
                Trykreg indkoblingsforsinkelse ( reg. 25 ): ny defaultværdi 5 sek.

2016.06.01		ver. 2.32
                Nye defaultværdier.

2017.12.16      ver. 3.00
                Universal version: trykreg. ventil 2100, ventil 4000.
                Nyt reg. 19:    0-> normal (direkte) skift til styresignal (ain) fra regulering
                                    ved ændring i lågesignal fra sumboks.
                                1-> relativ skift til styresignal (motor flyttes kun med 
                                    ændringen i lågesignalet).
                Setupregister / statusregister 30..36 flyttet til 40..46
                Programtypevalg flyttet fra reg. 50 til 60

2017.12.17      ver. 3.01
                Register 22 skalerer tryksignal 0,000..9,999  gg  (0,500gg)
                Nyt register 31 bestemmer spring (ain) polaritet.
                Fejl i forb. med at indtastning var blokeret efter power-up og uden ser. comm. - udbedret.
                Nye default data.

2018.01.11      ver. 3.02
                Opstartsforsinkelse er ændret fra 1 sek. til 3 sek.
                Tastatur enables (låses op) ved seriel kommunikation.
                Testprogram forsynet med timeout på 60 sek.
                Div. ændringer i testprogram.
 
2018.04.29      ver. 3.03
                Tryk  < Setup.MinTryk medfører nu alarm.
 
2018.05.09      ver. 3.04
                Fejl i forb. med afslutning af 'set min/max ventilstilling' startet fra SN937Utl - udbedret.

2018.05.13      ver. 3.05
                Interrupt disables under aflæsning af tryktransducer, 
                for at sikre at begge bytes i målingen tilhører samme konvertering.
                'Rigtigt tryk' vises nu også i trykregulering.
                Uskalerede data vises i felt (A2) Aout2 i PC-program.

2018.05.25      ver. 3.052
                Trykmidling foretages nu på uskalerede data fra tryktransducer.
 
2018.06.03      ver. 3.053
                Fejl i forb. med at analog input kunnne anvendes både til setpunkt og springfunktion - udbedret.
                Nyt register 'NeutralVentil (reg. 32) er neutralzoneLav for ventilstyring.

2018.06.06      ver. 3.06
                Analog inputskalering ændret således at MinSetpunkt (f.eks. 50mV) ikke mere
                påvirker grænsen for max. luftmængde (MaxSetpunktVentil).

2018.07.13      ver. 3.07
                Powerfailhåndtering m. batteribackup indført.
                Backupfunktion (reg. 28): default åbne

2018.12.21      ver. 3.08
                Backupfunktion (reg. 28): default OFF ( ikke aktiv ).

2019.07.11      ver. 3.081
                Power fail grænse (reg. 29): default 20V.
                Nyt register (33): Midling af setpunkt input (default 1) tilføjet.

2019.08.23      ver. 3.09
                Nyt register 'RS485DataType' (reg. 34): 0 -> Setpunkt (ventilpos.), 1: ON/OFF (setpunkt hentes i reg. 35 hhv. 36)
                Nyt register 'OnSetpunkt'  (reg. 35):  ventilsetpunkt for ON  input  (i ON/OFF mode).
                Nyt register 'OffSetpunkt' (reg. 36):  ventilsetpunkt for OFF input  (i ON/OFF mode).
                Ny mode i register 'Rs485Ctl' (reg. 20):    0 -> ikke RS485 styring
                                                            1 -> RS485 styring med returdata.
                                                            2 -> RS485 styring uden returdata (slave mode).
                Antal tryksøjler i lin. tabeller ændret fra 7 til 12.
                Korrektion for motorslip ændret således, at motorslip adderes til fejl 
                både når ventil åbner og når ventil står stille (hvis sidste bevægelse var 'åbne').
                ON/OFF mode:    Fejl undertrykkes i pos. OFF.
                                Fejl sendes retur til master både som Motoralarm og som flowalarm.

2019.08.28      ver. 3.091
                Default ventiltype ændret til 4000m3

2019.09.02      ver. 3.092
                Baudrategen. ændret til 16bit for at overkomme kendt fejl i CPU hardware.
                Nyt register (37) for motorslip (tidligere konstant).

2019.09.09      ver. 3.093
                Interrupt disables af to omgange under læsning af trykmåler.

2019.09.30      ver. 3.094
                Nyt register (38) for valg af analog outputdata:
                    Standard:  0 = luftmængde,   1 = motorpos
                    Tryk:      0 = tryk,         1 = motorpos

2019.11.19      ver. 3.10
                Nye registre for skalering af input - f.eks. 0..10V / 200m3..2000m:
                    Reg. 50: Min analog input - svarende til min. ønsket luftmængde (0V)
                    Reg. 51: Max analog input - svarende til max. ønsket luftmængde (10V)
                    Reg. 52: Min ønsket luftmængde (0 m3)
                    Reg. 53: Max ønsket luftmængde (2000 m3)
                    Reg. 54: Min luftmængde for ventil (0 m3)
                    Reg. 55: Max luftmængde for ventil (2000 m3)

2019.12.30      ver. 3.11 
                Fejl i forb. med at en værdi > 0 i reg. 52 medførte forkerte mortorpositioner - udbedret.
                Nye defaultværdier: min. max tryk  /  2401, 6385
                Trykinput for ventillin. (tabel) ændret til 0.1023 for at nå maxværdier (300Pa søjle).

2020.05.06      ver. 3.12
                Fejl i forb. med udregning af aktuel luftmængde til reg. 43, udbedret.
                Fejl i forb. med at digital indgang ikke virkede korrekt efter ændring 
                    af programtype fra 4000m3 til trykstyring, udbedret.
                Skaleret tryk (ikke TrykReal) sendes retur til SN937 hvis pgm.type er trykreg.
                Luftmængde sendes retur til SN937 hvis pgm.type er ventil 2100 eller 4000m3.
                Motorpos sendes retur ved alle pgm.typer.
                Fejl i forb. med beregning af aktuel luftmængde (reg. 43) udbedret.

2020.07.10      ver. 3.13
                Når analog outputdata er 'luftmængde/tryk' (via reg. 38) og alarm er aktiv, vises luftmængde
                som 0 i returdata til SN937 og på analog udgang.
                Spjældstilling går ikke på 0 ved alarm.

2021.04.05      ver. 3.14
                Funktion PcRxCtlRW kan nu returnere 3 eller 8 værdier (til SN937).
                Reg 56 (min) og 57 (max) skalerer aktuel luftmængde, der returneres til 937.
                Tryk skaleres som 0.. 100 returneres også (index 9 / OPT).
                I trykreg. mode returneres tryk som 0..100, mod normalt som 0..400 pA.
                Dørkontaktmaske (reg. 22) udmasker dørkontakt 1..4 ( 1 = aktiv kontakt):
                    Dørkontakt 1 (X2/30): maske for aktiv kontakt = 0x10 ( decimal 16 ).
                    Dørkontakt 2 (X2/31): maske for aktiv kontakt = 0x20 ( decimal 32 ).
                    Dørkontakt 3 (X2/32): maske for aktiv kontakt = 0x40 ( decimal 64 ).
                    Dørkontakt 4 (X2/33): maske for aktiv kontakt = 0x80 ( decimal 128 ).

2021.04.16      ver. 3.142
                min og max luftmængde udlæses som ventil-værdier (reg. 52 0g 53), også i on/off mode

2021.05.05      ver. 3.143
                Midling af Aout-signal tilføjet.
                Tidskonstant for midling (0..10sek) ændres via reg. 38 ( i 0,1 sek step).
                Note: Er det ikke reg 39 der menes?

2021.05.11      ver. 3.144
                Fejl i forb. med beregning af setpunkt-luftmængde udbedret (for returdata).

2022.04.11      ver. 3.15
                Midling af luftmængde tilføjet. Samme algoritme som bruges på Aout signalet.
                Tidskonstant for midling (0..10sek) ændres via reg. 58 ( i 0,1 sek step).

 ***************************************************************************************************************/

#include <htc.h>
//#include <pic18f24K22.h>		/* standard headerfil (pic18f24k22.h) er modificeret !!!!! */
#include <string.h>
#include "i2c.h"


/*---------------------------------------
Configuration bits (PIC18F24K22):
-----------------------------------------*/
#define CONFIGVALUE1	0x09FF	  		/* osc switchover disable, fail safe clk. mon. disable, int. osc. clock out på OSC2 */
#define CONFIGVALUE2	0x1F06	  		/* WD postscale 1:128, BOR: 2,85V, PUT enable*/
//#define CONFIGVALUE3	0x84F9	  		/* higher power op., port B = dig. I/O, CCP2 -> RB3 */
#define CONFIGVALUE3	0x04FF	  		/* MCLR disable (RE3 = input), higher power op., port B = dig. I/O, CCP2 -> RB3 */
#define CONFIGVALUE4	0xFF81	  		/* debug disable, ext. inst. disable, LVP disable, STVREN */
#define CONFIGVALUE5	0x8000	  		/* protect BB, code protect, no EEPROM protect */
#define CONFIGVALUE6	0xE00F	  		/* no write protect */
#define CONFIGVALUE7	0xFFFF	  		/* no table read protect */


__PROG_CONFIG(1, CONFIGVALUE1);
__PROG_CONFIG(2, CONFIGVALUE2);
__PROG_CONFIG(3, CONFIGVALUE3);
__PROG_CONFIG(4, CONFIGVALUE4);
__PROG_CONFIG(5, CONFIGVALUE5);
__PROG_CONFIG(6, CONFIGVALUE6);
__PROG_CONFIG(7, CONFIGVALUE7);


/*---------------------------------------
Globale definitioner:
-----------------------------------------*/
#define SW_VER  330       /* program version x.xx */

//#define TRUE    1		// defineret i is2.h
//#define FALSE   0
#define AND	    &&
#define OR      ||
#define BITAND  &
#define BITOR   |
#define BITINVERT ~


#define MAX_AOUT		0x03ff
#define MAX_AIN			0x03ff
#define AIO_FS          1000    /* full scale analoge signaler - intern */
#define MAX_PRES		16384	// kun info - tryk skaleres: 0..1023
#define MIN_PRES		2048	// kun info


#define DIN_KEY_PGM		PORTBbits.RB7		/* input f. tast 'PRG' */
#define DIN_KEY_MAX		PORTBbits.RB6		/* input f. tast 'Max' */
#define DIN_KEY_UP		PORTBbits.RB1		/* input f. tast 'Up' */
#define DIN_KEY_DN		PORTBbits.RB4		/* input f. tast 'Down' */
#define KEY_PGM			8		/* tast 'PRG' */
#define KEY_MAX			4		/* tast 'Max' */
#define KEY_UP			2		/* tast 'Up' */
#define KEY_DN			1		/* tast 'Down' */
#define KEY_DOUBLE			KEY_UP+KEY_DN			/* tast UP og DN aktiveret samtidig */


// Ventilmenu (2100, 4000m3):
#define SETUP_VENTIL_MAX	KEY_PGM							/* setupfunktion #0 - ventil max (online) / reg. puls- og pausetid */
#define SETUP_SETP			KEY_PGM+KEY_MAX					/* setupfunktion #1 - min og max setpunkt */
#define SETUP_PGMTYPE		KEY_PGM+KEY_UP					/* setupfunktion #2 - konfigurations - undermenu */
#define SETUP_AOUT			KEY_PGM+KEY_UP+KEY_MAX			/* setupfunktion #3 - min og max analog output */
#define SETUP_SETP_VENTIL	KEY_PGM+KEY_DN					/* setupfunktion #4 - ventilsetpunkt / reg. neutralzone og trykmidling  */
#define SETUP_VENTIL		KEY_PGM+KEY_DN+KEY_MAX			/* setupfunktion #5 - ventilyderstillinger */
#define SETUP_MIN_TRYK		KEY_PGM+KEY_UP+KEY_DN			/* setupfunktion #6 - min. dif.tryk */
#define SETUP_MAX_TRYK		KEY_PGM+KEY_UP+KEY_DN+KEY_MAX	/* setupfunktion #7 - max. dif.tryk */

// Trykknap menu for tryk modul funktion
#define SETUP_TRYK_JUSTER_RAMPETID	KEY_PGM							/* setupfunktion #0 - rampetid */
#define SETUP_TRYK_NEUTRAL			KEY_PGM+KEY_MAX					/* setupfunktion #1 - neutralzone */
#define SETUP_TRYK_AVG_TRYK			KEY_PGM+KEY_UP					/* setupfunktion #2 - trykmidling */
#define SETUP_TRYK_SETP				KEY_PGM+KEY_UP+KEY_MAX			/* setupfunktion #3 - setpunkt */
#define SETUP_TRYK_AOUT				KEY_PGM+KEY_DN					/* setupfunktion #4 - analog output */
#define SETUP_TRYK_REG				KEY_PGM+KEY_DN+KEY_MAX			/* setupfunktion #5 - regulator aktiv */
#define SETUP_TRYK_MIN_TRYK			KEY_PGM+KEY_UP+KEY_DN			/* setupfunktion #6 - min. tryk */
#define SETUP_TRYK_MAX_TRYK			KEY_PGM+KEY_UP+KEY_DN+KEY_MAX	/* setupfunktion #7 - max tryk */

#define SETUP_TEST  		KEY_PGM+KEY_DN				/* test funktion */

#define DIN_OVLD		PORTCbits.RC1		/* motordriver overload */
#define DIN_OVLD_DIR	TRISCbits.TRISC1	/* maske for styring af overload I/O */

#define DIN_DIGIN		PORTBbits.RB0		/* digital input */
#define DIN_DIGIN_DIR	TRISBbits.TRISB0

#define DOUT_LED_PGM	PORTCbits.RC0
#define DOUT_LED_OK		PORTCbits.RC5
#define LED_PGM			1
#define LED_OK			2
#define LED_OFF     	0   	/* LED slukket */
#define LED_ON      	1   	/* LED med konstant lys */
#define LED_FRQ1    	2   	/* LED med blinkfrekvs 1 - langsom */
#define LED_FRQ2    	3   	/* LED med blinkfrekvs 2 - hurtig */

#define DOUT_OK			PORTAbits.RA7		/* digital output - alarmudgang */
//#define DOUT_TEST		PORTCbits.RC6		/* testudgang - 1 puls / prog. gennemløb */

#define DOUT_H_DIS		PORTBbits.RB3		/* motordrive disable */
#define DOUT_H_LFT		PORTBbits.RB2		/* motordrive H-venstre 0: low,  1: high */
#define DOUT_H_RGHT		PORTBbits.RB5		/* motordrive H-højre   0: low,  1: high */

#define TIMER_RXTIMEOUT		0	/* timer for timeout ved modtagelse af RS485 data */
/* NB! spec. timer for int.rutine - skal være nummer 0 !!! */

#define TIMER_VENTIL    1       /* timer for kontrol af ventilfunktion */
#define TIMER_HYST      2       /* timer for styring af stor / lille hyst. - ventil */
#define TIMER_REPEAT    3       /* timer for tastgentagelse */
#define TIMER_UTIL      4       /* generel timer */
#define TIMER_FORCER    5       /* timer for styring af forcering ved fastkørt motor */
#define TIMER_HAST      6       /* timer for kontrol af motorhastighed */
#define TIMER_SAMPLE    7       /* timer for styring af rampetid */
#define TIMER_REGPULS   8       /* timer for styring af regulator puls- og pausetid */
#define TIMER_SETUPTIMEOUT  9      /* timer for timeout ved setupfunktioner */
#define TIMER_COM       10      /* timer for ser. comm. */
#define TIMER_INPSAMPLE 11      /* timer for detektering af ændring i inputsignal */
#define TIMER_REGDELAY  12      /* timer for forsinket regulatorindkobling efter ændring i inputsignal */
#define TIMER_DOORDELAY 13      /* timer for forsinket regulatorindkobling efter dør åben */
#define TIMER_REGOFFDELAY   14      /* timer for forsinket regulatorudkobling efter ændring i inputsignal */

#define RXTIMEOUT		500		/* timeout for modtagelse af telegram */
#define VENTIL_TID      4000    /* timeout for ventilvandring */
#define HYST_TID        2000    /* tid for skift til lav hyst. */
#define VENTIL_PAUSE_TID 300    /* tid imellem pulser ved ventilrampe */
#define REPEAT_DELAY    1000	/* tid før gentagelse af tast. */
#define REPEAT_TICK      100	/* tid for gentagelseshastighed */
#define TRYK_DELAY		5000	/* tid hvori korrekt tryk afventes */
/*#define OPSTART_DELAY  15000*/ /* opstarts-forsinkelse */
#define OPSTART_DELAY  3000	/* opstarts-forsinkelse */
#define GANGTID 		1000	/* tid for fuld motorvandring med fuld hastighed - 1 sek. */
#define SETUP_TIMEOUT   600000  /* setup timeout: 600sek = 10 min. */

#define BYPASS_MODE     KEY_UP+KEY_DN       /* funktion: default setup */
#define HWTEST_MODE     KEY_MAX+KEY_PGM       /* funktion: test hardware efterfulgt af default setup */

#define NEUTRAL_NORM    AIO_FS / 30     /* normal neutralzone: 3 % af FS */
#define NEUTRAL_CALIB   AIO_FS / 100    /* kalib. neutralzone: 1 % af FS */
#define NEUTRAL_LAV     AIO_FS / 100    /* neutralzone f. indtrækning: 1 % af FS */

#define PROP_F           60     /* motorreg. prop. bånd i % - retning frem */
#define MIN_HAST_F       20     /* min. motorhastighed i % -  retning frem */
#define MIN_PULSHAST_F   20     /* min. motorhastighed i % -  retning frem - pulser */
#define MAX_HAST_F      100     /* max. motorhastighed i % -  retning frem */

#define PROP_B           60     /* motorreg. prop. bånd i % - retning tilbage */
#define MIN_HAST_B       20     /* min. motorhastighed i % -  retning tilbage */
#define MIN_PULSHAST_B   20     /* min. motorhastighed i % -  retning tilbage - pulser */
#define MAX_HAST_B      100     /* max. motorhastighed i % -  retning tilbage */


#define MotorGainF     ((float)(MAX_HAST_F - MIN_HAST_F) * (100 / PROP_F)) / AIO_FS
#define MotorGainB     ((float)(MAX_HAST_B - MIN_HAST_B) * (100 / PROP_B)) / AIO_FS

#define DEF_MAX_VENTIL   600    /* defaultværdi for max ventil (potm.) vandring */
#define DEF_MIN_VENTIL   100    /* defaultværdi for min ventil (potm.) position */
#define VENTIL_STEP_TID	 8		/* tid for 1 ventil-step i msek. */
#define MOTORSLIP		 3		/* motorslip:  2count - > 2/1023  NB! nu en del af setup - reg. 37  */
#define MODE_STOP_EN	  1		/* 'Motor Enable' signal i standset tilstand, 1 -> bremset motor */

#define EEP_SIGNATURE	0x55aa55aaL		/* EEPROM testværdi */


#define SETP_SEGM		9	/* antal segmenter i setp. lin. tab. (antal -2 kan ændres) */
#define TABEL_STEP	  128   /* 1024 / (SETP_SEGM - 1)*/	/* antal count imellem tabelindgange */


/* Forcering af forhindring for motorbevægelse:
------------------------------------------------------*/
#define FORCER_PAUSE    8000    /* pause imellem detektering af fastkørt motor og nyt forsøg */
#define FORCER_TID      2000    /* tid for kørsel til pos. for forsøg på forcering */
#define MAX_FORCER		0		/* max antal forceringer */
#define FORCER_OFFSET	AIO_FS / 3		/* offset for pos. i forb. med forcering - 33 % af total vandring */
#define MAX_STEP_FREM	15		/* max antal step i retning åbne  - indenfor stor neutralzone */
#define MAX_STEP_BAK	15		/* max antal step i retning lukke - indenfor stor neutralzone */

/* Midling af trykmåling:
-------------------------------------*/
#define MIN_AVG_TRYK    0   			/* min. trykmidling i 0,1 sek */
#define MAX_AVG_TRYK  100   			/* max. trykmidling i 0,1 sek -> 10,0 sek */


/* Trykregulering:
-------------------------------------*/
#define SAMPLE_TID      	50       	/* tid pr. regulatorgennemløb - i msek. (helt antal X TIMER_TICK !!) */
#define MAX_RAMPE       	AIO_FS / 2  /* rampebegrænsning (+/-) */
#define OUTPUT_NEUTRAL  	AIO_FS / 2  /* output neutralpunkt (midtpunkt) */
#define MIN_RAMPETID    	2   		/* min. rampetid i sek */
#define MAX_RAMPETID   		60   		/* max. rampetid i sek */
#define MIN_NEUTRAL			0			/* min. neutralzone i 0,1 % -> 0,0 % */
#define MAX_NEUTRAL	  		200			/* max. neutralzone i 0,1 % -> 20,0 % */
#define REG_ENABLE_DELAY	10000		/* delay fra dørkontakt aktiv til regulator frigivelse (msek) */

#define NEUTRAL_GROV		600			/* Neutralzone - grov:  500 % af neutralzone */
#define MIN_PULSTID			0			/* min reg. pulstid * 10 msek ->     0 msek. */
#define MAX_PULSTID			100			/* max reg. pulstid * 10 msek ->  1000 msek. */
#define PULS_POWER_F		10/*35*/			/* pulsamplitude - retning frem */
#define PULS_POWER_B		10/*35*/			/* pulsamplitude - retning tilbage */
#define MIN_PAUSETID		0			/* min reg. pausetid * 100 msek ->       0 msek. */
#define MAX_PAUSETID		100			/* max reg. pausetid * 100 msek ->  10 000 msek. */

#define INPUT_SAMPLETID     1000        /* tid for check af ændring i indgangssignal */
#define MAX_TRYKSETPUNKT    1000        /* max internt tryksetpunkt */

#define KLEMME6_TRIG_MASK               0x0100      /* Maske for test på klemme 6 */

/* Midling af setpunktsignal:
-------------------------------------*/
#define LOOP_TID		10	/* program gennemløbstid: ca. 10 msek. */
#define AVG_SETP_UP		1	/* midling af stigende setpunktsignal: 15 x 25 msek = 375 msek */
#define AVG_SETP_DN		1	/* midling af faldende setpunktsignal: 15 x 25 msek = 375 msek */


/* RS485 kommunikation:
---------------------------------------------------------------------*/
#define MIN_RSADR       1       /* min. RS485 adresse */
#define MAX_RSADR       25      /* max. RS485 adresse */
#define DEF_RSADR       100     /* default RS485 adresse */
#define BROADCAST_ADR   255     /* alle svarer på adressen - ingen ack. */
#define TEST_ADR        254     /* alle svarer på adressen - normal ack. (punkt til punkt komm.) */
#define DOUT_TXEN		PORTAbits.RA4
#define IOMODE_TXEN		TRISAbits.TRISA4

//#define IO2MODE_TXEN	TRISBbits.TRISB7

#define PC_ADR          128     /* PC adresse - 0x80 */
#define PCCOM_STOP      0xaa    /* stop char - PC com. */

#define GLOBAL_COM      0       /* kontrol comm. kanal */
#define LOCAL_COM       1       /* setup com. kanal */


/* Programopsætning / options:
   Aktive options = 1, alle øvrige = 0.
---------------------------------------------------------------------------------------*/
#define OPTION_LUK_MIN		0				/* isat jumper -> motor kører til min. pos. */
#define OPTION_LUK_MAX		0				/* isat jumper -> motor kører til max. pos.  */


/* PC kommandoer:
--------------------------------------------------------------------*/
#define TX_ID			0x01	/* telegram: send identifikation */
#define TX_SETUP		0x02	/* telegram: send setupdata */
#define TX_MSGDATA		0x03	/* telegram: send måleværdisæt */
#define RX_ID			0x04	/* telegram: modtag identifikation */
#define RX_MSGDATA		0x06	/* telegram: modtag måleværdisæt */
#define RX_ACK			0x08	/* telegram: modtag ack */
#define TX_MSGDATA16	0x09	/* telegram: send måleværdi - 16 bit heltal */
#define RX_MSGDATA16	0x0a	/* telegram: modtag måleværdi - 16 bit heltal */

#define TX_SETPUNKT		0x11	/* telegram: send setpunkter */
#define RX_SETPUNKT		0x12	/* telegram: modtag setpunkter */
#define TX_MINAOUT      0x13    /* telegram: send min. analoge outputværdier */
#define RX_MINAOUT      0x14    /* telegram: modtag min. analoge outputværdier */
#define TX_MAXAOUT      0x15    /* telegram: send max. analoge outputværdier */
#define RX_MAXAOUT      0x16    /* telegram: modtag max. analoge outputværdier */

#define TX_IREG         0x21    /* telegram: send register (16 bit heltal) */
#define RX_IREG         0x22    /* telegram: modtag register (16 bit heltal) */
#define TX_LREG         0x23    /* telegram: send register (32 bit heltal) */
#define RX_LREG         0x24    /* telegram: modtag register (32 bit heltal) */

#define RX_ADR          0x29    /* telegram: modtag RS485 adresse */

#define TX_MSGDATA_EXT      0x30    /* telegram: send alle måleværdier */
#define RX_MSGDATA_EXT      0x31    /* telegram: modtag alle måleværdier */
#define RX_SET_MIN_AIN      0x32    /* telegram: indlæs min analoge inggange NB! anvendes her til indlæsning af min tryk   */
#define RX_SET_MAX_AIN      0x33    /* telegram: indlæs max analoge inggange NB! anvendes her til indlæsning af max tryk  */
#define RX_SET_MIN_FLOW0    0x34    /* telegram: set flowoffset - kanal 5 */
#define RX_SET_MIN_FLOW1    0x35    /* telegram: set flowoffset - kanal 6 */
#define RX_SET_MIN_FLOW2    0x36    /* telegram: set flowoffset - kanal 7 */
#define RX_SET_MIN_FLOW3    0x37    /* telegram: set flowoffset - kanal 8 */
//#define TX_MINFLOW          0x38    /* telegram: send flowoffset */
#define RX_MINFLOW          0x39    /* telegram: modtag flowoffset */
//#define TX_MAXFLOW          0x3a    /* telegram: send flowgain */
#define RX_MAXFLOW          0x3b    /* telegram: modtag flowgain */
//#define RX_SETAIN           0x3c    /* telegram: set ain x min eller max */
#define RX_SET_MIN_FLOW4    0x3d    /* telegram: set flowoffset - kanal 5 - alternativ anvendelse: registrer min tryk */
#define RX_SET_MIN_FLOW5    0x3e    /* telegram: set flowoffset - kanal 6 - alternativ anvendelse: registrer max tryk */
#define RX_SET_MIN_FLOW6    0x3f    /* telegram: set flowoffset - kanal 7 - alternativ anvendelse: set ventilyderstilling - min */
#define RX_SET_MIN_FLOW7    0x40    /* telegram: set flowoffset - kanal 8 (PIR)- alternativ anvendelse: set ventilyderstilling - max */

#define RX_SETINP 		0x40	/* telegram: registrer min/max input */

#define RX_TARAMODE 	0x50	/* telegram: modtag taramode */
#define RX_HOLDMODE 	0x51	/* telegram: modtag holdmode */
#define RX_CTLRW 		0x58	/* telegram: modtag styresignal (+ send outputdata) */
#define RX_CTLRET 		0x59	/* telegram: modtag outputdata (svar på modtag styresignal) */


/* Setup.AccessLevel skal være 0 for aktivering af
   kalib. funktioner (kommando 0x81..) via RS485.
-------------------------------------------------------------*/
#define RX_CALTEMP		0x81	/* telegram: modtag temperaturkalibreringsværdi */
#define RX_CALCO2MIN	0x82	/* telegram: modtag CO2-min. kalibreringsværdi */
#define RX_CALCO2MAX	0x83	/* telegram: modtag CO2-max. kalibreringsværdi */
#define RX_CO2COR		0x84	/* telegram: modtag CO2   korrektionsværdi */
#define RX_SETUP		0x85	/* telegram: modtag setupdata */

#define MIN_CMD			TX_ID		/* min command */
#define MAX_CMD			RX_SETUP	/* max command */
#define CAL_START		RX_CALTEMP	/* start kalibreringskomm. */		

/*  Power fail:
------------------------------------------------------*/
#define VDD_9V		9  //292
#define VDD_12V		12 //410
#define VDD_15V		15 //507
#define VDD_20V		20 //690
#define VDD_24V		24 //837


#define POWER_FAIL	VDD_12V

#define BACKUPFUNC_OFF      0
#define BACKUPFUNC_CLOSE    1
#define BACKUPFUNC_OPEN     2



/*---------------------------------------
Globale variable:
-----------------------------------------*/
/* Datastrukturer for datacom. trannsmitter -> PC:
---------------------------------------------------*/
/* Måleværdier:
----------------------------------------------------------------------------*/
//#define TRYKREAL_MIN	500			// 50,0 Pa
//#define TRYKREAL_MAX	3500		// 350,0 Pa
//#define VENTIL_MINAIR	50			// 50 m3 / time
//#define VENTIL_MAXAIR	4000		// 4000 m3 / time
//#define PGM_TYPE        VENTIL_MAXAIR

#define MAX_VENTILDEF   5        // antal ventil/program-typer

#define SW_TRYKREG      0
#define SW_VENTIL2100   1
#define SW_VENTIL4000   2
#define SW_TRYK_MODUL_SENSOR   3
#define SW_TRYK_MODUL_REG    4

typedef struct
  {
  int TrykRealMin;
  int TrykRealMax;
  int VentilMinAir;
  int VentilMaxAir;
  int PgmType;
  int DefRS485Adr;
  int LinTabel;
  } VentilDefType;

const VentilDefType VentilDef[MAX_VENTILDEF] = {
  0, 1000, 0, 0, 0, 90, 0, // ventiltype 0 (tryk)
  500, 3500, 17, 2100, 2100, 100, 1, // ventiltype 1 (2100m3)
  250, 3000, 0, 4000, 4000, 100, 2, // ventiltype 2 (4000m3)
  // De 2 sidste er kun tilføjet for håndtering af default adresse ved typeskift.
  0, 1000, 0, 0, 0, 90, 0, // Tryk modul sensor
  0, 1000, 0, 0, 0, 90, 0 // Tryk modul regulator
};

typedef struct
  {
  int Val0;
  int Val1;
  int Val2;
  int Val3;
  int Val4;
  } PcMsgDataType;

typedef struct
  {
  short int Ain[10];
  short int Aout[4];
  short int Flow[8];
  short int Setup[2];
  short int DIO[2];
  short int Option[4];
  } PcMsgDataExtType;


typedef unsigned char PcCsType;
typedef unsigned char PcLngType;

typedef struct
  {
  unsigned char DstAdr;
  unsigned char SrcAdr;
  unsigned char Cmd;
  PcLngType Lng;
  } PcHdrType; /* comm. data - header */

typedef struct
  {
  PcCsType Cs;
  unsigned char Stop;
  } PcTrlType; /* comm. data - trailer */

typedef struct
  {
  PcHdrType Hdr;
  unsigned char Status;
  PcTrlType Trl;
  } PcRcvAckType; /* comm. buffer for 'Modtag ack' */

typedef struct
  {
  PcHdrType Hdr;
  unsigned char Adresse;
  PcTrlType Trl;
  } PcRcvAdrType; /* comm. buffer for 'Modtag RS485 adresse fra PC */

typedef struct
  {
  PcHdrType Hdr;
  PcMsgDataType MsgData;
  PcTrlType Trl;
  } PcRcvMsgDataType; /* comm. buffer for 'Modtag måleværdier' */

typedef struct
  {
  PcHdrType Hdr;
  PcMsgDataExtType MsgData;
  PcTrlType Trl;
  } PcRcvMsgDataExtType; /* comm. buffer for 'Modtag alle måleværdier' (til og fra PC) */

typedef struct
  {
  PcHdrType Hdr;
  int RegNo;
  int RegData;
  PcTrlType Trl;
  } PcRcvIRegType; /* comm. buffer for 'modtag / send et 16 bit register' (til / fra PC) */

typedef struct
  {
  PcHdrType Hdr;
  int CtlData;
  unsigned char CtlBits; // oprindelig ikke en del af strukturen (se OutType)
  unsigned char OutType; // OutType oprindelig int (16bit)
  //int OutType;
  PcTrlType Trl;
  } PcRcvCtlType; /* comm. buffer for 'modtag styresignal (r/w) fra PC) */

typedef struct
  {
  PcHdrType Hdr;
  int OutData[3];
  PcTrlType Trl;
  } PcRcvCtlRetType; /* comm. buffer for 'returner outputdata'  til PC,  type 3 */

typedef struct
  {
  PcHdrType Hdr;
  int OutData[8];
  PcTrlType Trl;
  } PcRcvCtlRet4Type; /* comm. buffer for 'returner outputdata'  til PC,  type 4 */



/* Ser. comm. buffer:
----------------------------------------------------------------------------------------------*/
#define MAX_COMBUF	70		/* mindst 1 byte større end 'PcRcvSetupType' */

typedef union
  {
  unsigned char IntCom[MAX_COMBUF + 1]; /* com.buffer for seriel com. interruptrutine */

  PcHdrType PcHeader; /* header - adr, cmd. lng */
  PcRcvMsgDataType PcRcvMsgData; /* måledata til PC (svar på 'send måleværdier') */
  PcRcvMsgDataExtType PcRcvMsgDataExt; /* alle måledata til PC (svar på 'send måleværdier') */
  PcRcvIRegType PcRcvIReg; /* send / modtag 16 bit register */
  PcRcvAdrType PcRcvAdr; /* modtag RS485 adresse */
  PcRcvCtlType PcRcvCtl; /* modtag styresignal, send outputdata retur */
  PcRcvCtlRetType PcRcvCtlRet; /* returner outputdata, type 3, til PC (svar på modtag styresignal) */
  PcRcvCtlRet4Type PcRcvCtlRet4; /* returner outputdata, type 4, til PC (svar på modtag styresignal) */
  PcRcvAckType PcRcvAck; /* ack. til PC (svar på data modtaget fra PC) */
  } ComBufType;


ComBufType ComBuf[2];

signed char Tx1Idx = 0;
signed char Tx2Idx = 0;
char TxRdy[2] = {1, 1};
char Tx1Lng = 0;
char Tx2Lng = 0;
signed char Rx1Idx = 0;
signed char Rx2Idx = 0;
char RxRdy[2] = {0, 0};
char RxErr[2] = {0, 0};
char Rx1On = 0;
char Tx1On = 0;
char Rx2On = 0;
char Tx2On = 0;

char LeadingZeroBlank = 1;
char Text[50];

//signed char GenVar1 = 0;
//signed char *GenPtr = &GenVar1;
//float GenFloatVar;
signed char Key = 0; /* aktiveret tast */
signed char Alarm = 0;
signed char AlarmTrykReg = 0;
int Setpunkt;
int SetpunktLin;
int PrevSetpunkt;
int Tryk;
int TrykSkaleret;
int Afvigelse;
char neutralzoneReached = 0;
int TrykNeutral;
int TrykNeutralGrov;
char RegPulsMode = 0;
char RegPulsModePrev = 0;
char RegPuls = 1;
unsigned int RegPulsTid;
unsigned int RegPauseTid;
int Aout;
int Output;
float Rampe = 0;
//int RampeReg;
float CountSample;
char DelayStartet = 0;
int KeyUnlocked = 0;
//char RxDataError = 0;
char DinState;
char PCSetpunktModtaget = 0;
int PCSetpunkt;
int SetpunktExt;
int PCDoorOpen;
char PCEnergyMode = 0;
char OnOffStatus = 0;
int MotorPos, MotorPosScale;
char DoutState;
int AirAmount;
int DsplAirflow;
float GainAirflow;
int OffsetAirflow;
//float GainAirflowReal;
//int OffsetAirflowReal;
float TrykReal;
char PowerFail = 0;
int PrevPgmType;
int AnalogInput;
int PrevAnalogInput;
char FirstRegOff = 1;
int AinDelta = 0;
int AinFirstRegOff = 0;
int VentilInputRel;
int PresNonScale;
int VDDMon = 0;
int ComErrorCode[10];
int SetpunktTabelInput;
int SetpunktTabelOutput;
int MinLuftVedMinInput;
float GainSetpunktInput;

// Ekstra variable til tryk mudul funktionalitet
char ModeJusterRampetid = 0;
char LedOk;

/* Setupdata:
-----------------------------------------------------*/
struct
  {
  int MinSetpunkt;
  int MaxSetpunkt;
  float GainSetpunkt;
  int MinSetpunktVentil;
  int MaxSetpunktVentil;
  float GainSetpunktVentil;
  int MinTryk;
  int MaxTryk;
  float GainTryk;
  int MinVentil;
  int MaxVentil;
  float GainVentil;
  int MinAout;
  int MaxAout;
  float GainAout;
  int Rampetid;
  int Neutralzone;
  int TrykAvg;
  int RegPulsTid;
  int RegPauseTid;
  int RegPol;
  int Rs485Adr;
  int RS485Ctl;
  int TrykScale;
  int DoorOpenMask;
  int PgmType;
  int TrykSetpunkt;
  int DoorDelay;
  int TrykRegDelay;
  int MaxDeltaSetpunktReg;
  char LinFunktion;
  char InternSetpunkt;
  int BackupFunktion;
  int PowerFailLimit;
  int RegOffRelativ;
  int TrykRegOffDelay;
  int AinPol;
  int NeutralVentil;
  int SetpAvg;
  char Rs485DataType;
  int OnSetpunkt;
  int OffSetpunkt;
  int MotorSlip;
  char AoutData; //#38
  int MinInput; // 50
  int MaxInput; // 51
  int MinInputLuft; // 52
  int MaxInputLuft; // 53
  int MinVentilLuft; // 54
  int MaxVentilLuft; // 55   
  int OffsetVentilLuftReal; // 56  Offset
  int RangeVentilLuftReal; // 57  Scale range
  int TrykAvgAout; // 39
  int AirVolAvgFilter; // 58
  int FixedAirFlow;

  long Signature;
  } Setup = {0, 894, 0.87, /* setpunkt */
  0, 894, 0.87, /* setpunkt ventil  */
  2401, 6385, 0.25, /* tryk     */
  100, 900, 0.54, /* ventil   */
  0, 1013, 1.00, /* AOUT - 0..10V    */
  15, /* #15  integrator rampetid: 15 sek. */
  30, /* #17  neutralzone, trykreg: 3,0 % */
  4, /* #18  trykmidling: 0,4 sek. */
  5, /* #13  reg. pulstid:   50 msek. */
  10, /* #14  reg. pausetid: 1000 msek. */
  1, /* #16  reg. polaritet: positiv */
  DEF_RSADR, // #10  RS485 adresse: 100
  0, // #20  ikke RS485 styring -> analog input
  1000, // #21  trykskalering 1000 -> 1,000 gg.
  0x00ff, // #22  dørkontaktmaske.
  2, // #60  program type 2 (ventil 4000m3)
  50, // #23  tryksetpunkt: 5 Pascal
  5, // #26  dørkontaktforsinkelse: 5 sek.
  5, // #25  forsinkelse af regulatorindkobling efter setpunktændring: 5 sek.
  25, // #27  ændring af setpunktsignal (indenfor 1 sek) for udkobling af regulator 2,5 %
  0, // #24  Lineariseringsfunktion (ny anvendelse): 0 -> ingen linearisering
  0, // #12  Externt/ internt setpunkt: 0 -> ekstern setpunkt
  BACKUPFUNC_OFF, // #28  batteri back-up funktion: ikke aktiv
  VDD_20V, // #29  powerfail limit: (20V) 
  0, // #19  normal udkobling af regulator (ikke relativ))
  5, // #30  Regulator udkoblingsforsinkelse:  5 sek.
  1, // #31  Spring (ain) polaritet 0..1   (1 inverteret)
  10, // #32  neutralzone, ventilstyring: 1,0 % */
  1, // #33  Setpunktmidling: 1 (ingen midling))
  0, // #34  Rs485 datatype: 0 ventilsetpunkt
  1000, // #35  Ventilsetpunkt for ON (i ON/OFF mode): 1000
  0, // #36  Ventilsetpunkt for OFF (i ON/OFF mode): 0
  3, // #37  Motorslip: 3 (/1023)
  0, // #38  Aoutdata:  0 = Luftmængde/Tryk (standard/trykreg.), 1 = Motorpos.
  0, // #50  Min. input i V:  0,00 V (svarende til min. luftmængde)
  1000, // #51  Max. input i V:  10,00 V (svarende til max. luftmængde)
  0, // #52  Min. luftmængde i m3:  0 m3
  2000, // #53  Max. luftmængde i m3:  2000 m3
  0, // #54  Min. luftmængde for ventil (helt lukket): 0 m3
  2000, // #55  Max. luftmængde for ventil (helt åbent): 2000 m3
  0, // #56  Min. (faktisk) luftmængde for ventil (helt lukket): 0 m3
  2000, // #57  Max. (faktisk) luftmængde for ventil (helt åbent): 2000 m3
  5, // #39  trykmidling Aout: 0,5 sek.   
  20, // #58  trykmidling luftmængde: 2 sek.  
  0, // #59  FixedAirFlow this value will be set from pc tool to indicate a flow


  EEP_SIGNATURE};

/*  dørkontaktindgange (bitpos.) i DoorOpenMask (via register 22):
---------------------------------------------------------------------------------------*/
#define DOOROPEN_DS10_BIT		0x0001	// dørkontaktindgang # 1	X2/31	decimalværdi	1
#define DOOROPEN_DS11_BIT		0x0002	// dørkontaktindgang # 2	X2/32	decimalværdi	2
#define DOOROPEN_DS12_BIT		0x0004	// dørkontaktindgang # 3	X2/33	decimalværdi	4
#define DOOROPEN_DS13_BIT		0x0008	// dørkontaktindgang # 4	X2/34	decimalværdi	8
#define DOOROPEN_PE10_BIT		0x0010	// dørkontaktindgang # 5	X2/35	decimalværdi	16



/*----------------------------------------------------------------
Timer 1 interruptrutine.

Anvendelse af timere:
  Timer 0:  (+int. 4 msek.)     generelle timere
  Timer 1:  (+int. 1 msek..~)   motorhastighed - PWM modulation.
  Timer 2:  (-int. 250 usek)    analog output - PWM.
----------------------------------------------------------------*/
#define PULS            1000   	/* Pulstid : 1 msek. */
#define MAX_TIMER		15			/* antal timerregistre */
#define TIMERTICK		4	

unsigned int Timer[MAX_TIMER] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}; /* generelle timere  */

char T1CntHPuls, T1CntLPuls;
char T1CntHPause, T1CntLPause;
char TimerOwf = 0;
unsigned char Rx1Data;
unsigned char Rx1Parity;
unsigned char Rx2Data;
unsigned char Rx2Parity;
unsigned char PulsPeriode = 1;

#define FREQ_CNT1   25   /* blinkperiode 25 * 4msek: 100msek */
#define FREQ_CNT2   50   /* blinkperiode 50 * 4msek: 200msek */
char LedFrq1 = 0, LedFrq2 = 0;
signed char LedFrq1Cnt = 0, LedFrq2Cnt = 0;
char Led1 = 0; /* LED comm. reg. */

void interrupt TimerInt(void)
{
  if (RC1IF AND Rx1On)
  { // Uart receiver int.
    Rx1Parity = RX9D1;
    Rx1Data = RC1REG;
    RxErr[0] = 0;
    if (FERR1 OR OERR1) RxErr[0] = 1;
    Timer[0] = (long) (RXTIMEOUT / TIMERTICK);
    if (Rx1Parity AND !RxErr[0])
    { /* bit 9 = 1 -> adresse */
      if (!ADDEN1)
        ADDEN1 = 1; /* afvent ny adresse hvis adr. bit fejlagtigt er sat !! */
      else if ((Rx1Data == Setup.Rs485Adr) OR(Rx1Data == TEST_ADR) /* OR (Rx1Data == BROADCAST_ADR)*/)
      {
        ComBuf[0].IntCom[0] = Rx1Data;
        Rx1Idx = 1;
        ADDEN1 = 0; /* adresse ok -> enable int. for data */
      }
    }
    else
    { /* bit 9 = 0 -> data */
      if ((Rx1Idx < MAX_COMBUF) AND(Rx1Idx >= 0) AND !RxErr[0])
      {
        ComBuf[0].IntCom[Rx1Idx++] = Rx1Data;
        if (Rx1Idx >= (signed char) sizeof (PcHdrType)) /* header er indlæst */
        {
          if (Rx1Idx >= ComBuf[0].PcHeader.Lng)
          {
            RxRdy[0] = 1; /* hele telegrammet er indlæst */
            ADDEN1 = 1; /* modtag kun adresse */
          }
        }
      }
      else
      {
        RxErr[0] = 1;
        Rx1Idx = 0;
        ADDEN1 = 1; /* defekt telegram - afvent ny adresse */
      }
    }
    if (RxRdy[0] OR RxErr[0])
    {
      RC1IE = 0; /* disable rx int. */
      Rx1On = 0;
    }
    if (RxErr[0])
    {
      CREN1 = 0;
      CREN1 = 1; /* clear OERR-bit */
    }
  }

  if (RC2IF AND Rx2On)
  { // Uart receiver int.
    Rx2Parity = RX9D2;
    Rx2Data = RC2REG;
    RxErr[1] = 0;
    /*if (FERR OR OERR )  RxErr = 1;*/
    Timer[0] = (long) (RXTIMEOUT / TIMERTICK);
    if (Rx2Parity AND !RxErr[1])
    { /* bit 9 = 1 -> adresse */
      if (!ADDEN2)
        ADDEN2 = 1; /* afvent ny adresse hvis adr. bit fejlagtigt er sat !! */
      else if ((Rx2Data == Setup.Rs485Adr) OR(Rx2Data == TEST_ADR) /* OR (Rx2Data == BROADCAST_ADR)*/)
      {
        ComBuf[1].IntCom[0] = Rx2Data;
        Rx2Idx = 1;
        ADDEN2 = 0; /* adresse ok -> enable int. for data */
      }
    }
    else
    { /* bit 9 = 0 -> data */
      if ((Rx2Idx < MAX_COMBUF) AND(Rx2Idx >= 0) AND !RxErr[1])
      {
        ComBuf[1].IntCom[Rx2Idx++] = Rx2Data;
        if (Rx2Idx >= (signed char) sizeof (PcHdrType)) /* header er indlæst */
        {
          if (Rx2Idx >= ComBuf[1].PcHeader.Lng)
          {
            RxRdy[1] = 1; /* hele telegrammet er indlæst */
            ADDEN2 = 1; /* modtag kun adresse */
          }
        }
      }
      else
      {
        RxErr[1] = 1;
      }
    }
    if (RxRdy[1] OR RxErr[1])
    {
      RC2IE = 0; /* disable rx int. */
      Rx2On = 0;
    }
    if (RxErr[1])
    {
      CREN2 = 0;
      CREN2 = 1; /* clear OERR-bit */
    }
  }

  if (TX1IF AND Tx1On)
  { // Uart1 transmitter int.
    if (Tx1Idx < Tx1Lng)
    {
      if (Tx1Idx == 0)
        TX9D1 = 1; /* adresse -> bit 9 = 1 */
      else
        TX9D1 = 0; /* data -> bit 9 = 0 */
      TX1REG = ComBuf[0].IntCom[Tx1Idx++]; /* load data */
    }
    else
    {
      TxRdy[0] = 1;
      TX1IE = 0; /* disable Tx int. */
      Tx1On = 0;
    }
  }

  if (TX2IF AND Tx2On)
  { // Uart2 transmitter int.
    if (Tx2Idx < Tx2Lng)
    {
      if (Tx2Idx == 0)
        TX9D2 = 1; /* adresse -> bit 9 = 1 */
      else
        TX9D2 = 0; /* data -> bit 9 = 0 */
      TX2REG = ComBuf[1].IntCom[Tx2Idx++]; /* load data */
    }
    else
    {
      TxRdy[1] = 1;
      TX2IE = 0; /* disable Tx int. */
      Tx2On = 0;
    }
  }

  if (TMR1IF)
  { // Timer 1 timeout
    TMR1ON = 0;
    if (PulsPeriode)
    {
      TMR1H = T1CntHPuls;
      TMR1L = T1CntLPuls;
      DOUT_H_DIS = 1;
    }
    else
    {
      TMR1H = T1CntHPause;
      TMR1L = T1CntLPause;
      DOUT_H_DIS = 0;
    }
    TMR1ON = 1;
    PulsPeriode = !PulsPeriode;
    TMR1IF = 0; // clear interruptflag.
  }

  if (T0IF)
  { // Timer 0 timeout
    T0IF = 0;

    if (Timer[0] > 0)
      Timer[0]--;
    if (Timer[0] == 0)
    {
      Rx1Idx = 0; /* genstart datamodtagelse */
      Rx2Idx = 0;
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
    if (Timer[13] > 0)
      Timer[13]--;
    if (Timer[14] > 0)
      Timer[14]--;

    /*----------------------------------------
    LED blinkfunktioner:
    -----------------------------------------*/
    if (--LedFrq1Cnt <= 0)
    {
      LedFrq1Cnt = FREQ_CNT1;
      LedFrq1 = !LedFrq1;
    }
    if (--LedFrq2Cnt <= 0)
    {
      LedFrq2Cnt = FREQ_CNT2;
      LedFrq2 = !LedFrq2;
    }

    switch (Led1)
      {
    case LED_OFF:
      DOUT_LED_PGM = 0;
      break;
    case LED_ON:
      DOUT_LED_PGM = 1;
      break;
    case LED_FRQ1:
      if (LedFrq1)
        DOUT_LED_PGM = 1;
      else DOUT_LED_PGM = 0;
      break;
    case LED_FRQ2:
      if (LedFrq2)
        DOUT_LED_PGM = 1;
      else DOUT_LED_PGM = 0;
      break;
    default:;
      }

  }

}

/*-------------------------------------------
Trig watchdog timer:
--------------------------------------------*/
void TrigWatchDog(void)
{
#asm
  CLRWDT;
#endasm
}




/************************************************
Funktioner for motorstyring.
 ************************************************/

/*----------------------------------------------------------------------
Check og reset evt. overloadkredsløb:
-----------------------------------------------------------------------*/
void ResetOverload(void)
{
  if (DIN_OVLD == 0)
  { // overload
    DIN_OVLD = 0; // output latch = 0
    DIN_OVLD_DIR = 0; // dir = output, output = 0
    DIN_OVLD_DIR = 0; // pulsforlænger
    DIN_OVLD_DIR = 0;
    DIN_OVLD_DIR = 1; // dir = input
  }
}


/*----------------------------------------------
Udregning af pausetid for den specificerede
hastighed, samt styring af motoromløbs-
retning.
Hastighed: 10..100 -> 10..100% hastighed.
Mode: 0,1,2 -> stop, frem, bak.
-----------------------------------------------*/
#define MODE_STOP   0
#define MODE_FREM   1
#define MODE_BAK    2

unsigned int Pause;
char CntH, CntL;


void Motor(char Mode, int Hastighed);

void Motor(char Mode, int Hastighed)
{
  static char PrevMode = 0;


  if ((Mode == MODE_FREM) OR(Mode == MODE_STOP))
  { /* retning frem */
    if (Hastighed < MIN_HAST_F)
      Hastighed = MIN_HAST_F;
    else if (Hastighed > MAX_HAST_F)
      Hastighed = MAX_HAST_F;
  }
  else
  { /* retning tilbage */
    if (Hastighed < MIN_HAST_B)
      Hastighed = MIN_HAST_B;
    else if (Hastighed > MAX_HAST_B)
      Hastighed = MAX_HAST_B;
  }

  Pause = ((100L * PULS) / Hastighed) - PULS;
  if (Pause < 10)
    Pause = 0;
  CntH = (char) ((65535L - Pause) / 256);
  CntL = (char) ((65535L - Pause) % 256);

  TrigWatchDog();
  switch (Mode)
    {
  case MODE_STOP:
    TMR1ON = 0;
    TMR1IE = 0; /* stop timer 1, dis. int. */
    if (Mode != PrevMode)
    { /* ny mode ! */
      DOUT_H_DIS = 0; // undgå gennemtænding 
      DOUT_H_LFT = 1;
      DOUT_H_RGHT = 1;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      DOUT_H_DIS = MODE_STOP_EN; /* evt. enable motordriver -> motor bremset */
    }
    break;
  case MODE_FREM:
    TMR1ON = 0;
    TMR1IE = 0; /* stop timer 1, dis. int. */
    if (Mode != PrevMode)
    { /* ny mode ! */
      DOUT_H_DIS = 0; /* disable motordriver */
      DOUT_H_LFT = 0;
      DOUT_H_RGHT = 0;
      DOUT_H_LFT = 1;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      DOUT_H_DIS = 1; /* enable motordriver */
    }
    if (Pause)
    { // PWM mode
      T1CntHPause = CntH;
      T1CntLPause = CntL;
      TMR1IE = 1; /* enable int. og start timer */
      TMR1ON = 1;
    }
    else
    { // 100% on -> ikke PWM mode
      //DOUT_H_DIS = 0;		// undgå gennemtænding - skal ændres !!!!!!!!!!
      DOUT_H_LFT = 1; /* max hastighed */
      DOUT_H_RGHT = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      DOUT_H_DIS = 1; /* enable motordriver */
    }
    break;
  case MODE_BAK:
    TMR1ON = 0;
    TMR1IE = 0; /* stop timer 1, dis. int. */
    if (Mode != PrevMode)
    { /* ny mode ! */
      DOUT_H_DIS = 0; /* disable motordriver */
      DOUT_H_LFT = 0;
      DOUT_H_RGHT = 0;
      DOUT_H_RGHT = 1;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      DOUT_H_DIS = 1; /* enable motordriver */
    }
    if (Pause)
    {
      T1CntHPause = CntH;
      T1CntLPause = CntL;
      TMR1IE = 1; /* enable int. og start timer */
      TMR1ON = 1;
    }
    else
    {
      //DOUT_H_DIS = 0;		// undgå gennemtænding - skal ændres !!!!!!!!!!
      DOUT_H_LFT = 0; /* max hastighed */
      DOUT_H_RGHT = 1;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      //DOUT_H_DIS = 0;
      DOUT_H_DIS = 1; /* enable motordriver */
    }
    break;
  default:;
    }
  PrevMode = Mode;
}



/************************************************
Slut funktioner for motorstyring.
 ************************************************/






/********************************************
Funktioner mv. for generelle timere:
 *********************************************/


/*---------------------------------------------
Init. af timer.
(Timer tick = 4 msek. -> max timeout 4 msek. * 65000: 260 sek./ ca. 4 min.  )

No:   timer nr.
Tid:  tid i msek.
----------------------------------------------*/
void InitTimer(char No, long Tid);

void InitTimer(char No, long Tid)
{
  Timer[No] = (unsigned int) ((float) Tid / TIMERTICK + 0.5);
  if (Timer[No] == 0)
    Timer[No] = 1;
}


/*------------------------------------------
Check af timerudløb.

No:   timer.
-------------------------------------------*/
char Timeout(char No);

char Timeout(char No)
{
  return (Timer[No] == 0) ? TRUE : FALSE;
}


/***********************************************
Slut funktioner for generelle timere.
 ***********************************************/

/*----------------------------------------------
 * Indlæsning af tactsw. (Key 1..4):
 -----------------------------------------------*/
unsigned char GetKey(void)
{
  unsigned char Key = 0;

  if (!DIN_KEY_PGM)
    Key |= KEY_PGM;
  if (!DIN_KEY_MAX)
    Key |= KEY_MAX;
  if (!DIN_KEY_UP)
    Key |= KEY_UP;
  if (!DIN_KEY_DN)
    Key |= KEY_DN;

  return Key;
}



/*--------------------------------------
Returnerer værdi for aktiveret og 
afprellet tast:
---------------------------------------*/
signed char KeyDetect = 0;
signed char LastKey = 0;
signed char PrelCount = 0;

signed char KeyActive(void)
{
  signed char IntKey;
  signed char ReturnKey = 0;

  IntKey = GetKey();

  if (IntKey == LastKey)
  {
    if (++PrelCount > 5)
    { // afprelning ok
      if (!KeyDetect)
      {
        ReturnKey = LastKey;
        KeyDetect = 1;
        InitTimer(TIMER_REPEAT, REPEAT_DELAY);
        if (KeyUnlocked)
          InitTimer(TIMER_SETUPTIMEOUT, SETUP_TIMEOUT);
      }
      if (Timeout(TIMER_REPEAT))
      {
        ReturnKey = LastKey;
        InitTimer(TIMER_REPEAT, REPEAT_TICK);
      }
      PrelCount = 0;
    }
  }
  else
  { // init afprelning
    LastKey = IntKey;
    PrelCount = 0;
    KeyDetect = 0;
    InitTimer(TIMER_REPEAT, REPEAT_DELAY);
  }

  return ReturnKey;
}

/*------------------------------------------------------------------
Tænd / sluk lysdiode:

#define LED_OFF     0   // LED slukket
#define LED_ON      1   // LED med konstant lys
#define LED_FRQ1    2   // LED med blinkfrekvs 1 - hurtig
#define LED_FRQ2    3   // LED med blinkfrekvs 2 - langsom

Kun LED_PGM kan blinke.
--------------------------------------------------------------------*/
void SetLed(signed char LedNo, char On)
{
  if (LedNo == LED_PGM)
    Led1 = On;
  else DOUT_LED_OK = On;
}

/*-------------------------------------------------------
 kodelås for setup keys (PGM..).
 aktiveringsrækkefølge for at låse op:
          PGM, UP, PGM, DN
 Keycode: 0    1   2    3
---------------------------------------------------------*/
void CheckKeyCode(void)
{
  static char KeyCode = 0;

  if (KeyUnlocked)
  {
    SetLed(LED_PGM, 1);
    if (Timeout(TIMER_SETUPTIMEOUT))
    {
      KeyUnlocked = 0;
      KeyCode = 0;
      SetLed(LED_PGM, 0);
    }
  }
  else
  {
    SetLed(LED_PGM, 0);
    if (Key)
    {
      switch (Key)
        {
      case KEY_PGM:
        if ((KeyCode == 0) OR(KeyCode == 2))
          KeyCode++;
        else KeyCode = 0;
        break;
      case KEY_UP:
        if (KeyCode == 1)
          KeyCode++;
        else KeyCode = 0;
        break;
      case KEY_DN:
        if (KeyCode == 3)
        {
          KeyUnlocked = 1;
          KeyCode = 0;
          InitTimer(TIMER_SETUPTIMEOUT, SETUP_TIMEOUT);
        }
        else KeyCode = 0;
        break;
      default:
        KeyCode = 0;
        break;
        }
    }
  }
}

/*-------------------------------------------------------
Init Analog outp. (PWM):
-------------------------------------------------------*/
void InitAout(void)
{
  TMR2IE = 0; // disable Timer 2 int. 
  T2CON = 0x00; // post- og prescale = 1:1, timer 2 OFF 
  PR2 = 0xff; // PWM frekv. (4MHZ xtal) 3,9KHz 
  CCP1CON = 0X0C; // PWM mode (CCP1)  
  TRISC2 = 0; // CCP1-pin = output  
  TMR2ON = 1; // start timer 2  
}

/*-------------------------------------------------------
Set Analog outp. (PWM):
-------------------------------------------------------*/
void SetAout(int Val)
{
  char Msb;
  char Lsb;

  Val = MAX_AOUT - Val;
  if (Val < 0)
    Val = 0;
  if (Val > MAX_AOUT)
    Val = MAX_AOUT;
  Lsb = (char) (Val & 0x0003);
  Lsb = (Lsb << 4) & 0x30;
  Val = Val >> 2;
  Msb = (char) (Val & 0x00ff);

  TMR2IF = 0;
  while (!TMR2IF); // sync. load
  CCPR1L = Msb;
  CCP1CON &= 0xcf;
  CCP1CON |= Lsb;
}

/*-----------------------------------------------------------
Henter 14 bit kompenseret tryk fra SM9541.
-----------------------------------------------------------*/
#define SM9541_ADR	0x28	// adr.: 40 (0x28).

int GetSM9541Tryk(void)
{
  int SM9541Tryk = 0;

  SSP1CON2bits.SEN = 1;
  while (SSP1CON2bits.SEN); // afvent START fase afsluttet og send derefter control byte incl. adr. bits 8..10

  SSP1BUF = (unsigned char) ((SM9541_ADR << 1) | 0x01); // RD
  while (SSP1STATbits.BF); // afvent control byte afsendt og check derefter ACK.

  while (SSP1CON2bits.ACKSTAT); // afvent ACK = 0
  SSP1CON2bits.RCEN = 1;

  while (!SSP1STATbits.BF); // afvent databyte 1 modtaget
  SM9541Tryk = (int) SSP1BUF; // tryk bit 8..13 + 2 status bit

  SSP1CON2bits.ACKDT = 0; // ACK
  SSP1CON2bits.ACKEN = 1;
  SM9541Tryk = SM9541Tryk BITAND 0x003f;
  SM9541Tryk = SM9541Tryk << 8;

  while (SSP1CON2bits.ACKEN); // afvent ACK fase afsluttet
  SSP1CON2bits.RCEN = 1;
  while (!SSP1STATbits.BF); // afvent databyte 2 modtaget
  SM9541Tryk = SM9541Tryk + (int) SSP1BUF; // tryk bit 0..7   

  SSP1CON2bits.ACKDT = 1; // NACK -> afslut datatransm.
  SSP1CON2bits.ACKEN = 1;
  while (SSP1CON2bits.ACKEN); // afvent ACK fase afsluttet
  SSP1CON2bits.PEN = 1; // STOP

  return SM9541Tryk;
}

/*-----------------------------------------------------------
Konvertering og læsning af A/D resultat fra valgt kanal.

retur:   Data fra valgt kanal.
-----------------------------------------------------------*/
#define ADCON0_INIT		0x01	/* A/D conv. on */
#define ADCON1_INIT		0x04	/* AD ref+ = VREF+ input, AD ref- = VSS */
#define ADCON2_INIT		0xa4	/* right just. ACQT = 8 TAD,  ADCS = FOSC/4 */

//#define AIN_TRYK	0	/* indgang for trykmåling */
#define AIN_FB		1	/* indgang for ventilpotentiometer */
#define AIN_SETP	4	/* indgang for setpunkt */
#define AIN_TEMP	2	/* indgang for temperaturmåling */
#define AIN_VDD		0	/* VDD monitorering */

int GetAin(unsigned char Kanal)
{
  unsigned char AdMux;
  char Delay;
  int Data;

  ADCON1 = ADCON1_INIT;
  AdMux = Kanal << 2;
  ADCON0 = (ADCON0_INIT | AdMux);
  ADIE = 0;
  for (Delay = 0; Delay < 100; Delay++)
    ADIE = 0; /* acq. time, min 40 usek. (er ca. 1 msek.) */
  GO_nDONE = 1; /* start A/D conv. */
  while (GO_nDONE); /* afvent A/D conv. afsluttet */
  Data = ADRESH; /* læs resultat */
  Data = Data << 8;
  Data += ADRESL;
  return Data;
}




/*-----------------------------------------
Init. af midling.
------------------------------------------*/
#define AVG_NBR		250				/* antal målinger der midles - 25msek x 250 = 6,25 sek */
/*#define AVG_WIN		AIO_FS / 100*/ /* vindue for anvendelse af ny middelværdi - 1 % */
#define AVG_WIN		0

int UsedAvg = 0;
float NewAvg = 0;
int AvgNbr = 500; /* antal målinger der midles - 500 x 10 msek. = 5 sek. */

void InitAvg(int InitData);

void InitAvg(int InitData)
{
  UsedAvg = InitData;
  NewAvg = InitData;
}


/*---------------------------------------------------------------------
Midling af analog værdi.
-----------------------------------------------------------------------*/
int NewAvgInt;

int Avg(int InData, char Win);

int Avg(int InData, char Win)
{

  /* Udregn ny middelværdi.
  --------------------------------------*/
  NewAvg += ((float) InData - NewAvg) / (float) AvgNbr;
  NewAvgInt = (int) (NewAvg/* + 0.5*/);

  /* Hvis forskellen mellem ny midlet værdi og
  sidst anvendte midlet værdi er større end vindue -
  gemmes ny middelværdi:
  ---------------------------------------------------*/
  if (Win)
  {
    if (((NewAvgInt - UsedAvg) >= AVG_WIN) OR((UsedAvg - NewAvgInt) >= AVG_WIN))
      UsedAvg = (int) (NewAvg + 0.5);
  }
  else UsedAvg = (int) (NewAvg + 0.5);

  return UsedAvg;
}

/*---------------------------------------------------------------------
Midling af analog output.
-----------------------------------------------------------------------*/
int UsedAvgAout = 0;
float NewAvgAout = 0;
int AvgNbrAout = 500; /* antal målinger der midles - 500 x 10 msek. = 5 sek. */

void InitAvgAout(int InitData);

void InitAvgAout(int InitData)
{
  UsedAvgAout = InitData;
  NewAvgAout = InitData;
}

int NewAvgIntAout;

int AvgAout(int InData, char Win);

int AvgAout(int InData, char Win)
{

  /* Udregn ny middelværdi.
  --------------------------------------*/
  NewAvgAout += ((float) InData - NewAvgAout) / (float) AvgNbrAout;
  NewAvgIntAout = (int) (NewAvgAout/* + 0.5*/);

  /* Hvis forskellen mellem ny midlet værdi og
  sidst anvendte midlet værdi er større end vindue -
  gemmes ny middelværdi:
  ---------------------------------------------------*/
  if (Win)
  {
    if (((NewAvgIntAout - UsedAvgAout) >= AVG_WIN) OR((UsedAvgAout - NewAvgIntAout) >= AVG_WIN))
      UsedAvgAout = (int) (NewAvgAout/* + 0.5*/);
  }
  else UsedAvgAout = (int) (NewAvgAout/* + 0.5*/);

  return UsedAvgAout;
}

/*---------------------------------------------------------------------
Midling af Luftmængde.
-----------------------------------------------------------------------*/
int UsedAvgAirVol = 0;
float NewAvgAirVol = 0;
int AvgNbrAirVol = 500; /* antal målinger der midles - 500 x 10 msek. = 5 sek. */

void InitAvgAirVol(int InitData);

void InitAvgAirVol(int InitData)
{
  UsedAvgAirVol = InitData;
  NewAvgAirVol = InitData;
}

int NewAvgIntAirVol;

int AvgAirVol(int InData, char Win);

int AvgAirVol(int InData, char Win)
{

  /* Udregn ny middelværdi.
  --------------------------------------*/
  NewAvgAirVol += ((float) InData - NewAvgAirVol) / (float) AvgNbrAirVol;
  NewAvgIntAirVol = (int) (NewAvgAirVol/* + 0.5*/);

  /* Hvis forskellen mellem ny midlet værdi og
  sidst anvendte midlet værdi er større end vindue -
  gemmes ny middelværdi:
  ---------------------------------------------------*/
  if (Win)
  {
    if (((NewAvgIntAirVol - UsedAvgAirVol) >= AVG_WIN) OR((UsedAvgAirVol - NewAvgIntAirVol) >= AVG_WIN))
      UsedAvgAirVol = (int) (NewAvgAirVol/* + 0.5*/);
  }
  else UsedAvgAirVol = (int) (NewAvgAirVol/* + 0.5*/);

  return UsedAvgAirVol;
}

/*---------------------------------------------------------------------
Midling af setpunkt - inputdata.
-----------------------------------------------------------------------*/
float SetpVal;
float PCSetpVal;


void InitAvgSetp(int InitData);

void InitAvgSetp(int InitData)
{
  SetpVal = (float) InitData;
}

int AvgSetp(int InData);

int AvgSetp(int InData)
{
  int Delta;
  int AvgNbr;

  Delta = InData - (int) SetpVal;
  AvgNbr = Setup.SetpAvg;
  //  	if (Delta >= 0)
  //  	    AvgNbr = AVG_SETP_UP;
  //  	else AvgNbr = AVG_SETP_DN;

  SetpVal += (float) Delta / (float) AvgNbr;
  return (int) (SetpVal + 0.5);
}

void InitAvgPCSetp(int InitData)
{
  PCSetpVal = (float) InitData;
}

// Filter for setpoint comming from Sumboks or reg #0
int PCAvgSetp(int InData)
{
  int Delta;
  int AvgNbr;

  Delta = InData - (int) PCSetpVal;
  AvgNbr = Setup.SetpAvg;
  
  PCSetpVal += (float) Delta / (float) AvgNbr;
  return (int) (PCSetpVal + 0.5);
}

/*---------------------------------------------------------------------
Midling af VDD mon. - inputdata.
-----------------------------------------------------------------------*/
#define AVG_VDDMON_UP   10
#define AVG_VDDMON_DN   10

float VddMonVal;


void InitAvgVddMon(int InitData);

void InitAvgVddMon(int InitData)
{
  VddMonVal = (float) InitData;
}

int AvgVddMon(int InData);

int AvgVddMon(int InData)
{
  int Delta;
  int AvgNbr;

  Delta = InData - (int) VddMonVal;
  if (Delta >= 0)
    AvgNbr = AVG_VDDMON_UP;
  else AvgNbr = AVG_VDDMON_DN;

  VddMonVal += (float) Delta / (float) AvgNbr;
  return (int) (VddMonVal + 0.5);
}


/*----------------------------------------------
Lin. tabel for ventilpotm. og
korrektion for tryk.
4000m3 ventiltabel
----------------------------------------------*/
#define VENTIL_SEGM     22	/* antal indgangsværdier - Y  i ventiltabel */
#define MAX_TRYKSEGM    12  /*7*/       /* antal indgangsværdier - X  i ventiltabel */
#define TRYK_STEP	    93  /*171*/     /* AIO_FS / (MAX_TRYKSEGM-1) antal count imellem tryktabeller */

typedef const struct
  {
  int Input; /* indgangsværdi - X */
  int Output[MAX_TRYKSEGM]; /* udgangsværdier  - Y */
  } VentilSegmType;

VentilSegmType *VentilTabelPtr;


/* Trykkor.tabel (4000m3) ventil):
----------------------------------------------------*/
const VentilSegmType VentilTabel_2[VENTIL_SEGM] ={

  /* ventilposition:
     Input - Y : setpunkt X : tryk.
     Output (tabelværdier) : ventilpos.
     (min. inputdel Y altid 0, max inputdel Y altid 1023)
  -----------------------------------------------------------
                 SETP      setp.    50PA 100PA 150PA 200PA 250PA 300PA 350PA
                 SETP      setp.    25PA  50PA  75PA 100PA 125PA 150PA 175PA 200PA 225PA 250PA 275PA 300PA  
               ------    -------  ----- ----- ----- ----- -----  ----- ----- ----- ----- ----- ----- -----    */
  /*  0,    0m3 */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  /*  1,   50m3 */ 25, 150, 139, 123, 116, 112, 107, 104, 101, 98, 94, 91, 88,
  /*  2,  100m3 */ 51, 300, 277, 245, 232, 224, 215, 208, 202, 196, 188, 182, 176,
  /*  3,  200m3 */ 102, 450, 395, 361, 341, 320, 302, 292, 280, 272, 262, 254, 245,
  /*  4,  300m3 */ 153, 550, 480, 431, 405, 385, 369, 355, 345, 335, 325, 315, 305,
  /*  5,  400m3 */ 205, 620, 539, 491, 461, 424, 412, 398, 388, 378, 368, 358, 348,
  /*  6,  500m3 */ 256, 680, 597, 533, 507, 487, 462, 445, 428, 414, 405, 397, 387,
  /*  7,  600m3 */ 307, 725, 651, 594, 547, 524, 507, 493, 480, 466, 449, 439, 430,
  /*  8,  700m3 */ 358, 750, 680, 627, 592, 559, 535, 517, 505, 494, 483, 472, 463,
  /*  9,  800m3 */ 409, 770, 715, 660, 630, 599, 573, 548, 532, 522, 510, 502, 490,
  /* 10,  900m3 */ 460, 790, 735, 693, 659, 630, 608, 588, 567, 550, 537, 528, 512,
  /* 11, 1000m3 */ 511, 790, 755, 711, 682, 657, 632, 612, 595, 580, 565, 547, 535,
  /* 12, 1100m3 */ 563, 790, 767, 728, 703, 676, 654, 633, 618, 600, 584, 572, 562,
  /* 13, 1200m3 */ 613, 790, 790, 750, 725, 700, 682, 663, 647, 628, 615, 600, 595,
  /* 14, 1300m3 */ 665, 790, 805, 766, 737, 718, 695, 675, 662, 647, 630, 620, 607,
  /* 15, 1400m3 */ 716, 790, 810, 778, 755, 739, 711, 693, 682, 668, 663, 650, 632,
  /* 16, 1500m3 */ 767, 790, 830, 788, 773, 745, 727, 711, 700, 688, 676, 664, 652,
  /* 17, 1600m3 */ 818, 790, 850, 816, 781, 755, 737, 720, 712, 695, 686, 677, 667,
  /* 18, 1700m3 */ 870, 790, 870, 822, 797, 769, 752, 748, 722, 705, 696, 686, 675,
  /* 19, 1800m3 */ 921, 790, 890, 834, 809, 783, 763, 756, 732, 716, 707, 696, 684,
  /* 20, 1900m3 */ 972, 790, 910, 846, 821, 797, 774, 764, 742, 727, 720, 708, 693,
  /* 21, 2000m3 */ 1023, 790, 910, 858, 833, 810, 785, 773, 752, 738, 729, 716, 702};


/*      SETP      setp.    50PA 100PA 150PA 200PA 250PA 300PA 350PA
   ------    -------  ----- ----- ----- ----- -----  ----- ------  */
//*  0,   50m3 */     0,      0,    0,    0,    0,    0,    0,    0,
//*  1,  100m3 */    13,     80,   50,   20,    6,    0,    0,    0,
//*  2,  200m3 */    39,    220,  150,  124,  105,   95,   80,   70,
//*  3,  400m3 */    91,    355,  285,  240,  220,  195,  175,  150,
//*  4,  600m3 */   142,    460,  370,  330,  300,  270,  265,  240,
//*  5,  800m3 */   194,    500,  440,  385,  350,  325,  300,  275,
//*  6, 1000m3 */   246,    550,  495,  440,  400,  375,  350,  325,
//*  7, 1200m3 */   298,    600,  530,  476,  430,  415,  390,  365,
//*  8, 1400m3 */   350,    650,  565,  512,  465,  449,  424,  399,
//*  9, 1600m3 */   401,    700,  600,  548,  500,  483,  458,  433,
//* 10, 1800m3 */   453,    750,  635,  584,  535,  517,  492,  467,
//* 11, 2000m3 */   505,    800,  670,  620,  570,  550,  525,  500,
//* 12, 2200m3 */   557,    815,  690,  640,  600,  570,  545,  520,
//* 13, 2400m3 */   609,    830,  710,  660,  630,  590,  565,  540,
//* 14, 2600m3 */   660,    845,  730,  680,  660,  610,  585,  560,
//* 15, 2800m3 */   712,    860,  750,  700,  680,  630,  605,  580,
//* 16, 3000m3 */   764,    875,  770,  720,  700,  650,  625,  600,   
//* 17, 3200m3 */   816,    890,  790,  740,  720,  670,  645,  620,
//* 18, 3400m3 */   868,    905,  810,  760,  740,  690,  665,  640,
//* 19, 3600m3 */   919,    920,  830,  780,  760,  710,  680,  655,
//* 20, 3800m3 */   971,    935,  850,  800,  780,  730,  705,  680,
//* 21, 4000m3 */  1023,    950,  870,  820,  800,  750,  725,  690 




/*----------------------------------------------
Lin. tabel for ventilpotm. og
korrektion for tryk.
2100m3 ventiltabel
----------------------------------------------*/

/* Trykkor.tabel (2100m3) ventil):
---------------------------------------------------*/
const VentilSegmType VentilTabel_1[VENTIL_SEGM] ={

  /* ventilposition:
     Input - Y : setpunkt X : tryk.
     Output (tabelværdier) : ventilpos.
     (min. inputdel Y altid 0, max inputdel Y altid 1023)
  -----------------------------------------------------------
                 SETP      setp.   50PA 100PA 150PA 200PA 250PA 300PA 350PA
                 SETP      setp.    25PA  50PA  75PA 100PA 125PA 150PA 175PA 200PA 225PA 250PA 275PA 300PA  
               ------    -------  ----- ----- ----- -----  ----- ----- ----- ----- ----- ----- ----- -----      */
  /*  0,   17m3 */ 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  /*  1,  100m3 */ 39, 190, 130, 80, 10, 0, 0, 0, 0, 0, 0, 0, 0,
  /*  2,  200m3 */ 88, 340, 260, 210, 160, 145, 125, 95, 95, 95, 95, 95, 95,
  /*  3,  300m3 */ 137, 455, 355, 307, 255, 235, 205, 180, 180, 180, 180, 180, 180,
  /*  4,  400m3 */ 186, 535, 430, 375, 325, 300, 270, 240, 240, 240, 240, 240, 240,
  /*  5,  500m3 */ 235, 625, 490, 440, 390, 360, 335, 290, 290, 290, 290, 290, 290,
  /*  6,  600m3 */ 285, 690, 550, 490, 440, 410, 375, 340, 340, 340, 340, 340, 340,
  /*  7,  700m3 */ 334, 785, 610, 530, 490, 440, 425, 390, 390, 390, 390, 390, 390,
  /*  8,  800m3 */ 383, 905, 655, 575, 525, 490, 460, 430, 430, 430, 430, 430, 430,
  /*  9,  900m3 */ 432, 1020, 720, 630, 560, 525, 490, 460, 460, 460, 460, 460, 460,
  /* 10, 1000m3 */ 481, 1020, 775, 685, 590, 560, 525, 490, 490, 490, 490, 490, 490,
  /* 11, 1100m3 */ 531, 1020, 855, 720, 640, 590, 540, 520, 520, 520, 520, 520, 520,
  /* 12, 1200m3 */ 580, 1020, 955, 770, 670, 620, 570, 540, 540, 540, 540, 540, 540,
  /* 13, 1300m3 */ 629, 1023, 1020, 830, 710, 655, 605, 570, 570, 570, 570, 570, 570,
  /* 14, 1400m3 */ 678, 1023, 1020, 910, 750, 690, 635, 590, 590, 590, 590, 590, 590,
  /* 15, 1500m3 */ 727, 1023, 1020, 1010, 790, 740, 670, 620, 620, 620, 620, 620, 620,
  /* 16, 1600m3 */ 777, 1023, 1022, 1020, 870, 790, 720, 660, 660, 660, 660, 660, 660,
  /* 17, 1700m3 */ 826, 1023, 1023, 1020, 930, 840, 760, 690, 690, 690, 690, 690, 690,
  /* 18, 1800m3 */ 875, 1023, 1023, 1022, 1020, 890, 800, 720, 720, 720, 720, 720, 720,
  /* 19, 1900m3 */ 924, 1023, 1023, 1022, 1020, 940, 850, 740, 740, 740, 740, 740, 740,
  /* 20, 2000m3 */ 973, 1023, 1023, 1023, 1022, 1000, 900, 790, 790, 790, 790, 790, 790,
  /* 21, 2100m3 */ 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023, 1023};


/*     SETP       setp.   50PA 100PA 150PA 200PA  250PA 300PA 350PA
   ------   -------  ----- ----- ----- -----  ----- ----- -----     */
//*  0,   17m3 */     0,      0,    0,    0,    0,    0,    0,    0,
//*  1,  100m3 */    39,    190,  130,   80,   10,    0,    0,    0,
//*  2,  200m3 */    88,    340,  260,  210,  160,  145,  125,   95,
//*  3,  300m3 */   137,    455,  355,  307,  255,  235,  205,  180,
//*  4,  400m3 */   186,    535,  430,  375,  325,  300,  270,  240,
//*  5,  500m3 */   235,    625,  490,  440,  390,  360,  335,  290,
//*  6,  600m3 */   285,    690,  550,  490,  440,  410,  375,  340,
//*  7,  700m3 */   334,    785,  610,  530,  490,  440,  425,  390,
//*  8,  800m3 */   383,    905,  655,  575,  525,  490,  460,  430,
//*  9,  900m3 */   432,   1020,  720,  630,  560,  525,  490,  460,
//* 10, 1000m3 */   481,   1020,  775,  685,  590,  560,  525,  490,
//* 11, 1100m3 */   531,   1020,  855,  720,  640,  590,  540,  520,
//* 12, 1200m3 */   580,   1020,  955,  770,  670,  620,  570,  540,
//* 13, 1300m3 */   629,   1023, 1020,  830,  710,  655,  605,  570,
//* 14, 1400m3 */   678,   1023, 1020,  910,  750,  690,  635,  590,
//* 15, 1500m3 */   727,   1023, 1020, 1010,  790,  740,  670,  620,
//* 16, 1600m3 */   777,   1023, 1022, 1020,  870,  790,  720,  660,
//* 17, 1700m3 */   826,   1023, 1023, 1020,  930,  840,  760,  690,
//* 18, 1800m3 */   875,   1023, 1023, 1022, 1020,  890,  800,  720,
//* 19, 1900m3 */   924,   1023, 1023, 1022, 1020,  940,  850,  740,
//* 20, 2000m3 */   973,   1023, 1023, 1023, 1022, 1000,  900,  790,
//* 21, 2100m3 */  1023,   1023, 1023, 1023, 1023, 1023, 1023, 1023




/*--------------------------------------------
Lin. af analoge signaler.
Inputområde: 0..1023.
---------------------------------------------*/
/* fælles var:
-----------------*/
int LinOut;
char XIndex, YIndex;
int HighY, LowY;
int HighX, LowX;
int HighX1, LowX1;
float XInterpol, YInterpol;
int X1, X;

int LinVentil(int Data, int Tryk); //pasta

int LinVentil(int Data, int Tryk)
{
  int VentilSegm;
  int TrykStep;

  VentilSegm = VENTIL_SEGM;
  TrykStep = TRYK_STEP;

  HighY = VentilTabelPtr[YIndex].Input;

  /* check om inputsignal er indenfor område
      beskrevet i lin. tabellen.
  ----------------------------------------------*/
  if (Data < 0)
    Data = 0;
  if (Data > 1023)
    Data = 1023;

  /* Find 1. tabel-input(Y) der er >= 'Data':
  -------------------------------------------*/
  for (YIndex = 1; YIndex <= (VentilSegm - 1); YIndex++)
  {
    HighY = VentilTabelPtr[YIndex].Input;
    if (Data <= HighY)
      break;
  }

  /* Udreg tryktabel-index :
  -------------------------------------------*/
  XIndex = 1 + (Tryk / TrykStep);


  /* Udregn outputværdi :
  ------------------------------*/
  LowY = VentilTabelPtr[YIndex - 1].Input;
  YInterpol = (float) (HighY - Data) / (HighY - LowY);
  XInterpol = /*(float)sqrt*/((float) (Tryk % TrykStep) / TrykStep);

  HighX = VentilTabelPtr[YIndex].Output[XIndex];
  LowX = VentilTabelPtr[YIndex - 1].Output[XIndex];
  HighX1 = VentilTabelPtr[YIndex].Output[XIndex - 1];
  LowX1 = VentilTabelPtr[YIndex - 1].Output[XIndex - 1];

  X1 = (int) ((HighX1 - LowX1) * YInterpol);
  X1 = HighX1 - X1;
  X = (int) ((HighX - LowX) * YInterpol);
  X = HighX - X;

  LinOut = (int) ((X1 - X) * XInterpol);
  LinOut = X1 - LinOut;

  return LinOut;
}



/*--------------------------------------------
Udregn luftmængde via. ventilpos.tabel.
Input er:
  Midlet differenstryk,
  Ventilpos. (indlæses og skaleres).
	
Output er luftmængde i ventilens 
udstyringsområde - d.v.s. for 4000m3 ventil:
  0..1023 / 50..4000 m3
---------------------------------------------*/
int Pos;
char TrykIndex;
char PosIndex1, PosIndex2;
int HighPos1, LowPos1;
int HighPos2, LowPos2;
int HighAir1, LowAir1;
int HighAir2, LowAir2;
float PosInterpol, TrykInterpol;
int Air, Air1, Air2;

int HighOpen1, LowOpen1;
int HighOpen2, LowOpen2;
int Open, Open1, Open2;


int Airflow(int Tryk);

int Airflow(int Tryk)
{
  Pos = MotorPosScale;

  /* check om inputsignaler er indenfor område
  beskrevet i lin. tabellen.
  ----------------------------------------------*/
  if (Pos < 0)
    Pos = 0;
  if (Pos > 1023)
    Pos = 1023;

  if (Tryk < 0)
    Tryk = 0;
  if (Tryk > 1023)
    Tryk = 1023;

  /* Udreg tryktabel-index (X):
  -------------------------------------------*/
  TrykIndex = 1 + (Tryk / TRYK_STEP);


  /* Find 1. tabel-input(Y) der er >= 'Pos'
     i begge aktuelle tryktabeller.
  -----------------------------------------------------------------*/
  for (PosIndex1 = 1; PosIndex1 <= (VENTIL_SEGM - 1); PosIndex1++)
  {
    HighPos1 = VentilTabelPtr[PosIndex1].Output[TrykIndex - 1];
    if (Pos <= HighPos1)
      break;
  }
  if (PosIndex1 >= VENTIL_SEGM)
    PosIndex1 = VENTIL_SEGM - 1; /* ventilpos. udenfor tabel */


  for (PosIndex2 = 1; PosIndex2 <= (VENTIL_SEGM - 1); PosIndex2++)
  {
    HighPos2 = VentilTabelPtr[PosIndex2].Output[TrykIndex];
    if (Pos <= HighPos2)
      break;
  }
  if (PosIndex2 >= VENTIL_SEGM)
    PosIndex2 = VENTIL_SEGM - 1; /* ventilpos. udenfor tabel */


  /* Hent resterende værdier fra tabellen:
  ------------------------------------------*/
  LowPos1 = VentilTabelPtr[PosIndex1 - 1].Output[TrykIndex - 1];
  LowPos2 = VentilTabelPtr[PosIndex2 - 1].Output[TrykIndex];

  HighAir1 = VentilTabelPtr[PosIndex1].Input;
  HighAir2 = VentilTabelPtr[PosIndex2].Input;
  LowAir1 = VentilTabelPtr[PosIndex1 - 1].Input;
  LowAir2 = VentilTabelPtr[PosIndex2 - 1].Input;

  HighOpen1 = VentilTabelPtr[PosIndex1].Output[0];
  HighOpen2 = VentilTabelPtr[PosIndex2].Output[0];
  LowOpen1 = VentilTabelPtr[PosIndex1 - 1].Output[0];
  LowOpen2 = VentilTabelPtr[PosIndex2 - 1].Output[0];


  /* Udregn outputværdi :
  ------------------------------*/
  if ((HighPos1 - LowPos1) > 0)
    PosInterpol = (float) (HighPos1 - Pos) / (HighPos1 - LowPos1);
  else PosInterpol = 1.0;
  Air1 = (int) ((HighAir1 - LowAir1) * PosInterpol);
  Air1 = HighAir1 - Air1;
  Open1 = (int) ((HighOpen1 - LowOpen1) * PosInterpol);
  Open1 = HighOpen1 - Open1;

  if ((HighPos2 - LowPos2) > 0)
    PosInterpol = (float) (HighPos2 - Pos) / (HighPos2 - LowPos2);
  else PosInterpol = 1.0;
  Air2 = (int) ((HighAir2 - LowAir2) * PosInterpol);
  Air2 = HighAir2 - Air2;
  Open2 = (int) ((HighOpen2 - LowOpen2) * PosInterpol);
  Open2 = HighOpen2 - Open2;


  TrykInterpol = (float) (Tryk % TRYK_STEP) / TRYK_STEP;
  Air = (int) ((Air2 - Air1) * TrykInterpol + 0.5);
  if (TrykIndex > 1)
    Air = Air2 - Air;
  else Air = Air1 + Air;
  Open = (int) ((Open2 - Open1) * TrykInterpol + 0.5);
  Open = Open2 - Open; // max åbning ved aktuel ventilpos.

  Open = ((long) Pos * 1000) / Open; // aktuel åbning i xxx,x % af max.'

  return Air;
}



/*----------------------------------------------------
Bestem motorpos. (potentiometerpos.)
  Pos. afleveres i var. 'MotorPos'.
  Skaleret pos afleveres i var. 'MotorPosScale'.
-----------------------------------------------------*/
void GetMotorPos(void);

void GetMotorPos(void)
{
  MotorPos = GetAin(AIN_FB);
  MotorPosScale = (int) (((MotorPos - Setup.MinVentil) * Setup.GainVentil) + 0.5);
}



/*-----------------------------------------------------------
Positionering af ventil:
Timer for overvågning af ventilvandring
initieres hver gang 'Mode' ændres.

Antal 'step' (frem og tilbage) indenfor stor
neutralzone overvåges. Stepfejl anulleres når
fejlpos. er større end stor neutralzone.

Motorhastighed overvåges og motor standses hvis
hastigheden er mindre end 20% af den ønskede og den ønskede
hastighed samtidig er større end 50% af max.
------------------------------------------------------------*/
int Neutral, NeutralLav;
int Fejl, VentilPos;
unsigned char MotorMode;
int Hastighed;
int SidsteHastighed = 0;
int SidsteVentilPos = 0;
char Overload = 0;
int MotorHast;
char StepFrem = 0, StepBak = 0;
char StepFejl = 0;
char VentilFejl = 0;
int ForcerPos;
char ForcerAktiv = 0;
char ForcerAntal = 0;
unsigned char SidsteAktiveMode = MODE_FREM;


void Ventil(int Pos, char CalibMode);

void Ventil(int Pos, char CalibMode)
{
  static unsigned char ForrigeMode;
  int MiddelHastighed;

  VentilPos = MotorPos;
  if (CalibMode)
    Neutral = NEUTRAL_CALIB;
  else
  {
    Neutral = NEUTRAL_NORM;
    VentilPos = MotorPosScale;
  }
  NeutralLav = Setup.NeutralVentil /*NEUTRAL_LAV*/;

  if (ForcerAktiv)
  {
    Pos = ForcerPos;
    if (Timeout(TIMER_FORCER))
      ForcerAktiv = 0;
  }

  Fejl = Pos - VentilPos;
  if ((Fejl > 0) OR((Fejl == 0) AND(SidsteAktiveMode == MODE_FREM)))
    Fejl += Setup.MotorSlip;
  //if (SidsteAktiveMode == MODE_BAK)
  //    Fejl -= Setup.MotorSlip;
  if (Fejl >= 0)
  { /* retning frem */
    Hastighed = (int) (Fejl * MotorGainF);
    if (Hastighed < 0)
      Hastighed = -Hastighed;
    Hastighed += MIN_HAST_F;
  }
  else
  { /* retning tilbage */
    Hastighed = (int) (Fejl * MotorGainB);
    if (Hastighed < 0)
      Hastighed = -Hastighed;
    Hastighed += MIN_HAST_B;
  }


  if (Fejl > Neutral)
  {
    MotorMode = MODE_FREM;
    StepFrem = StepBak = 0;
    StepFejl = 0;
    InitTimer(TIMER_HYST, HYST_TID);
  }
  else if (Fejl < -Neutral)
  {
    MotorMode = MODE_BAK;
    StepFrem = StepBak = 0;
    StepFejl = 0;
    InitTimer(TIMER_HYST, HYST_TID);
  }
  else
  { /* indenfor normal (stor) neutralzone: */
    if (Timeout(TIMER_HYST) AND !StepFejl)
    {
      if (Fejl > NeutralLav)
      {
        Hastighed = MIN_PULSHAST_F;
        MotorMode = MODE_FREM;
        StepFrem++;
        InitTimer(TIMER_HYST, VENTIL_PAUSE_TID);
      }
      else if (Fejl < -NeutralLav)
      {
        Hastighed = MIN_PULSHAST_B;
        MotorMode = MODE_BAK;
        StepBak++;
        InitTimer(TIMER_HYST, VENTIL_PAUSE_TID);
      }
      else
      { /* Indenfor lav neutralzone -> ventilpos. ok */
        MotorMode = MODE_STOP;
        StepFrem = StepBak = 0;
        if (!ForcerAktiv)
          ForcerAntal = 0;
        InitTimer(TIMER_HYST, VENTIL_PAUSE_TID);
      }
    }
    else MotorMode = MODE_STOP;
  }


  if (MotorMode != MODE_STOP)
    SidsteAktiveMode = MotorMode;


  /* Check timeout m.v. for ventilvandring:
  -------------------------------------------------*/
  if (MotorMode != ForrigeMode)
  {
    ForrigeMode = MotorMode;
    VentilFejl = 0;
    InitTimer(TIMER_VENTIL, VENTIL_TID);
    SidsteVentilPos = VentilPos;
    SidsteHastighed = Hastighed;
    InitTimer(TIMER_HAST, GANGTID);
  }

  if (Timeout(TIMER_VENTIL))
  {
    if ((MotorMode == MODE_FREM) OR((MotorMode == MODE_BAK) AND(VentilPos > 10)))
    {
      Alarm = 1;
      if (!VentilFejl)
      {
        InitTimer(TIMER_FORCER, FORCER_PAUSE);
        if (MotorMode == MODE_FREM)
          ForcerPos = VentilPos - FORCER_OFFSET;
        else ForcerPos = VentilPos + FORCER_OFFSET;
        if (ForcerPos > AIO_FS - 2)
          ForcerPos = AIO_FS - 2;
        if (ForcerPos < 0)
          ForcerPos = 0;
        VentilFejl = 1;
        ForcerAktiv = 0;
      }

      if (Timeout(TIMER_FORCER))
      {
        if (++ForcerAntal <= MAX_FORCER)
          ForcerAktiv = 1;
        InitTimer(TIMER_FORCER, FORCER_TID);
        ForrigeMode = MODE_STOP;
      }

      MotorMode = MODE_STOP;
    }
    else InitTimer(TIMER_VENTIL, VENTIL_TID);
  }

  if ((StepFrem > MAX_STEP_FREM) OR(StepBak > MAX_STEP_BAK))
    StepFejl = 1;


  /* Check motorhastighed:
     100% hastighed defineres som 1000 count / GANGTID (1000msek).
     -> fuld (90 grd.) vandring på 1 sek.
     Hvis ønsket hastighed er mere end 50% og hvis den målte hastighed
     er mindre end 20% af den ønskede hastighed, standses motoren.
  ----------------------------------------------------------------------*/
  if (MotorMode != MODE_STOP)
  {
    if (Timeout(TIMER_HAST))
    {
      InitTimer(TIMER_HAST, GANGTID);
      MotorHast = VentilPos - SidsteVentilPos;
      if (MotorHast < 0)
        MotorHast = -MotorHast;
      MotorHast = MotorHast / (GANGTID / 100);
      MiddelHastighed = Hastighed - SidsteHastighed;
      if (MiddelHastighed < 0)
        MiddelHastighed = -MiddelHastighed;
      SidsteVentilPos = VentilPos;
      SidsteHastighed = Hastighed;
      if (((Hastighed / MotorHast) > 5) AND(Hastighed > 50))
      { /* motorhastighed under 20% af ønsket hastighed */
        Alarm = 1;
        Overload = 1;
      }
    }
  }
  else
  {
    SidsteVentilPos = VentilPos;
    SidsteHastighed = Hastighed;
    InitTimer(TIMER_HAST, GANGTID);
    Overload = 0;
  }


  Motor(MotorMode, Hastighed);
  //if (!Overload) 
  //    Motor( MotorMode, Hastighed );
  //else Motor( MODE_STOP, Hastighed );

}


/*------------------------------------------------------
Kører ventil 1 step frem eller tilbage.
Funktion forlades ikke før step er gennemført.
(Softwaretimer anvendes, fordi int. timer har
65msek. som mindste opløsning)
------------------------------------------------------*/
void StepVentil(char Frem);

void StepVentil(char Frem)
{
  long PulsLng;
  int LoopTime;

  Hastighed = MAX_HAST_F;
  if (Frem)
    MotorMode = MODE_FREM;
  else
    MotorMode = MODE_BAK;
  Motor(MotorMode, Hastighed);
  for (PulsLng = 0; PulsLng < VENTIL_STEP_TID; PulsLng++)
  {
    for (LoopTime = 0; LoopTime < 65; LoopTime++);
    TrigWatchDog();
  }
  /*InitTimer(TIMER_HYST, VENTIL_STEP_TID);
while ( !Timeout(TIMER_HYST) )
    TrigWatchDog();*/
  MotorMode = MODE_STOP;
  Motor(MotorMode, Hastighed);
}

/*---------------------------------------------------------
Init. setupdata.  xyz
-----------------------------------------------------------*/
char InitSetup(void)
{

  Setup.GainSetpunkt = (float) AIO_FS / (Setup.MaxSetpunkt - Setup.MinSetpunkt);
  Setup.GainAout = (float) (Setup.MaxAout - Setup.MinAout) / AIO_FS;
  Setup.GainTryk = (float) AIO_FS / (Setup.MaxTryk - Setup.MinTryk);
  Setup.GainVentil = (float) AIO_FS / (Setup.MaxVentil - Setup.MinVentil);
  //Setup.MinSetpunktVentil = Setup.MinSetpunkt;
  Setup.GainSetpunktVentil = ((float) (Setup.MaxSetpunkt - Setup.MinSetpunkt) / (Setup.MaxInput - Setup.MinInput)) * Setup.GainSetpunkt;
  GainSetpunktInput = Setup.GainSetpunktVentil;
  //Setup.GainSetpunktVentil = (float)(Setup.MaxInput - Setup.MinInput) / ((Setup.MaxSetpunkt - Setup.MinSetpunkt) * Setup.GainSetpunkt);
  //Setup.GainSetpunktVentil *= (float)(Setup.MaxVentilLuft - Setup.MinVentilLuft) / (Setup.MaxInputLuft - Setup.MinInputLuft);
  Setup.GainSetpunktVentil *= (float) (Setup.MaxInputLuft - Setup.MinInputLuft) / (Setup.MaxVentilLuft - Setup.MinVentilLuft);
  MinLuftVedMinInput = ((float) Setup.MinInputLuft * AIO_FS) / (Setup.MaxVentilLuft - Setup.MinVentilLuft);
  //GainAirflowReal = (float)(Setup.MaxVentilLuftReal - Setup.MinVentilLuftReal) / (Setup.MaxVentilLuft - Setup.MinVentilLuft);
  //OffsetAirflowReal = GainAirflowReal * (Setup.MaxVentilLuftReal - Setup.MaxVentilLuft);

  AvgNbr = (Setup.TrykAvg * 100) / LOOP_TID; // AvgNbr i antal programgennemløb
  if (AvgNbr <= 0)
    AvgNbr = 1;
  TrykNeutral = (int) (((long) Setup.Neutralzone * AIO_FS) / 1000);
  TrykNeutralGrov = (int) (TrykNeutral * ((float) NEUTRAL_GROV / 100));
  if (TrykNeutralGrov > AIO_FS)
    TrykNeutralGrov = AIO_FS;
  RegPulsTid = Setup.RegPulsTid * 10; /* -> pulstid i msek. */
  RegPauseTid = Setup.RegPauseTid * 100; /* -> pausetid i msek. */
  GainAirflow = (float) (Setup.MaxSetpunktVentil - Setup.MinSetpunkt) / Setup.MaxSetpunkt;
  OffsetAirflow = (int) (AIO_FS * ((float) Setup.MinSetpunkt / Setup.MaxSetpunkt));
  AvgNbrAout = (Setup.TrykAvgAout * 100) / LOOP_TID; // AvgNbr i antal programgennemløb
  if (AvgNbrAout <= 0)
    AvgNbrAout = 1;

  AvgNbrAirVol = (Setup.AirVolAvgFilter * 100) / LOOP_TID; // AvgNbr i antal programgennemløb
  if (AvgNbrAirVol <= 0)
    AvgNbrAirVol = 1;

  if (Setup.PgmType >= SW_VENTIL2100)
  {
    DIN_DIGIN_DIR = 0; // ventiler - setup for digital udgang
    DIN_DIGIN = 0;
  }
  else

  {
    DIN_DIGIN_DIR = 1; // trykstyring - setup for digital indgang
    DOUT_OK = 0;
  }
  return 1;
}

/*--------------------------------------------------------------------------------
Skriver 'Number' databytes i EEPROM - startende fra 'Adr'.
Data hentes på adr. 'str'
---------------------------------------------------------------------------------*/

void EepPutString(unsigned char *str, unsigned int Number, unsigned int Adr)
{
  unsigned int Idx;

  EEIE = 0;
  WREN = 1;
  EEPGD = 0;
  CFGS = 0;

  for (Idx = 0; Idx < Number; Idx++)
  {
    TrigWatchDog();
    //eeprom_write(Adr + Idx, *str);

    while (WR);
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

void WriteSetup(void)
{
  EepPutString((unsigned char *) &Setup, (unsigned int) sizeof Setup, EEPDATA_ADR);
  //EepPutString((unsigned char *)&System, (unsigned int)sizeof System, EEP_START+sizeof(Setup));
}

/*-------------------------------------------------------
Skriver setupdata til EEPROM.
Data hentes i 'Setup'.
--------------------------------------------------------*/
signed char *Ptr;

void WriteEEPROM(unsigned char *Data, char EepromAdr, char Lng)
{
  EepPutString(*Data, Lng, EepromAdr);
}

/*---------------------------------------------------
Læser data i PIC16F876's interne EEPROM.
Antal bytes i EEPROM:
----------------------------------------------------*/
void EepRd(unsigned char *DataAddr,
           unsigned int EepAddr,
           unsigned int AntalBytes)
{
  unsigned int ByteCount;

  /* læs databytes :
  ----------------------------------*/
  EEIE = 0;
  GIE = 0;
  for (ByteCount = 0; ByteCount < AntalBytes; ByteCount++)
  {
    TrigWatchDog();
    //*DataAddr = eeprom_read((unsigned int)(EepAddr+ByteCount));

    //EEADRH = (EepAddr+ByteCount)>>8;
    EEADR = EepAddr + ByteCount;
    EEPGD = 0;
    CFGS = 0;
    RD = 1;
    *DataAddr = EEDATA; // delay
    *DataAddr = EEDATA;

    DataAddr++;
  }
  GIE = 1;
}

/*-------------------------------------------------------
Henter setupdata i EEPROM.
Data leveres i 'Setup'.
Hvis signaturdel af data ikke er ok, returneres FALSE -
ellers returneres TRUE.
--------------------------------------------------------*/
char ReadSetup(void)
{
  EepRd((char *) &Setup, EEPDATA_ADR, sizeof (Setup));
  //EepRd((char *)&System, EEP_START+sizeof(Setup), sizeof(System) );

  /*if (Setup.Signature == EEP_SIGNATURE)*/
  if (TRUE)
    return TRUE;
  else return FALSE;
}

/*-----------------------------------------------------------------
Udlæsning af luftmængde på analog udgang.
-----------------------------------------------------------------*/
void AoutAirFlow(char TabelNr)
{
  if (Setup.AoutData == 0)
  {
    Aout = Airflow(Tryk);
    DsplAirflow = Aout;
    //AirAmount = (int)(((float)Aout / 1023) * VentilDef[Setup.PgmType].VentilMaxAir) + VentilDef[Setup.PgmType].VentilMinAir;
    //AirAmount = (int)(((float)Aout / 1000) * Setup.MaxVentilLuft) + Setup.MinVentilLuft;
    AirAmount = (int) (((float) Aout / 1000) * Setup.RangeVentilLuftReal) + Setup.OffsetVentilLuftReal;

    AirAmount = AvgAirVol(AirAmount, 1);

    if ( ( Alarm ) OR ( Setpunkt == 0 ) ) // Set luftmængde til 0 ved alarm eller setpunkt er 0. Dette for at undgå, at MinLuft lægges til.
      AirAmount = 0;

    Aout = (int) ((Aout * GainAirflow) + OffsetAirflow + 0.5);
  }
  else
  {
    Aout = MotorPosScale;
  }

  Aout = (int) ((Aout * Setup.GainAout) + Setup.MinAout + 0.5);

  if ((Alarm) AND(Setup.AoutData == 0))
  {
    Aout = 0;
  }

  SetAout(Aout);
}


/***********************************************
Start funktioner PC - kommunikation.
 ***********************************************/
#define BAUD_9600	25		/* SPBRG værdi for 9600 baud */
#define PC_BAUD		BAUD_9600

/*---------------------------------------------
 Udregn Cs for Pc comm.
----------------------------------------------*/
PcCsType PcCalcCs(PcLngType Lng, char ComBufNo)
{
  int Idx;
  PcCsType Cs = 0;

  for (Idx = 0; Idx < (Lng - sizeof (PcTrlType)); Idx++)
    Cs -= ComBuf[ComBufNo].IntCom[Idx];
  Cs -= ComBuf[ComBufNo].IntCom[Lng - 1];
  return Cs;
}

/*---------------------------------------------
 Kontrol af Cs i Pc comm.
----------------------------------------------*/
unsigned char PcCheckCs(PcLngType Lng, char ComBufNo)
{
  int Idx;
  unsigned char Cs = 0;

  for (Idx = 0; Idx < Lng; Idx++)
    Cs += ComBuf[ComBufNo].IntCom[Idx];
  return Cs;
}

/*------------------------------------------------------
 Load header- og trailerinformation for Pc comm.
-------------------------------------------------------*/
void LoadHeader(unsigned char Cmd, PcLngType Lng, unsigned char Adr, char ComBufNo)
{
  ComBuf[ComBufNo].PcHeader.DstAdr = Adr; /* modtageradresse (PC) */
  ComBuf[ComBufNo].PcHeader.SrcAdr = Setup.Rs485Adr; /* afsenderadresse (egen adr.) */
  ComBuf[ComBufNo].PcHeader.Cmd = Cmd; /* telegram nr. */
  ComBuf[ComBufNo].PcHeader.Lng = Lng; /* længde */
  ComBuf[ComBufNo].IntCom[Lng - 1] = PCCOM_STOP; /* STOP */
  ComBuf[ComBufNo].IntCom[Lng - 2] = PcCalcCs(Lng, ComBufNo); /* CS */
}


/*------------------------------------------------------
 Start datatransmit. til PC
 4 MHz xtal / 9600 baud
-------------------------------------------------------*/
#define	BAUD_RATE9600	0
#define	BAUD_RATE19200	1
#define	BAUD_RATE38400	2
#define	BAUD_RATE57600	3
#define MAX_BAUDRATE	BAUD_RATE57600

const struct
  {
  unsigned char SpbrgH;
  unsigned char SpbrgL;
  } BaudRate[4] = {
  0, 103, // 9600	
  0, 51, // 19200
  0, 51, // 38400   kan ikke anvendes med 4MHz cloick !!!!
  0, 16 // 57600
};

void PcStartTx(PcLngType Lng, char Tx9Bit, char ComBufNo)
{
  if (ComBufNo == 0)
  { // combuf 0 (global)
    RC1IE = 0; /* disable Rx int. */
    Rx1On = 0;
    IOMODE_TXEN = 0; /* output */
    DOUT_TXEN = 1; /* enable RS485 transmitter */
    TxRdy[ComBufNo] = 0;
    Tx1Lng = Lng;
    Tx1Idx = 0;
    TXSTA1bits.BRGH = 1;
    //BRGH1 = 1;
    BRG161 = 1;
    SPBRGH1 = BaudRate[BAUD_RATE9600].SpbrgH;
    SPBRG1 = BaudRate[BAUD_RATE9600].SpbrgL;

    TXSTA1bits.SYNC = 0;
    RCSTA1bits.SPEN = 1;
    TXSTA1bits.TX9 = Tx9Bit; /* 8 eller 9 bit data */
    TXSTA1bits.TX9D = 1; /* bit9 = 1 -> adr. */
    TXSTA1bits.TXEN = 1; /* enable trannsmitter + set TXIF */
    Tx1On = 1;
    TX1IE = 1; /* enable Tx int. */
  }
  else
  { // combuf 1  (local)
    RC2IE = 0; /* disable Rx int. */
    Rx2On = 0;
    //IO2MODE_TXEN = 0;    /* output */
    //DOUT_TXEN = 1;	/* enable RS485 transmitter */
    TxRdy[ComBufNo] = 0;
    Tx2Lng = Lng;
    Tx2Idx = 0;
    TXSTA2bits.BRGH = 1;
    BRG162 = 1;
    SPBRGH2 = BaudRate[BAUD_RATE9600].SpbrgH;
    SPBRG2 = BaudRate[BAUD_RATE9600].SpbrgL;

    TXSTA2bits.SYNC = 0;
    RCSTA2bits.SPEN = 1;
    TXSTA2bits.TX9 = Tx9Bit; /* 8 eller 9 bit data */
    TXSTA2bits.TX9D = 1; /* bit9 = 1 -> adr. */
    TXSTA2bits.TXEN = 1; /* enable trannsmitter + set TXIF */
    Tx2On = 1;
    TX2IE = 1; /* enable Tx int. */
  }

}

/*------------------------------------------------------
 Start datatmodtagelse fra PC
 4 MHz xtal / 9600 baud
-------------------------------------------------------*/
void PcStartRx(char ComBufNo)
{
  if (ComBufNo == 0)
  { // combuf 0 (global)
    TX1IE = 0; /* disable Tx int. */
    Tx1On = 0;
    IOMODE_TXEN = 0; /* output */
    DOUT_TXEN = 0; /* disable RS485 transmitter */
    RC1IE = 0; /* disable Rx int. */
    RxRdy[ComBufNo] = 0;
    RxErr[ComBufNo] = 0;
    Rx1Idx = 0;
    TXSTA1bits.BRGH = 1;
    BRG161 = 1;
    SPBRGH1 = BaudRate[BAUD_RATE9600].SpbrgH;
    SPBRG1 = BaudRate[BAUD_RATE9600].SpbrgL;

    TXSTA1bits.SYNC = 0;
    RCSTA1bits.RX9 = 1; /* 9 databit */
    RCSTA1bits.ADDEN = 1; /* adressedetect */
    RCSTA1bits.SPEN = 1;
    RCSTA1bits.CREN = 0;
    RCSTA1bits.CREN = 1; /* clear OERR og start Rx */
    Rx1Data = RC1REG; /* tøm modtager */
    Rx1Data = RC1REG; /* tøm modtager */
    Rx1On = 1;
    RC1IE = 1; /* enable Rx int. */
  }
  else
  { // combuf 1 (local)
    TX2IE = 0; /* disable Tx int. */
    Tx2On = 0;
    TXSTA2bits.TXEN = 0; /* disable transmitter */
    //IO2MODE_TXEN = 0;    /* output */
    //DOUT_TXEN = 0;	/* disable RS485 transmitter */
    RC2IE = 0; /* disable Rx int. */
    RxRdy[ComBufNo] = 0;
    RxErr[ComBufNo] = 0;
    Rx2Idx = 0;
    TXSTA2bits.BRGH = 1;
    BRG162 = 1;
    SPBRGH2 = BaudRate[BAUD_RATE9600].SpbrgH;
    SPBRG2 = BaudRate[BAUD_RATE9600].SpbrgL;
    TXSTA2bits.SYNC = 0;
    RCSTA2bits.RX9 = 1; /* 9 databit */
    RCSTA2bits.ADDEN = 1; /* adressedetect */
    RCSTA2bits.SPEN = 1;
    RCSTA2bits.CREN = 0;
    RCSTA2bits.CREN = 1; /* clear OERR og start Rx */
    Rx2Data = RC2REG; /* tøm modtager */
    Rx2Data = RC2REG; /* tøm modtager */
    Rx2On = 1;
    RC2IE = 1; /* enable Rx int. */
  }
}

/*---------------------------------------------
Send måleværdier til PC:
-----------------------------------------------*/
char PcTxMsgData(unsigned char Adr, char ComBufNo)
{
  char Ok = 0;
  PcLngType Lng;

  if (TxRdy[ComBufNo])
  {
    ComBuf[ComBufNo].PcRcvMsgData.MsgData.Val0 = MotorPosScale;
    ComBuf[ComBufNo].PcRcvMsgData.MsgData.Val1 = (int) (TrykReal);
    ComBuf[ComBufNo].PcRcvMsgData.MsgData.Val2 = Open;
    ComBuf[ComBufNo].PcRcvMsgData.MsgData.Val3 = Setpunkt;
    ComBuf[ComBufNo].PcRcvMsgData.MsgData.Val4 = Aout;

    Lng = sizeof (PcRcvMsgDataType);
    LoadHeader(RX_MSGDATA, Lng, Adr, ComBufNo);
    PcStartTx(Lng, TRUE, ComBufNo);
    Ok = 1;
  }
  return Ok;
}


/*---------------------------------------------
Send alle måleværdier til PC:   juhu
Værdier vises i SN937Util som Ain1..10
-----------------------------------------------*/
#define PIR_STATEBIT	0x0001

char PcTxMsgDataExt(unsigned char Adr, char ComBufNo)
{
  PcLngType Lng;
  char Ok = 0;
  char Idx;

  if (TxRdy[ComBufNo])
  {
    TrigWatchDog();

    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[0] = Tryk / 10;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[1] = SetpunktLin / 10;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[2] = MotorPosScale / 10;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[3] = DinState;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[4] = DoutState;
    if (Setup.PgmType == SW_VENTIL4000) // Mode 2
    { 
      if ( AirAmount < 0 )
        ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[5] = 0;
      else  
        ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[5] = AirAmount;
    }
    else
    {
      if (neutralzoneReached)
        ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[5] = Setup.FixedAirFlow;
      else 
        ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[5] = 0;
    }

    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[6] = Setup.PgmType;
//    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[7] = ((int) (((float) TrykReal / 1000) * Setup.MaxVentilLuftReal) + Setup.MinVentilLuftReal) / 10; // tryk i Pa 0..100
    if ( Setup.PgmType == SW_VENTIL4000 ) // Mode 2
    {
      ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[7] = TrykReal / 10;
    }
    else
    {
      ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[7] = ((int) (((float) Tryk / 1000) * Setup.RangeVentilLuftReal) + Setup.OffsetVentilLuftReal) / 10; // tryk i Pa 0..100
    }

    if ( ( Setup.PgmType != SW_VENTIL4000 ) && ( Setup.RS485Ctl == 1 ) ) // Mode 2 and digital
    {
      ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[8] = ((int) (((float) SetpunktLin / 1000) * Setup.RangeVentilLuftReal) + Setup.OffsetVentilLuftReal) / 10; // Setpunkt i %
              //( SetpunktLin + Setup.MinVentilLuftReal ) / 10; // setpunkt er i % af inputområde;
      // Max er full scale, og min er 
    }
    else
    {
      if ( Setup.PgmType == SW_VENTIL4000 ) // Mode 2
      {
        ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[8] = (int) (((float) SetpunktLin / 1000) * (Setup.MaxVentilLuft - Setup.MinVentilLuft)); // setpunkt er i % af inputområde
      }
      else
      {
        ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[8] = AnalogInput / 10;
      }
    }
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[9] = SW_VER;

    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[0] = Aout / 10;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[1] = SetpunktTabelInput/*PresNonScale*/;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[2] = Setup.MinAout / 10;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[3] = Setup.MaxAout / 10;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Flow[0] = Setup.MinSetpunkt * Setup.GainSetpunkt;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Flow[1] = Setup.MaxSetpunkt * Setup.GainSetpunkt;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Flow[2] = Setup.MinInput;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Flow[3] = Setup.MaxInput;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Flow[4] = Setup.MinTryk;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Flow[5] = Setup.MaxTryk;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Flow[6] = Setup.MinVentil;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Flow[7] = Setup.MaxVentil;

    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Setup[0] = VentilDef[Setup.PgmType].PgmType;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Setup[1] = SetpunktTabelOutput /*ComErrorCode[0]*/ /*VDDMon;*/ /*0*/ /*SetpunktExt*/;

    if (/*DoutState*/ PowerFail)
      ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.DIO[0] = PIR_STATEBIT;
    else ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.DIO[0] = 0;


    Lng = sizeof (PcRcvMsgDataExtType);
    LoadHeader(RX_MSGDATA_EXT, Lng, Adr, ComBufNo);
    PcStartTx(Lng, TRUE, ComBufNo);
    Ok = 1;
  }
  return Ok;
}

/*---------------------------------------------
Send min aoutdata til PC:
Anvendes for overførsel af data via SN937Util.
Knap: 'Hent Min' (A1..A4)
-----------------------------------------------*/
char PcTxMinAoutData(unsigned char Adr, char ComBufNo)
{
  PcLngType Lng;
  char Ok = 0;

  if (TxRdy[ComBufNo])
  {
    TrigWatchDog();
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[0] = (int) (Setup.MinAout / 10);
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[1] = 0;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[2] = 0;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[3] = 0;

    //ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[1] = (int)((float)Setup.MaxAout1B*100/AIO_FS10V+0.5);    // (gen)anvendes for ikke udvidde datastruktur

    Lng = sizeof (PcRcvMsgDataExtType);
    LoadHeader(RX_MAXAOUT, Lng, Adr, ComBufNo);
    PcStartTx(Lng, TRUE, ComBufNo);
    Ok = 1;
  }
  return Ok;
}

/*---------------------------------------------
Send max aoutdata til PC:
Anvendes for overførsel af data via SN937Util.
Knap: 'Hent Max' (A1..A4)
-----------------------------------------------*/
char PcTxMaxAoutData(unsigned char Adr, char ComBufNo)
{
  PcLngType Lng;
  char Ok = 0;

  if (TxRdy[ComBufNo])
  {
    TrigWatchDog();
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[0] = (int) (Setup.MaxAout / 10);
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[1] = 0;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[2] = 0;
    ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[3] = 0;

    //ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Ain[1] = (int)((float)Setup.MaxAout1B*100/AIO_FS10V+0.5);    // (gen)anvendes for ikke udvidde datastruktur

    Lng = sizeof (PcRcvMsgDataExtType);
    LoadHeader(RX_MAXAOUT, Lng, Adr, ComBufNo);
    PcStartTx(Lng, TRUE, ComBufNo);
    Ok = 1;
  }
  return Ok;
}

/*---------------------------------------------
Send 16 bit register til PC:  jubi
-----------------------------------------------*/
char PcTxIReg(int No, unsigned char Adr, char ComBufNo)
{
  PcLngType Lng;
  char Ok = 0;
  if (TxRdy[ComBufNo])
  {
    ComBuf[ComBufNo].PcRcvIReg.RegNo = No;
    switch (No)
      {
    case 0: ComBuf[ComBufNo].PcRcvIReg.RegData = PCSetpunkt;
      break;
    case 1: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MinSetpunkt;
      break;
    case 2: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MaxSetpunkt;
      break;
    case 3: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MaxSetpunktVentil;
      break;
    case 4: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MinAout;
      break;
    case 5: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MaxAout;
      break;
    case 6: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MinVentil;
      break;
    case 7: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MaxVentil;
      break;
    case 8: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MinTryk;
      break;
    case 9: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MaxTryk;
      break;
    case 10: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.Rs485Adr;
      break;
    case 11: ComBuf[ComBufNo].PcRcvIReg.RegData = VentilDef[Setup.PgmType].PgmType;
      break;
    case 12: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.InternSetpunkt;
      break;

    case 13: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.RegPulsTid;
      break;
    case 14: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.RegPauseTid;
      break;
    case 15: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.Rampetid;
      break;
    case 16: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.RegPol;
      break;
    case 17: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.Neutralzone;
      break;
    case 18: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.TrykAvg;
      break;
    case 19: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.RegOffRelativ;
      break;
    case 20: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.RS485Ctl /*PCSetpunktModtaget*/;
      break;
    case 21: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.TrykScale;
      break;
    case 22: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.DoorOpenMask;
      break;
    case 23: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.TrykSetpunkt;
      break;
    case 24: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.LinFunktion;
      break;
    case 25: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.TrykRegDelay;
      break;
    case 26: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.DoorDelay;
      break;
    case 27: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MaxDeltaSetpunktReg;
      break;
    case 28: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.BackupFunktion;
      break;
    case 29: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.PowerFailLimit;
      break;
    case 30: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.TrykRegOffDelay;
      break;
    case 31: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.AinPol;
      break;
    case 32: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.NeutralVentil;
      break;
    case 33: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.SetpAvg;
      break;
    case 34: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.Rs485DataType;
      break;
    case 35: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.OnSetpunkt;
      break;
    case 36: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.OffSetpunkt;
      break;
    case 37: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MotorSlip;
      break;
    case 38: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.AoutData;
      break;
    case 39: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.TrykAvgAout;
      break;

    case 40: ComBuf[ComBufNo].PcRcvIReg.RegData = MotorPosScale;
      break;
    case 41: ComBuf[ComBufNo].PcRcvIReg.RegData = Tryk;
      break;
    case 42: ComBuf[ComBufNo].PcRcvIReg.RegData = Open;
      break;
    case 43: ComBuf[ComBufNo].PcRcvIReg.RegData = AirAmount;
      break;
    case 44: ComBuf[ComBufNo].PcRcvIReg.RegData = (int) TrykReal / 10;
      break;
    case 45: ComBuf[ComBufNo].PcRcvIReg.RegData = DinState;
      break;
    case 46: ComBuf[ComBufNo].PcRcvIReg.RegData = DoutState;
      break;

    case 50: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MinInput;
      break;
    case 51: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MaxInput;
      break;
    case 52: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MinInputLuft;
      break;
    case 53: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MaxInputLuft;
      break;
    case 54: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MinVentilLuft;
      break;
    case 55: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.MaxVentilLuft;
      break;
    case 56: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.OffsetVentilLuftReal;
      break;
    case 57: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.RangeVentilLuftReal;
      break;
    case 58: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.AirVolAvgFilter;
      break;
    case 59: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.FixedAirFlow;
      break;

    case 60: ComBuf[ComBufNo].PcRcvIReg.RegData = Setup.PgmType;
      break;

    case 74: ComBuf[ComBufNo].PcRcvIReg.RegData = SW_VER;
      break;
    default: ComBuf[ComBufNo].PcRcvIReg.RegData = 0;
      }

    Lng = sizeof (PcRcvIRegType);
    LoadHeader(RX_IREG, Lng, Adr, ComBufNo);
    PcStartTx(Lng, TRUE, ComBufNo);
    Ok = 1;
  }
  return Ok;
}

/*---------------------------------------------
Modtag RS485 adresse:
-----------------------------------------------*/
char PcRxAdr(unsigned char Adr)
{
  Setup.Rs485Adr = Adr;

  return 1;
}

/*-----------------------------------------------------------------
Modtag ordre: indlæs min. tryk:
 (funktion for indlæsn. af min ain anvendes af hensyn
  til eksisterende PC-setup-program)
------------------------------------------------------------------*/
char PcRxSetMinAin(void)
{
  int Idx;

  InitAvg(GetSM9541Tryk());
  for (Idx = 0; Idx < 100; Idx++)
  {
    TrigWatchDog();
    Setup.MinTryk = Avg(GetSM9541Tryk(), 0);
  }
  return 1;
}

/*-----------------------------------------------------------------
Modtag ordre: indlæs max. tryk:
 (funktion for indlæsn. af max ain anvendes af hensyn
  til eksisterende PC-setup-program)
------------------------------------------------------------------*/
char PcRxSetMaxAin(void)
{
  int Idx;

  InitAvg(GetSM9541Tryk());
  for (Idx = 0; Idx < 100; Idx++)
  {
    TrigWatchDog();
    Setup.MaxTryk = Avg(GetSM9541Tryk(), 0);
  }
  return 1;
}

/*-------------------------------------------------------
Modtag ordre: set flowoffset, kanal 1 (og Kanal 2):
  Ny anvendelse: Registrer min.(og max) setpunkt.
--------------------------------------------------------*/
char PcRxSetMinFlow0(char Max)
{
  int Idx;

  InitAvg(GetAin(AIN_SETP));
  for (Idx = 0; Idx < 100; Idx++)
  {
    TrigWatchDog();
    if (Max)
      Setup.MaxSetpunkt = Avg(GetAin(AIN_SETP), 0);
    else Setup.MinSetpunkt = Avg(GetAin(AIN_SETP), 0);
  }
  return 1;
}

/*------------------------------------------------------------
Modtag ordre: set flowoffset, kanal 3 (og Kanal 4):
  Ny anvendelse: Registrer min.(og max) ventil max setpunkt.
  NB! kun max anvendes.
-------------------------------------------------------------*/
char PcRxSetMinFlow2(char Max)
{
  int Idx;

  InitAvg(GetAin(AIN_SETP));
  for (Idx = 0; Idx < 100; Idx++)
  {
    TrigWatchDog();
    if (Max)
      Setup.MaxSetpunktVentil = Avg(GetAin(AIN_SETP), 0);
    /*else Setup.MinSetpunktVentil = Avg(GetAin( AIN_SETP ), 0);*/
  }
  return 1;
}

/*-------------------------------------------------------
Modtag ordre: set flowoffset, kanal 5 (og Kanal 6):
  Ny anvendelse: Registrer min.(og max) tryk.
--------------------------------------------------------*/
char PcRxSetMinFlow4(char Max)
{
  int Idx;

  InitAvg(GetSM9541Tryk());
  for (Idx = 0; Idx < 100; Idx++)
  {
    TrigWatchDog();
    if (Max)
      Setup.MaxTryk = Avg(GetSM9541Tryk(), 0);
    else Setup.MinTryk = Avg(GetSM9541Tryk(), 0);
  }
  return 1;
}

/*-------------------------------------------------------------
Modtag ordre: set flowoffset, kanal 7 (og kanal 8):
  Ny anvendelse: Registrer min. (og Max) ventilyderstilling.
--------------------------------------------------------------*/
char PcRxSetMinFlow6(char Max)
{
  int Pos;

  /* Ventilmotor køres til default pos.
---------------------------------------------------*/
  if (Max)
    Pos = DEF_MAX_VENTIL/* + Setup.MinVentil*/;
  else Pos = DEF_MIN_VENTIL;
  InitTimer(TIMER_UTIL, 2000);
  while (!Timeout(TIMER_UTIL))
  {
    TrigWatchDog();
    GetMotorPos();
    Ventil(Pos, 1);
  }
  Motor(MODE_STOP, 100);
  do
  {
    TrigWatchDog();
    if (!Max)
    {
      //Tryk = (int)(((GetAin( AIN_TRYK ) - Setup.MinTryk) * Setup.GainTryk) + 0.5);
      Tryk = (int) (((GetSM9541Tryk() - Setup.MinTryk) * Setup.GainTryk) + 0.5);
      if (Tryk > AIO_FS)
        Tryk = AIO_FS;
      if (Tryk < 0)
        Tryk = 0;
      Tryk = Avg(Tryk, 1);
      Aout = (int) ((Tryk * Setup.GainAout) + Setup.MinAout + 0.5);
      SetAout(Aout);
    }
    Key = KeyActive();
    if (Key == KEY_UP)
    {
      StepVentil(1);
      if (++Pos > AIO_FS - 2)
        Pos = AIO_FS - 2;
    }
    if (Key == KEY_DN)
    {
      StepVentil(0);
      if (--Pos < 0)
        Pos = 0;
    }
    ResetOverload();
  }
  while (Key != KEY_PGM);

  /* indlæs ventilpos. (potentiometer) */
  if (Max)
    Setup.MaxVentil = GetAin(AIN_FB);
  else Setup.MinVentil = GetAin(AIN_FB);
  Setup.GainVentil = (float) AIO_FS / (Setup.MaxVentil - Setup.MinVentil);
  Key = 0;
  InitTimer(TIMER_UTIL, 500);
  while (!Timeout(TIMER_UTIL))
    TrigWatchDog();

  return 1;
}

/*---------------------------------------------
Modtag min aoutdata fra PC:
Resultat af tryk på knap: SendData (AOUT)
-----------------------------------------------*/
char PcRxMinAoutData(char ComBufNo)
{

  //MsgNewData.Aout0Part = (unsigned char)ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[0];
  //MsgNewData.Aout1APart = (unsigned char)ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[1];
  //MsgNewData.Aout2Part = (unsigned char)ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[2];
  Setup.MinAout = ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[0] * 10;

  return 1;
}

/*---------------------------------------------
Modtag max aoutdata fra PC:
Resultat af tryk på knap: SendData (AOUT)
-----------------------------------------------*/
char PcRxMaxAoutData(char ComBufNo)
{

  //MsgNewData.Aout0Part = (unsigned char)ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[0];
  //MsgNewData.Aout1APart = (unsigned char)ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[1];
  //MsgNewData.Aout2Part = (unsigned char)ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[2];
  Setup.MaxAout = ComBuf[ComBufNo].PcRcvMsgDataExt.MsgData.Aout[0] * 10;

  return 1;
}


/*---------------------------------------------
Modtag styresignal, returner outputdata:
OutType = 0:  Ack returneres (ingen data).
OutType = 3:  3 stk 16 bit data returneres.

-----------------------------------------------*/

// Styresignaler fra PC / master:
#define	PC_AFSTILLYD_MASK	0x01	// for SN947
#define PC_ENERGYMODE_MASK	0x02	// for SN947
#define	PC_TAVSALARM_MASK	0x04	// for SN947

#define PC_DOOROPEN_MASK	0xF0	// for SN949
//#define PC_TRYKREG_MASK		0x20	// for SN949
#define ENERGY_MODE		10000	/* punktsug paneldisplay viser OFF */

// signaler fra slaver til master:
#define ONLINE_MASK         0x01    // fra SN947, 952 og 949 -> ok
#define OFFSET_MASK         0x02	// fra SN947 (punktsug startet -> offset)
#define NYSETUP_MASK        0x04	// fra SN947
#define AFSTIL_MASK         0x08	// fra SN947
#define ALARMLYD_MASK		0x10	// fra SN947
#define FLOWALARM_MASK		0x20	// fra SN947
#define MOTORALARM_MASK		0x40	// fra SN949

#define DELAY_MASK		0xf0	/* info only */

// RS485 adresser (slaver):
#define STYRING_START       1
#define STYRING_END         25
#define PANEL_START         26
#define PANEL_END           75
#define ALARMPANEL_START    76
#define ALARMPANEL_END      79
#define TRYKVISNING_START   80
#define TRYKVISNING_END     89
#define TRYKREG_START       90
#define TRYKREG_END         99
#define VENTIL_START        100
#define VENTIL_END          109

enum RetIdx
  {
  RETIDX_MINAIR, RETIDX_MAXAIR, RETIDX_AIR, RETIDX_SETAIR, RETIDX_MOTPOS, RETIDX_PRES, RETIDX_ALARM, RETIDX_OPT
  };

char PcRxCtlRW(int CtlData, int OutType, unsigned char CtlBits, unsigned char Adr, char ComBufNo)
{
  PcLngType Lng;
  char Ok = 0;
  char Status = ONLINE_MASK; //  0x01

  PCSetpunkt = CtlData;
  PCDoorOpen = (int) (BITINVERT CtlBits);
  PCDoorOpen = PCDoorOpen BITAND PC_DOOROPEN_MASK;
  PCEnergyMode = CtlBits BITAND PC_ENERGYMODE_MASK;
  PCSetpunktModtaget = 1;
  //InitTimer(TIMER_PCSETPUNKT, 3600000);	// timeout for setpunkt via RS485

  if ( Alarm OR AlarmTrykReg ) // fejl
  {
    if (Setup.Rs485DataType != 0)
    { // ON/OFF mode
      if (OnOffStatus != 0)
      { // ventil åben
        //Status |= OFFSET_MASK;
        if ( Alarm OR AlarmTrykReg )
          Status |= FLOWALARM_MASK;
      }
    }
    else
      Status |= MOTORALARM_MASK;
  }

  if (TxRdy AND(OutType == 3) AND(Setup.RS485Ctl != 2))
  {
    ComBuf[ComBufNo].PcRcvCtlRet.OutData[0] = (int) Status;
    if (Setup.PgmType == SW_VENTIL4000) // Mode 2
    {
      if ( AirAmount < 0)
        ComBuf[ComBufNo].PcRcvCtlRet.OutData[1] = 0;
      else
        ComBuf[ComBufNo].PcRcvCtlRet.OutData[1] = (int) AirAmount;
    }
    else
    {
      ComBuf[ComBufNo].PcRcvCtlRet.OutData[1] = (int) Tryk;
    }
    ComBuf[ComBufNo].PcRcvCtlRet.OutData[2] = MotorPosScale;

    Lng = sizeof (PcRcvCtlRetType);
    LoadHeader(RX_CTLRET, Lng, Adr, ComBufNo);
    PcStartTx(Lng, TRUE, ComBufNo);
    Ok = 1;
  }

  else if (TxRdy AND(OutType == 4) AND(Setup.RS485Ctl != 2))
  { // båt
    if (Setup.Rs485DataType == 1)
    { // ON / OFF mode
      //ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_MINAIR] = ((float)(Setup.OffSetpunkt - Setup.MinInput) / (Setup.MaxInput - Setup.MinInput)) * (Setup.MaxInputLuft - Setup.MinInputLuft);
      //ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_MAXAIR] = ((float)(Setup.OnSetpunkt - Setup.MinInput) / (Setup.MaxInput - Setup.MinInput)) * (Setup.MaxInputLuft - Setup.MinInputLuft);
      ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_MINAIR] = Setup.MinVentilLuft; // min og max luftmængde udlæses som ventil-værdier, også i on/off mode
      ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_MAXAIR] = Setup.MaxVentilLuft;
    }
    else
    { //  setpunkt mode
      ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_MINAIR] = Setup.MinVentilLuft;
      ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_MAXAIR] = Setup.MaxVentilLuft;
    }
    ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_MOTPOS] = MotorPosScale / 10;
    ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_ALARM] = (int) Status;

    if (Setup.PgmType == SW_VENTIL4000) // Mode 2
    { // spjæld 2100 eller 4000 m3
      if ( AirAmount < 0 )
        ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_AIR] = 0;
      else
        ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_AIR] = (int) AirAmount;
      ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_SETAIR] = (int) (((float) SetpunktLin / 1000) * (Setup.MaxVentilLuft - Setup.MinVentilLuft)); // setpunkt er i % af inputområde
      ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_PRES] = TrykReal / 10;
      ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_OPT] = Tryk / 10; //0..100,0 %
    }
    else
    { // trykstyret spjæld
      if (neutralzoneReached)ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_AIR] = Setup.FixedAirFlow;
      else ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_AIR] = 0;

      ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_SETAIR] = -1;
      ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_PRES] = ((int) (((float) TrykReal / 1000) * Setup.RangeVentilLuftReal) + Setup.OffsetVentilLuftReal); // tryk i dPa 0..1000
      ComBuf[ComBufNo].PcRcvCtlRet4.OutData[RETIDX_OPT] = SetpunktLin / 10; //0..100 Pa
    }

    Lng = sizeof (PcRcvCtlRet4Type);
    LoadHeader(RX_CTLRET, Lng, Adr, ComBufNo);
    PcStartTx(Lng, TRUE, ComBufNo);
    Ok = 1;
  }


  return Ok;
}

/*---------------------------------------------
Modtag 16 bit register:
-----------------------------------------------*/
char PcRxIReg(int No, int Data)
{

  switch (No)
    {
  case 0:
    PCSetpunkt = Data;
    PCSetpunktModtaget = 1;
    //InitTimer(TIMER_PCSETPUNKT, 3600000);	// timeout for setpunkt via RS485
    break;
  case 1: Setup.MinSetpunkt = Data;
    break;
  case 2: Setup.MaxSetpunkt = Data;
    break;
  case 3: Setup.MaxSetpunktVentil = Data;
    break;

  case 4: Setup.MinAout = Data;
    break;
  case 5: Setup.MaxAout = Data;
    break;
  case 6: Setup.MinVentil = Data;
    break;
  case 7: Setup.MaxVentil = Data;
    break;
  case 8: Setup.MinTryk = Data;
    break;
  case 9: Setup.MaxTryk = Data;
    break;
  case 10: Setup.Rs485Adr = Data;
    break;

  case 12: Setup.InternSetpunkt = Data;
    break;
  case 13: Setup.RegPulsTid = Data;
    break;
  case 14: Setup.RegPauseTid = Data;
    break;
  case 15: Setup.Rampetid = Data;
    break;
  case 16: Setup.RegPol = Data;
    break;
  case 17: Setup.Neutralzone = Data;
    break;
  case 18: Setup.TrykAvg = Data;
    break;
  case 19: Setup.RegOffRelativ = Data;
    break;
  case 20: Setup.RS485Ctl /*PCSetpunktModtaget*/ = Data;
    break;
  case 21: Setup.TrykScale = Data;
    break;
  case 22: Setup.DoorOpenMask = Data;
    break;
  case 23: Setup.TrykSetpunkt = Data;
    break;
  case 24: Setup.LinFunktion = Data;
    break;
  case 25: Setup.TrykRegDelay = Data;
    break;
  case 26: Setup.DoorDelay = Data;
    break;
  case 27: Setup.MaxDeltaSetpunktReg = Data;
    break;
  case 28: Setup.BackupFunktion = Data;
    break;
  case 29: Setup.PowerFailLimit = Data;
    break;
  case 30: Setup.TrykRegOffDelay = Data;
    break;
  case 31: Setup.AinPol = Data;
    break;
  case 32: Setup.NeutralVentil = Data;
    break;
  case 33: Setup.SetpAvg = Data;
    break;
  case 34: Setup.Rs485DataType = Data;
    break;
  case 35: Setup.OnSetpunkt = Data;
    break;
  case 36: Setup.OffSetpunkt = Data;
    break;
  case 37: Setup.MotorSlip = Data;
    break;
  case 38: Setup.AoutData = Data;
    break;
  case 39: Setup.TrykAvgAout = Data;
    break;

  case 50: Setup.MinInput = Data;
    break;
  case 51: Setup.MaxInput = Data;
    break;
  case 52: Setup.MinInputLuft = Data;
    break;
  case 53: Setup.MaxInputLuft = Data;
    break;
  case 54: Setup.MinVentilLuft = Data;
    break;
  case 55: Setup.MaxVentilLuft = Data;
    break;
  case 56: Setup.OffsetVentilLuftReal = Data;
    break;
  case 57: Setup.RangeVentilLuftReal = Data;
    break;
  case 58: Setup.AirVolAvgFilter = Data;
    break;
  case 59: Setup.FixedAirFlow = Data;
    break;
  case 60:
    PrevPgmType = Setup.PgmType;
    Setup.PgmType = Data;
    if (PrevPgmType != Setup.PgmType)
      Setup.Rs485Adr = VentilDef[Setup.PgmType].DefRS485Adr;
    break;
  default:;

    InitSetup();
    WriteSetup();

    InitTimer(TIMER_UTIL, 1000);
    while (!Timeout(TIMER_UTIL))
      TrigWatchDog();

    }

  return 1;
}

/*---------------------------------------------
Send ack (incl. status) til PC:
-----------------------------------------------*/
char PcTxAck(unsigned char Status, unsigned char Adr, char ComBufNo)
{
  PcLngType Lng;
  char Ok = 0;

  if (TxRdy[ComBufNo])
  {
    ComBuf[ComBufNo].PcRcvAck.Status = Status;
    Lng = sizeof (PcRcvAckType);
    LoadHeader(RX_ACK, Lng, Adr, ComBufNo);
    PcStartTx(Lng, TRUE, ComBufNo);
    Ok = 1;
  }
  return Ok;
}

/*--------------------------------------------------
Verifikation af telegram modtaget fra PC:
Hvis telegram indeholder kalib. ORdre checkes
dipswitchskode.
---------------------------------------------------*/
char PcDataOk(char ComBufNo)
{
  char Ok = 1;
  int ErrorCode = 0;

  TrigWatchDog();
  if (RxErr[ComBufNo])
  {
    Ok = 0;
    ErrorCode = 1;
  }
  else if ((ComBuf[ComBufNo].PcHeader.DstAdr != Setup.Rs485Adr) AND(ComBuf[ComBufNo].PcHeader.DstAdr != TEST_ADR))
  {
    Ok = 0;
    ErrorCode = 2;
  }
  else if ((ComBuf[ComBufNo].PcHeader.Cmd < MIN_CMD) OR(ComBuf[ComBufNo].PcHeader.Cmd > MAX_CMD))
  {
    Ok = 0;
    ErrorCode = 3;
  }
  else if (ComBuf[ComBufNo].PcHeader.Lng < (sizeof (PcHdrType) + sizeof (PcTrlType)))
  {
    Ok = 0;
    ErrorCode = 4;
  }
  else if (ComBuf[ComBufNo].PcHeader.Lng >= MAX_COMBUF)
  {
    Ok = 0;
    ErrorCode = 5;
  }
  else if (PcCalcCs(ComBuf[ComBufNo].PcHeader.Lng, ComBufNo) != ComBuf[ComBufNo].IntCom[ComBuf[ComBufNo].PcHeader.Lng - sizeof (PcTrlType)])
  {
    Ok = 0;
    ErrorCode = 6;
  }
  else if (ComBuf[ComBufNo].IntCom[ComBuf[ComBufNo].PcHeader.Lng - 1] != PCCOM_STOP)
  {
    Ok = 0;
    ErrorCode = 7;
  }

  if (!Ok)
  {
    /*set_bit(DOUT_TST);*/
    PcStartRx(ComBufNo);
    if (!ComErrorCode[0])
    {
      ComErrorCode[0] = ErrorCode;
      ComErrorCode[1] = ComBuf[ComBufNo].IntCom[0];
      ComErrorCode[2] = ComBuf[ComBufNo].IntCom[1];
      ComErrorCode[3] = ComBuf[ComBufNo].IntCom[2];
      ComErrorCode[4] = ComBuf[ComBufNo].IntCom[3];
      ComErrorCode[5] = ComBuf[ComBufNo].IntCom[4];
    }
  }

  return Ok;
}

/*------------------------------------------------
Fortolkning af data modtaget fra PC:
---------------------------------------------------*/
char PcDataDecode(char ComBufNo)
{
  char Ok = 0;
  char NySetup = 0;
  char Ack = 0;

  InitTimer(TIMER_UTIL, 30);
  TrigWatchDog();
  while (!Timeout(TIMER_UTIL)); /* afvent modtager (PC) klar */

  switch (ComBuf[ComBufNo].PcHeader.Cmd)
    {
  case TX_MSGDATA: /* telegram: send alle måleværdier */
    Ok = PcTxMsgData(PC_ADR, ComBufNo);
    break;
  case TX_MSGDATA_EXT: /* telegram: send alle måleværdier */
    Ok = PcTxMsgDataExt(PC_ADR, ComBufNo);
    break;
  case TX_MINAOUT: /* telegram: send min aoutværdier */
    Ok = PcTxMinAoutData(PC_ADR, ComBufNo);
    break;
  case TX_MAXAOUT: /* telegram: send max aoutværdier */
    Ok = PcTxMaxAoutData(PC_ADR, ComBufNo);
    break;
  case TX_IREG: /* telegram: send 16 bit register */
    Ok = PcTxIReg(ComBuf[ComBufNo].PcRcvIReg.RegNo, PC_ADR, ComBufNo);
    break;

  case RX_MINAOUT: /* telegram: modtag min aoutværdi */
    Ok = PcRxMinAoutData(ComBufNo);
    NySetup = 1;
    break;
  case RX_MAXAOUT: /* telegram: modtag max aoutværdi */
    Ok = PcRxMaxAoutData(ComBufNo);
    NySetup = 1;
    break;
  case RX_IREG: /* telegram: modtag 16 bit register */
    Ok = PcRxIReg(ComBuf[ComBufNo].PcRcvIReg.RegNo, ComBuf[ComBufNo].PcRcvIReg.RegData);
    NySetup = 1;
    break;
  case RX_ADR: /* telegram: modtag RS485 adresse */
    Ok = PcRxAdr(ComBuf[ComBufNo].PcRcvAdr.Adresse);
    NySetup = 1;
    break;
  case RX_SET_MIN_AIN: /* telegram: indlæs og registrer min. tryk */
    Ok = PcRxSetMinAin();
    NySetup = 1;
    break;
  case RX_SET_MAX_AIN: /* telegram: indlæs og registrer max. tryk */
    Ok = PcRxSetMaxAin();
    NySetup = 1;
    break;
  case RX_SET_MIN_FLOW0: /* telegram: set flowoffset - kanal 1 */
    Ok = PcRxSetMinFlow0(0); // ny alternativ anvendelse: registrer min setpunkt.
    NySetup = 1;
    break;
  case RX_SET_MIN_FLOW1: /* telegram: set flowoffset - kanal 2 */
    Ok = PcRxSetMinFlow0(1); // ny alternativ anvendelse: registrer max setpunkt.
    NySetup = 1;
    break;
  case RX_SET_MIN_FLOW2: /* telegram: set flowoffset - kanal 3 */
    Ok = PcRxSetMinFlow2(0); // ny alternativ anvendelse: set ventilsetpunkt - min (anvendes ikke))
    NySetup = 1;
    break;
  case RX_SET_MIN_FLOW3: /* telegram: set flowoffset - kanal 4  (PIR */
    Ok = PcRxSetMinFlow2(1); // ny alternativ anvendelse: set ventilsetpunkt - max.
    NySetup = 1;
    break;
  case RX_SET_MIN_FLOW4: /* telegram: set flowoffset - kanal 5 */
    Ok = PcRxSetMinFlow4(0); // ny alternativ anvendelse: registrer min tryk.
    NySetup = 1;
    break;
  case RX_SET_MIN_FLOW5: /* telegram: set flowoffset - kanal 6 */
    Ok = PcRxSetMinFlow4(1); // ny alternativ anvendelse: registrer max tryk.
    NySetup = 1;
    break;
  case RX_SET_MIN_FLOW6: /* telegram: set flowoffset - kanal 7 */
    Ok = PcRxSetMinFlow6(0); // ny alternativ anvendelse: set ventilyderstilling - min.
    NySetup = 1;
    break;
  case RX_SET_MIN_FLOW7: /* telegram: set flowoffset - kanal 8  (PIR */
    Ok = PcRxSetMinFlow6(1); // ny alternativ anvendelse: set ventilyderstilling - max.
    NySetup = 1;
    break;
  case RX_CTLRW: /* telegram: modtag styresignal (returner outputdata) */
    if (ComBuf[ComBufNo].PcRcvCtl.OutType == 0)
      Ack = 1;
    Ok = PcRxCtlRW(ComBuf[ComBufNo].PcRcvCtl.CtlData, ComBuf[ComBufNo].PcRcvCtl.OutType, ComBuf[ComBufNo].PcRcvCtl.CtlBits, PC_ADR, ComBufNo);
    break;

  default:;
    };

  if (NySetup)
  {
    if (Ok) Ok = InitSetup();
    if (Ok) WriteSetup();
    Ack = 1;
  }

  if (Ack)
  {
    if ((ComBuf[ComBufNo].PcHeader.DstAdr != BROADCAST_ADR) AND(Setup.RS485Ctl != 2))
      Ok = PcTxAck(Ok, PC_ADR, ComBufNo);
  }

  InitTimer(TIMER_UTIL, 2000);
  while (ComBufNo ? !TRMT2 : !TRMT1 AND !Timeout(TIMER_UTIL))
    TrigWatchDog();
  if (!TxRdy[ComBufNo] OR ComBufNo ? !TRMT2 : !TRMT1)
  {
    Ok = 0; /* fejl i transmission til PC */
  }

  InitTimer(TIMER_UTIL, 2);
  while (!Timeout(TIMER_UTIL)) /* pause før transmitter disables */
    TrigWatchDog();
  PcStartRx(ComBufNo);
  return Ok;
}




/*-------------------------------------------
 Check om PC er online:
--------------------------------------------*/
#define CHECK_ONLY	1
#define UPDATE		0

char PcOnline(char CheckOnly, char ComBufNo)
{
  if (RxRdy[ComBufNo])
  {
    if (!CheckOnly) RxRdy[ComBufNo] = 0;
    return TRUE;
  }
  else return FALSE;
}

/*------------------------------------------------------------------------
Sender streng af ASCII char. via UART. Strengen er termineret af \0. 
-------------------------------------------------------------------------*/
void TransmitString(char Data[], char ComBufNo)
{
  char Index;

  if (TxRdy[ComBufNo])
  {
    Index = 0;
    while (Data[Index] != 0)
    {
      ComBuf[ComBufNo].IntCom[Index] = Data[Index];
      Index++;
    }
    PcStartTx(Index, FALSE, ComBufNo);
    InitTimer(TIMER_UTIL, Index + 50);
    while (!Timeout(TIMER_UTIL))
      TrigWatchDog();
    //PcStartRx(ComBufNo); // nødvendig !!!
  }

}




/*------------------------------------------------------------------------
Sender en integer (incl. fortegn) som ASCII char. via UART.
              FORmat:        
                   char 0   : fortegn,
                   char 1-6 : data incl. komma, 
                   char 12  : CR. 
                   char 13  : LF. 
------------------------------------------------------------------------*/
#define BUF_SIGN    0   /* bufferpos. for fortegn */
#define BUF_LSD     6   /* bufferpos. for LSD i data */   
#define BUF_MSD     1   /* bufferpos. for LSD i data */   
#define BUF_SPACE   7   /* bufferpos. for mellemrum */   
#define BUF_PREFIX  8   /* bufferpos. for prefix */
#define BUF_CR      7   /* bufferpos. for CR */   
#define BUF_LF      8   /* bufferpos. for LF */   
#define BUF_END     9   /* bufferpos. for afslutning - NULL */   
#define BUF_LNG     BUF_END+2
#define ASCII_CR    0x0d
#define ASCII_LF    0x0a
#define ASCII_SP    0x20

void TransmitInt(int Data, char DpPos, char LF, char ComBufNo)
{
  signed char Index;
  char Buffer[BUF_LNG];


  /* Inds?t fortegn:
  ---------------------*/
  if (Data < 0)
  {
    Buffer[BUF_SIGN] = '-';
    Data = 0 - Data;
  }
  else
    Buffer[BUF_SIGN] = '+';

  /* Konverter int. til ASCII:
  --------------------------------------------*/
  for (Index = BUF_LSD; Index >= BUF_MSD; Index--)
  {
    Buffer[Index] = (Data % 10) + 0x30;
    Data /= 10;
  }

  /* Indsæt evt. komma:
  --------------------------------------------*/
  if (DpPos != 0)
  {
    for (Index = BUF_MSD; Index < (BUF_LSD - DpPos); Index++)
      Buffer[Index] = Buffer[Index + 1];
    Buffer[Index] = ',';
  }


  /* Indsæt CR, LF og afslutning:
  ----------------------------------*/
  if (LF)
  {
    Buffer[BUF_CR] = ASCII_CR;
    Buffer[BUF_LF] = ASCII_LF;
  }
  else
  {
    Buffer[BUF_CR] = 0;
    Buffer[BUF_LF] = 0;
  }
  Buffer[BUF_END] = 0;


  /* Leading zero blanking:
  ------------------------------*/
  if (LeadingZeroBlank)
  {
    for (Index = BUF_MSD; Index < BUF_LSD; Index++)
    {
      if ((Buffer[Index] == 0x30) AND(Buffer[Index + 1] != ','))
        Buffer[Index] = ASCII_SP;
      else break;
    }
  }

  TransmitString(Buffer, ComBufNo);
  InitTimer(TIMER_COM, 25);
  while (!Timeout(TIMER_COM))
    TrigWatchDog();
}

void DisplayText(const char *T, char ComBufNo)
{
  strcpy(Text, T);
  TransmitString(Text, ComBufNo);
}


/*-------------------------------------------
Init. af div. I/O:
--------------------------------------------*/
void InitIO(void);

void InitIO(void)
{
  /*STATUS = 0x00;*/

  OSCTUNE = 0x00; // centerfrekvens
  OSCCON = 0x52; // 4 MHz, intern osc.
  BAUDCON1 = 0x00;
  BAUDCON2 = 0x00;

  //TRISA = 0x3f;		
  //PORTA = 0x3f; 	/* alle udgange = 0 */
  TRISA = 0x2F; /* RA4 = TXEN */
  PORTA = 0x2F; /* alle (1) digitale udgange = 0 */

  TRISB = 0xD3; // DIGIN = input
  PORTB = 0xD3;
  RBPU = 1; /* port B pull-up disable */

  TRISC = 0x92;
  PORTC = 0xDA;

  // I2S interface:
  TRISCbits.TRISC3 = 1;
  PORTCbits.RC3 = 1; // I2C CLK: input
  TRISCbits.TRISC4 = 1;
  PORTCbits.RC4 = 1; // I2C DATA: input

  SSP1CON1bits.SSPEN = 1; // enable i2c interface
  SSP1CON1bits.SSPM0 = 0; // I2C mastermode
  SSP1CON1bits.SSPM1 = 0;
  SSP1CON1bits.SSPM2 = 0;
  SSP1CON1bits.SSPM3 = 1;
  SSP1ADD = 0x03; // Fosc / (4 * 4) = 250kHz.
  SSP1CON2bits.RCEN = 0;

  ADCON0 = ADCON0_INIT;
  ADCON1 = ADCON1_INIT;
  ADCON2 = ADCON2_INIT;
  ADIE = 0; /* disable A/D int. */
  ANSELA = 0x3f; /* analoge indgange (undtage RA6,7) */
  ANSELB = 0x00; /* digital input buffer enablet */
  ANSELC = 0x00; /* digital input buffer enablet */

  /* Intern ref. FVR:
  -------------------------------------------------------*/
  VREFCON0 = 0xA0; // 2,048V ref, enablet

  /* D/A converter:
  --------------------------------------------------------*/
  DACEN = 1;
  DACOE = 1;
  DACPSS0 = 1; // pos. source: +VREF 
  DACPSS1 = 0;
  DACNSS = 0; // neg. source: VSS (GND)
  VREFCON2 = 0x0F; // DAC output:  0,5 x VREF: 1,25V


  EEPGD = 0; /* intern data EEPROM */

  TXSTA1 = 0x04; /* UART1: High speed, async. mode, Tx disable */
  RCSTA1 = 0x90; /* UART1: ser. pORt enable, cont. rec. enable */
  TXSTA2 = 0x04; /* UART2: High speed, async. mode, Tx disable */
  RCSTA2 = 0x90; /* UART2: ser. pORt enable, cont. rec. enable */

  T1CON = 0x00; /* Timer 1 config.: int. clock, 1:1 prescale, stoppet */
  T1CntHPuls = (char) ((65536L - PULS) / 256);
  T1CntLPuls = (char) ((65536L - PULS) % 256);
  TMR1H = T1CntHPuls;
  TMR1L = T1CntLPuls;

  T0CON = 0xc3; /* 8 bit timer (startet), 1 usek clk. 1/16 prescale -> 4 msek timeout */

  TrigWatchDog();
  //OPTION  = 0x04;		/* Set watchdog prescaler 1:16 -> 288msek (typ.)    */

  T0IE = 1; /* Enable timer 0 interrupt  */

  GIE = 1; /* Enable global interrupt. (incl. perif. int.)  */
  PEIE = 1;

}

/*----------------------------------------------------------
Pulsregulering.
-----------------------------------------------------------*/
void Pulsreg(void)
{
  if (RegPulsMode)
  {
    if (Timeout(TIMER_REGPULS))
    {
      if (!RegPuls)
      {
        InitTimer(TIMER_REGPULS, RegPauseTid);
        MotorMode = MODE_STOP;
        Motor(MotorMode, Hastighed);
        RegPuls = 1;
      }
      else
      {
        InitTimer(TIMER_REGPULS, RegPulsTid);
        GetMotorPos();
        if (Afvigelse >= 0)
        {
          if (MotorPosScale < AIO_FS)
          { // motorpos. indenfor område
            MotorMode = MODE_FREM;
            Hastighed = PULS_POWER_F;
            SidsteAktiveMode = MotorMode;
            Motor(MotorMode, Hastighed);
          }
        }
        else
        {
          if (MotorPosScale > 0)
          { // motorpos. indenfor område
            MotorMode = MODE_BAK;
            Hastighed = PULS_POWER_B;
            SidsteAktiveMode = MotorMode;
            Motor(MotorMode, Hastighed);
          }
        }
        RegPuls = 0;
      }
    }
  }
  else
  {
    if (RegPulsModePrev != RegPulsMode)
    {
      MotorMode = MODE_STOP;
      Motor(MotorMode, Hastighed);
    }
    RegPuls = 0;
  }
}

/*-----------------------------------------------------------------------
Trykregulering:
-----------------------------------------------------------------------*/
void Trykreg(int TrykSetpunkt)
{
  if (Timeout(TIMER_SAMPLE))
  {
    InitTimer(TIMER_SAMPLE, SAMPLE_TID);
    if (Setup.RegPol)
      Afvigelse = TrykSetpunkt - Tryk;
    else Afvigelse = Tryk - TrykSetpunkt;

    // Check for klemme 6
    if (((!DIN_DIGIN) AND((KLEMME6_TRIG_MASK BITAND Setup.DoorOpenMask) == 0)) OR
            (PCDoorOpen BITAND Setup.DoorOpenMask))
    {
      Afvigelse = 0; /* dør ikke lukket -> regulator 'fryses' */
      DelayStartet = 0;
      DinState = 0;
    }
    else
    {
      DinState = 1;
      if (!DelayStartet)
      {
        DelayStartet = 1;
        InitTimer(TIMER_DOORDELAY, (long) Setup.DoorDelay * 1000);
      }
      if (!Timeout(TIMER_DOORDELAY))
        Afvigelse = 0;
    }
    CountSample = SAMPLE_TID / ((float) Setup.Rampetid * 1000);

    /*if ( (Afvigelse > TrykNeutralGrov) OR (Afvigelse < -TrykNeutralGrov) )
      {
      Rampe += (float)Afvigelse * CountSample;
      SetLed( LED_OK, 0 );
      RegPulsModePrev = RegPulsMode;
          RegPulsMode = 0;
      }
    else*/ 
    if ((Afvigelse > TrykNeutral) OR(Afvigelse < -TrykNeutral))
    { /* tryk udenfor neutralzone, men indenfor grov neutralzone
	      	   - rampe tilpasses aktuel motorpos. */
      GetMotorPos();
      Rampe = MotorPosScale - OUTPUT_NEUTRAL;
      if (SidsteAktiveMode == MODE_BAK)
        Rampe += Setup.MotorSlip;
      RegPulsModePrev = RegPulsMode;
      RegPulsMode = 1;
      neutralzoneReached = 0;
      InitTimer(TIMER_VENTIL, VENTIL_TID); /* init. timer for overvågning af ventilvandring */
      SetLed(LED_OK, 0);
      AlarmTrykReg = 1; // Alarm så status kan sendes til Sumboks
    }
    else
    { /* tryk indenfor neutralzone */
      SetLed(LED_OK, 1);
      neutralzoneReached = 1;
      GetMotorPos();
      Rampe = MotorPosScale - OUTPUT_NEUTRAL;
      if (SidsteAktiveMode == MODE_BAK)
        Rampe += Setup.MotorSlip;
      RegPulsModePrev = RegPulsMode;
      RegPulsMode = 0;
      AlarmTrykReg = 0; // Alarm så status kan sendes til Sumboks
    }
  }

  if (Rampe >= MAX_RAMPE)
  {
    Rampe = MAX_RAMPE;
    //Alarm = 1;
  }
  if (Rampe <= -MAX_RAMPE)
  {
    Rampe = -MAX_RAMPE;
    //Alarm = 1;
  }

  if ((OPTION_LUK_MAX OR OPTION_LUK_MIN) AND KeyUnlocked)
  { // stop regulering - ventil lukkes
    GetMotorPos();
    Rampe = MotorPosScale - OUTPUT_NEUTRAL; // rampe tilpasses pos.
    if (OPTION_LUK_MAX)
      Output = AIO_FS; // lukket = max pos.
    else Output = 0; // lukket = min pos.
    RegPulsModePrev = RegPulsMode;
    RegPulsMode = 0;
  }
  else Output = OUTPUT_NEUTRAL + (int) Rampe; // regulering
  if (Output > AIO_FS)
    Output = AIO_FS;
  if (Output < 0)
    Output = 0;
}

/*----------------------------------------------------------------------
Juster Rampetid og regulatorpolaritet:
-----------------------------------------------------------------------*/
void JusterRampetid(void)
{
  do
  { // Set rampetid
    TrigWatchDog();
    Key = KeyActive();

    if (Key == KEY_UP)
    {
      if (++Setup.Rampetid > MAX_RAMPETID)
        Setup.Rampetid = MAX_RAMPETID;
    }
    if (Key == KEY_DN)
    {
      if (--Setup.Rampetid < MIN_RAMPETID)
        Setup.Rampetid = MIN_RAMPETID;
    }

    Aout = ((long) Setup.Rampetid * AIO_FS) / MAX_RAMPETID;
    SetAout(Aout);
  }
  while (Key != KEY_PGM);

  SetLed(LED_OK, 1);

  do
  { // Set regulatorpolaritet pos./neg
    TrigWatchDog();
    Key = KeyActive();
    if (Key == KEY_UP)
      Setup.RegPol = 1;
    else if (Key == KEY_DN)
      Setup.RegPol = 0;
    Aout = Setup.RegPol * AIO_FS;
    SetAout(Aout);
  }
  while (Key != KEY_PGM);
}

/*----------------------------------------------------------------------
Juster Aout min. og max:
-----------------------------------------------------------------------*/
void JusterAout(void)
{
  do
  { // Min. AOUT..........
    TrigWatchDog();
    SetAout(Setup.MinAout);
    Key = KeyActive();
    if (Key == KEY_UP)
      if (++Setup.MinAout > 1023)
        Setup.MinAout = 1023;
    if (Key == KEY_DN)
      if (--Setup.MinAout < -25)
        Setup.MinAout = -25;
  }
  while (Key != KEY_PGM);

  SetLed(LED_OK, 1);
  do
  { // Max. AOUT .........
    TrigWatchDog();
    SetAout(Setup.MaxAout);
    Key = KeyActive();
    if (Key == KEY_UP)
      if (++Setup.MaxAout > 1023)
        Setup.MaxAout = 1023;
    if (Key == KEY_DN)
      if (--Setup.MaxAout < -25)
        Setup.MaxAout = -25;
  }
  while (Key != KEY_PGM);
}


#define SETUP_0			KEY_PGM							/* test taster, LEDs, DOUT */
#define SETUP_1			KEY_PGM+KEY_MAX					/* test EEPROM */
#define SETUP_2			KEY_PGM+KEY_UP					/* test motor */
#define SETUP_3			KEY_PGM+KEY_UP+KEY_MAX			/* test trykmåling */
#define SETUP_4			KEY_PGM+KEY_DN+KEY_MAX			/* test setpunktindgang */
#define SETUP_5			KEY_PGM+KEY_DN					/* test optional DIN */
#define SETUP_6			KEY_PGM+KEY_UP+KEY_DN			/* setupfunktion */
#define SETUP_7			KEY_PGM+KEY_UP+KEY_DN+KEY_MAX	/* default data til EEPROM */

#define MAX_EEPTEST	10

unsigned char TestDataWr[MAX_EEPTEST + 2] = {0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55, 0x55};
unsigned char TestDataRd[MAX_EEPTEST + 2];

char DoutState, LedPgmState, LedOkState;
char Idx;
int Input, Output;
int TrykOffset;
char TestNo;
char Ok;

/*------------------------------------------------------------
Test af hardware:
------------------------------------------------------------*/
void TestHardware(char ComBufNo)
{
  int PotPos;
  int Step = 0;


  SetLed(LED_PGM, LED_FRQ2);
  InitTimer(TIMER_UTIL, 2000);
  while (!Timeout(TIMER_UTIL))
    TrigWatchDog();
  if (!GetKey())
  { // taster deaktiveret - afvent aktiveret MAX-tast
    SetLed(LED_OK, 1);
    InitTimer(TIMER_UTIL, 2000);
    while (!Timeout(TIMER_UTIL))
    {
      TrigWatchDog();
      Key = GetKey();
      if (Key == KEY_MAX)
      { // testprogram aktiveret
        SetLed(LED_PGM, 1);
        DisplayText("\x1b[2J", ComBufNo); // clear screen
        DisplayText("\x1b[H\x1b[30m", ComBufNo); // cursor home,sort
        DisplayText("\r\nSN949 testprogram ", ComBufNo);
        do
        {
          TrigWatchDog();
          Key = GetKey();
        }
        while (Key); // afvent deaktiveret tastatur

        InitTimer(TIMER_SETUPTIMEOUT, 60000);
        do
        { // testsløjfe
          //DisplayText("\r\ntast ", ComBufNo);
          TrigWatchDog();
          Key = KeyActive();
          if (Key)
          {
            InitTimer(TIMER_SETUPTIMEOUT, 60000);
          }
          if (Key >= KEY_PGM)
          {
            Motor(MODE_STOP, 100);
            SetLed(LED_PGM, 0);
            SetLed(LED_OK, 0);

            switch (Key)
              {
            case SETUP_0: // Test taster + LEDs + Dout
              DisplayText("\r\nKeys + Leds ", ComBufNo);
              SetLed(LED_PGM, LED_FRQ2);
              SetLed(LED_OK, 0);
              DOUT_OK = 0;
              DoutState = 0;
              LedPgmState = 1;
              LedOkState = 0;
              InitTimer(TIMER_UTIL, 500);
              while (!Timeout(TIMER_UTIL))
                TrigWatchDog();

              do
              {
                TrigWatchDog();
                Key = KeyActive();
                if ((Key == KEY_UP) /*AND !DIN_OPT*/)
                {
                  DoutState = !DoutState;
                  DOUT_OK = DoutState;
                }
                if ((Key == KEY_MAX) /*AND !DIN_OPT*/)
                {
                  LedPgmState = !LedPgmState;
                  SetLed(LED_PGM, LedPgmState);
                }
                if ((Key == KEY_DN) /*AND !DIN_OPT*/)
                {
                  LedOkState = !LedOkState;
                  SetLed(LED_OK, LedOkState);
                }

              }
              while (!Timeout(TIMER_SETUPTIMEOUT) AND Key != KEY_PGM);

              break;

            case SETUP_1: // EEPROM test
              DisplayText("\r\neeprom ", ComBufNo);
              SetLed(LED_PGM, LED_FRQ2);
              do
              {
                TrigWatchDog();
                Ok = 1;

                for (TestNo = 0; TestNo < 10; TestNo++)
                {
                  Key = KeyActive();
                  if (Key == KEY_PGM)
                    break;

                  for (Idx = 0; Idx < MAX_EEPTEST; Idx++)
                    TestDataWr[Idx] = 0x55;
                  WriteEEPROM(TestDataWr, MAX_EEPTEST * TestNo, MAX_EEPTEST);
                  for (Idx = 0; Idx < MAX_EEPTEST; Idx++)
                    TestDataRd[Idx] = 0x00;
                  InitTimer(TIMER_UTIL, 200);
                  while (!Timeout(TIMER_UTIL))
                    TrigWatchDog();
                  EepRd(TestDataRd, MAX_EEPTEST * TestNo, MAX_EEPTEST);
                  if (strncmp((char *) TestDataWr, (char *) TestDataRd, MAX_EEPTEST) != 0)
                    Ok = 0;
                }
                if (Ok)
                  SetLed(LED_OK, 1);
                else SetLed(LED_OK, 0);

              }
              while (!Timeout(TIMER_SETUPTIMEOUT) AND Key != KEY_PGM);

              break;

            case SETUP_2: // MOTOR test
              DisplayText("\r\nmotor og aout ", ComBufNo);
              SetLed(LED_PGM, LED_FRQ2);
              Input = 0;
              do
              {
                TrigWatchDog();
                Key = KeyActive();

                if (Key == KEY_UP)
                {
                  Input = 900;
                  Output = 1023;
                }
                if (Key == KEY_DN)
                {
                  Input = 10;
                  Output = 0;
                }
                if (Key == KEY_MAX)
                {
                  Input = 512;
                  Output = 512;
                }
                GetMotorPos();
                Ventil(Input, 1);
                SetAout(Output);
                ResetOverload();
              }
              while (!Timeout(TIMER_SETUPTIMEOUT) AND Key != KEY_PGM);

              break;

            case SETUP_3: // test af indgang for trykmåling
              DisplayText("\r\ntrykmaaling ", ComBufNo);
              SetLed(LED_PGM, LED_FRQ2);
              do
              {
                TrigWatchDog();
                Key = KeyActive();

                Input = GetSM9541Tryk() - 1000; /* GetAin( AIN_TRYK );*/
                //Input = Avg(Input, 2);
                //Input = GetAin( AIN_TRYK );
                TransmitInt(Input, 0, 1, ComBufNo);
                GetMotorPos();
                Ventil(Input / 12, 1);
                SetAout(Input / 12);
                ResetOverload();
              }
              while (!Timeout(TIMER_SETUPTIMEOUT) AND Key != KEY_PGM);
              break;

            case SETUP_4: // test af indgang for setpunkt
              DisplayText("\r\nsetpunkt input ", ComBufNo);
              SetLed(LED_PGM, LED_FRQ2);
              PCSetpunkt = 0;
              PcStartRx(GLOBAL_COM);
              PcStartRx(LOCAL_COM);

              do
              {
                TrigWatchDog();
                Key = KeyActive();

                if (Setup.RS485Ctl)
                { // RS485
                  if (PcOnline(UPDATE, GLOBAL_COM))
                  {
                    if (PcDataOk(GLOBAL_COM))
                    {
                      if (Led1) SetLed(LED_PGM, 0);
                      else SetLed(LED_PGM, 1);
                      if (PcDataDecode(GLOBAL_COM))
                      {
                        KeyUnlocked = 1;
                        InitTimer(TIMER_SETUPTIMEOUT, SETUP_TIMEOUT);
                      }
                      SetLed(LED_PGM, !Led1);
                    }
                  }
                  Input = PCSetpunkt;
                }
                else
                { // analog input			  
                  Input = GetAin(AIN_SETP);
                }
                GetMotorPos();
                Ventil(Input, 1);
                SetAout(Input);
                TransmitInt(Input, 0, 1, ComBufNo);
                ResetOverload();
              }
              while (!Timeout(TIMER_SETUPTIMEOUT) AND Key != KEY_PGM);
              break;

            case SETUP_5: // Test optional DIN
              DisplayText("\r\n Test DIN ", ComBufNo);
              SetLed(LED_PGM, LED_FRQ2);
              DIN_DIGIN_DIR = 1; // setup for digital indgang
              DIN_DIGIN = 0;
              DOUT_OK = 0;
              do
              {
                TrigWatchDog();
                Key = KeyActive();
                if (DIN_DIGIN)
                {
                  Input = 900;
                  Output = 1023;
                }
                else
                {
                  Input = 10;
                  Output = 0;
                }
                GetMotorPos();
                Ventil(Input, 1);
                SetAout(Output);
                SetLed(LED_OK, Output ? 1 : 0);
                ResetOverload();
              }
              while (!Timeout(TIMER_SETUPTIMEOUT) AND Key != KEY_PGM);
              DIN_DIGIN_DIR = 0; // setup for digital udgang
              DIN_DIGIN = 0;
              DOUT_OK = 0;
              break;

            case SETUP_7: // skriv default data i EEPROM
              DisplayText("\r\ndefault setup ", ComBufNo);
              SetLed(LED_PGM, LED_FRQ2);
              Input = 0;
              do
              {
                TrigWatchDog();
                Key = KeyActive();

                if (Key == KEY_UP)
                {
                  Input = 900;
                  Output = 1023;
                  Setup.RS485Ctl = 1;
                }
                if (Key == KEY_DN)
                {
                  Input = 10;
                  Output = 0;
                  Setup.RS485Ctl = 0;
                }
                GetMotorPos();
                Ventil(Input, 1);
                SetAout(Output);
                ResetOverload();
              }
              while (!Timeout(TIMER_SETUPTIMEOUT) AND Key != KEY_PGM);

              Setup.Signature = EEP_SIGNATURE;


              //WriteSetup();
              break;


            default:;
              }
            DisplayText("  end", ComBufNo);
            SetLed(LED_PGM, 1);
            Motor(MODE_STOP, 100);
          }


        }
        while (!Timeout(TIMER_SETUPTIMEOUT) AND Key != (KEY_UP + KEY_DN));

        DOUT_H_DIS = 0;

        SetLed(LED_PGM, 0);
        SetLed(LED_OK, 0);
        SetAout(0);
        GetMotorPos();
        Ventil(0, 1);

        Motor(MODE_STOP, 100);
        InitTimer(TIMER_SETUPTIMEOUT, 0);
        InitTimer(TIMER_UTIL, 1000);
        while (!Timeout(TIMER_UTIL))
          TrigWatchDog();

      }
    }
  }
  SetLed(LED_OK, 0);
  SetLed(LED_PGM, 0);
}



/*========================================================
Hovedfunktion:
========================================================*/
char AlarmDelayStartet = 0;
char OutScale;
char ModeJusterVentilMin = 0;
char ModeJusterVentilMax = 0;
//signed char TabelIdx;
//int JusterNeutral = 0;
int AinJuster;
char Exit;
char RegOn;
char AinSetpunkt = 0;
//int PresNonScale;

void main()
{
  InitIO();
  InitAout();

  /* Check bypass og testfunktion:
  ------------------------------------*/
  InitTimer(TIMER_UTIL, 500);
  while (!Timeout(TIMER_UTIL))
    TrigWatchDog();
  Key = GetKey();
  if ((Key == BYPASS_MODE) OR(Key == HWTEST_MODE))
  {
    if (Key == HWTEST_MODE)
      TestHardware(1);
    WriteSetup();
    SetLed(LED_PGM, 1);
  }
  else if (ReadSetup())
    SetLed(LED_PGM, 1); // EEPROM data er ok

  while (GetKey())
    TrigWatchDog();

  InitSetup();
  InitAvgVddMon(GetAin(AIN_VDD));

  /* Forsinket opstart:
  ------------------------------------------*/
  InitTimer(TIMER_UTIL, OPSTART_DELAY);
  while (!Timeout(TIMER_UTIL))
  {
    TrigWatchDog();

    /* Init. af midlinger - tryk og setp.:
------------------------------------------------------------*/
    PresNonScale = GetSM9541Tryk();
    PresNonScale = Avg(PresNonScale, 1);
    Tryk = (int) ((PresNonScale - Setup.MinTryk) * Setup.GainTryk + 0.5);
    //Tryk = (int)(((GetSM9541Tryk()  - Setup.MinTryk) * Setup.GainTryk) + 0.5);
    if (Tryk > AIO_FS)
      Tryk = AIO_FS;
    if (Tryk < 0)
      Tryk = 0;
    //Tryk = Avg(Tryk, 1);

    Setpunkt = GetAin(AIN_SETP);
    Setpunkt = AvgSetp(Setpunkt);
    VDDMon = AvgVddMon(GetAin(AIN_VDD));
  }

  PrevSetpunkt = Setpunkt;

  if (Setup.PgmType >= SW_VENTIL2100)
  {
    DIN_DIGIN_DIR = 0; // ventiler - setup for digital udgang
    DIN_DIGIN = 0;
  }
  else
    DIN_DIGIN_DIR = 1; // trykstyring - setup for digital indgang

  SetLed(LED_PGM, 0);
  PcStartRx(GLOBAL_COM);
  PcStartRx(LOCAL_COM);

  while (1)
  {

    // Køre altid denne del uanset type. Der kan principielt være konflikt mellem IO og RS485, men er ikke et problem i praksis.
    TrigWatchDog();
    Key = 0;
    Key = KeyActive();
    CheckKeyCode();

    if (PcOnline(UPDATE, GLOBAL_COM))
    {
      if (PcDataOk(GLOBAL_COM))
      {
        if (Led1) SetLed(LED_PGM, 0);
        else SetLed(LED_PGM, 1);
        if (PcDataDecode(GLOBAL_COM))
        {
          KeyUnlocked = 1;
          InitTimer(TIMER_SETUPTIMEOUT, SETUP_TIMEOUT);
        }
        SetLed(LED_PGM, !Led1);
      }
    }
    if (PcOnline(UPDATE, LOCAL_COM))
    {
      if (PcDataOk(LOCAL_COM))
      {
        if (Led1) SetLed(LED_PGM, 0);
        else SetLed(LED_PGM, 1);
        if (PcDataDecode(LOCAL_COM))
        {
          KeyUnlocked = 1;
          InitTimer(TIMER_SETUPTIMEOUT, SETUP_TIMEOUT);
        }
        SetLed(LED_PGM, !Led1);
      }
    }

    Alarm = 0; // alarm 0-stilles efter afsendelse af ser. data.

    switch ( Setup.PgmType )
    {
      case SW_TRYKREG:
      case SW_VENTIL2100:
      case SW_VENTIL4000:
    
      OutScale = 0;

      VDDMon = AvgVddMon(GetAin(AIN_VDD));
      if (Setup.BackupFunktion != BACKUPFUNC_OFF)
      {
        if (VDDMon < (Setup.PowerFailLimit * 35))
          PowerFail = 1;
        else if ((VDDMon > ((Setup.PowerFailLimit * 35) + 100)) OR(VDDMon >= 1023)) // hysterese 10% af FS
          PowerFail = 0;
      }
      else PowerFail = 0;

      /* Analoge indgange og signal for analog outp.
      Setpunkt lineariseres.
      (Alle interne analoge signaler skaleres til område: 0..1000)
      ------------------------------------------------------------*/
      PresNonScale = GetSM9541Tryk();
      PresNonScale = Avg(PresNonScale, 1);
      Tryk = (int) ((PresNonScale - Setup.MinTryk) * Setup.GainTryk + 0.5);
      if (Tryk < 0)
      {
        Tryk = 0;
        OutScale = 1;
      }
      //Tryk = Avg(Tryk, 1);
      TrykReal = (((float) Tryk * (VentilDef[Setup.PgmType].TrykRealMax - VentilDef[Setup.PgmType].TrykRealMin)) / 1023) + VentilDef[Setup.PgmType].TrykRealMin;
      Tryk = (int) (((float) Tryk * Setup.TrykScale) / 1000 + 0.5);
      if (Tryk > AIO_FS)
        Tryk = AIO_FS;

      /* Analog input indlæses, skaleres (0..1000 / 0,00..10,00V), begrænses og midles:
       ---------------------------------------------------------------------------------------------*/
      AnalogInput = (int) (((GetAin(AIN_SETP) - Setup.MinSetpunkt) * Setup.GainSetpunkt) + 0.5);
      if (AnalogInput > AIO_FS)
        AnalogInput = AIO_FS;
      if (AnalogInput < 0)
        AnalogInput = 0;
      AnalogInput = AvgSetp(AnalogInput);

      AinSetpunkt = 0;
      if (Setup.InternSetpunkt)
        Setpunkt = Setup.TrykSetpunkt;
      else if (PCSetpunktModtaget AND Setup.RS485Ctl)
      {
        if (Setup.Rs485DataType == 0)
          Setpunkt = PCAvgSetp( PCSetpunkt );
        else
        { // ON/OFF mode
          OnOffStatus = ((PCSetpunkt == 0) OR PCEnergyMode) ? 0 : 1;
          Setpunkt = (OnOffStatus == 0) ? Setup.OffSetpunkt : Setup.OnSetpunkt; // ON/OFF setpunkt
        }
      }
      else
      {
        Setpunkt = AnalogInput;
        AinSetpunkt = 1;
      }
      if (PowerFail AND(Setup.BackupFunktion != BACKUPFUNC_OFF))
      {
        if (Setup.BackupFunktion == BACKUPFUNC_CLOSE)
          Setpunkt = 0;
        else if (Setup.BackupFunktion == BACKUPFUNC_OPEN)
          Setpunkt = AIO_FS;
        else Setpunkt = Setup.BackupFunktion; // valgfri spjældstilling 0..1000

      }

      if (Setpunkt > AIO_FS)
        Setpunkt = AIO_FS;
      if (Setpunkt < 0)
        Setpunkt = 0;

      SetpunktLin = Setpunkt;
      VentilTabelPtr = (VentilDef[Setup.PgmType].LinTabel == 1) ? &VentilTabel_1 : &VentilTabel_2;

      switch (Setup.PgmType)
        {
      case SW_TRYKREG:
        //   -------- start trykregulering  -----------

        /* Linearisering analog input (lågepos)  via tabelopslag:
           NB/ ingen trykkompensering - 50Pa søjle i tabel anvendes.
        ----------------------------------------------------------------*/
        if (Setup.LinFunktion == 1)
          AnalogInput = LinVentil(AnalogInput, 0);

        /* check ændring i analog inputsignal (lågepos.):
        -------------------------------------------------------------*/
        if (Timeout(TIMER_INPSAMPLE))
        {
          InitTimer(TIMER_INPSAMPLE, INPUT_SAMPLETID);
          if (((AnalogInput - PrevAnalogInput) > Setup.MaxDeltaSetpunktReg) OR
                  ((PrevAnalogInput - AnalogInput) > Setup.MaxDeltaSetpunktReg))
          { /* inputsignal ændret */
            InitTimer(TIMER_REGDELAY, (long) Setup.TrykRegDelay * 1000);
            if (FirstRegOff)
            {
              AinFirstRegOff = PrevAnalogInput;
              InitTimer(TIMER_REGOFFDELAY, (long) Setup.TrykRegOffDelay * 1000);
              FirstRegOff = 0;
            }
          }
          PrevAnalogInput = AnalogInput;
        }
        AinDelta = AnalogInput - AinFirstRegOff;
        if (!Timeout(TIMER_REGOFFDELAY))
          InitTimer(TIMER_REGDELAY, (long) Setup.TrykRegDelay * 1000);

        /* Regulering af tryk:
        -------------------------------------------*/
        if (!Timeout(TIMER_REGDELAY))
        { // setpunktsignal er ændret
          if (!Timeout(TIMER_REGOFFDELAY))
            RegOn = 1;
          else RegOn = 0;
        }
        else
        {
          RegOn = 1;
          FirstRegOff = 1;
        }

        if (RegOn)
        {
          Trykreg(SetpunktLin);
        }
        else
        {
          GetMotorPos();
          Rampe = MotorPosScale - OUTPUT_NEUTRAL; /* tilpas integrator */
          RegPulsModePrev = RegPulsMode;
          RegPulsMode = 0;
        }

        if (Setup.AoutData == 0)
          Aout = AvgAout(Tryk, 1);
        else Aout = MotorPosScale;

        /* Pulsregulering (hvis indenfor 'grov' neutralzone):
        -----------------------------------------------------*/
        Pulsreg();

        /* Ventilpos.:
        -----------------------------------------------------*/
        if (!RegPulsMode)
        {
          if (Setup.AinPol)
            VentilInputRel = Output - AinDelta;
          else
            VentilInputRel = Output + AinDelta;
          if (VentilInputRel > AIO_FS)
            VentilInputRel = AIO_FS;
          if (VentilInputRel < 0)
            VentilInputRel = 0;

          GetMotorPos();
          if (RegOn OR AinSetpunkt)
            Ventil(Output, 0); // linear regulering
          else
          { // motor følger analog input
            if (Setup.RegOffRelativ)
              Ventil(VentilInputRel, 0);
            else
              Ventil(AnalogInput, 0);
          }
        }

        /* Analog udgang:
        -------------------------------------------------------------*/
        Aout = (int) ((Aout * Setup.GainAout) + Setup.MinAout + 0.5);
        SetAout(Aout);
        break; // -------  end trykregulering  ---------------

      case SW_VENTIL2100:
      case SW_VENTIL4000:
        //   -------- start ventilstyring  -----------

        if (Setpunkt > (int) (Setup.MaxSetpunktVentil * Setup.GainSetpunkt * 1.023 + 0.5)) // Setpunkt er 0..1000 / 0..10.00V / 0..5000m3
          OutScale = 1;

        /*if (PCSetpunktModtaget AND Setup.RS485Ctl)
            Aout = Setpunkt;
        else
            Aout = (int)( (Setpunkt * Setup.GainSetpunkt) + 0.5 );  // Setpunkt 0..10V -> 0..1000 f. Aout
         */
        Aout = Setpunkt; // anvendes ikke
        SetpunktExt = Aout; // anvendes ikke 

        /* Skalering til ventilstørrelse - f.eks:
          50..4000m3 / 0,1..8,0V  -> 0..1023,
        -----------------------------------------------------*/
        if (!PowerFail)
        {
        // Er setpunkt 0, skal det forblive 0 så spjæld lukkes - Selv hvis MinLuftVedMinInput > 0 (Reg #52)
          if ( Setpunkt == 0 )
          {
            SetpunktTabelInput = Setpunkt; // for visning 0..1023
            SetpunktTabelOutput = Setpunkt; // for visning 0..1023
          }
          else
          {
            Setpunkt -= Setup.MinInput;
            SetpunktLin = (int) (Setpunkt * GainSetpunktInput + 0.5);
            if (Setpunkt < 0)
            {
              OutScale = 1;
              Setpunkt = 0;
            }
            Setpunkt = (int) (Setpunkt * Setup.GainSetpunktVentil + 0.5);
            Setpunkt += MinLuftVedMinInput;
            Setpunkt = (int) ((float) Setpunkt * 1023 / 1000 + 0.5); // skalering til 0..1023
            SetpunktTabelInput = Setpunkt; // for visning 0..1023
            // SetpunktExt = Setpunkt;   // test only !!

            /* trykkompensering via tabelopslag:
            -----------------------------------------------------*/
            Setpunkt = LinVentil(Setpunkt, (int) ((float) Tryk * 1023 / 1000 + 0.5));
            // SetpunktExt = Setpunkt;   // test only !!
            SetpunktTabelOutput = Setpunkt; // for visning 0..1023

            Setpunkt = (int) ((float) Setpunkt * 1000 / 1023 + 0.5); // skalering til 0..1000
          }
        }
        else
        { // powerfail
          OutScale = 1;
        }

        /* Check om ønskede luftmængde kan opnåes med det aktuelle diff.tryk
        -----------------------------------------------------------------------*/
        if ((Setpunkt >= 1000/*AIO_FS*/) /*OR (Setpunkt <= 0)*/ OR OutScale)
        { /* for lav diff.tryk. */
          if ((Setup.RS485Ctl != 0) AND(Setup.Rs485DataType != 0) AND PCSetpunktModtaget AND(OnOffStatus == 0))
          { // ON/OFF mode -> ingen alarm ved OFF
          }
          else
          { // variabel               
            SetLed(LED_OK, 0);
            if (!AlarmDelayStartet)
            {
              AlarmDelayStartet = 1;
              InitTimer(TIMER_UTIL, TRYK_DELAY);
            }
            else if (Timeout(TIMER_UTIL))
            {
              Alarm = 1;
            }
          }
        }
        else
        { /* diff.tryk er ok */
          SetLed(LED_OK, 1);
          AlarmDelayStartet = 0;
        }

        if (Setpunkt > AIO_FS)
          Setpunkt = AIO_FS;
        if (Setpunkt < 0)
          Setpunkt = 0;


        /* Funktion for finjustering af ventil min-pos.
        -------------------------------------------------------*/
        if (ModeJusterVentilMin)
        {
          if (Key == KEY_UP)
          {
            if (++Setup.MinVentil > AIO_FS - 2)
              Setup.MinVentil = AIO_FS - 2;
          }
          if (Key == KEY_DN)
          {
            if (--Setup.MinVentil < 0)
              Setup.MinVentil = 0;
          }
          Setup.GainVentil = (float) AIO_FS / (Setup.MaxVentil - Setup.MinVentil);
          //TransmitInt (Setup.MinVentil, 0, 1);
        }

        /* Funktion for finjustering af ventil max-pos.
        -------------------------------------------------------*/
        if (ModeJusterVentilMax)
        {
          if (Key == KEY_UP)
          {
            if (++Setup.MaxVentil > AIO_FS - 2)
              Setup.MaxVentil = AIO_FS - 2;
          }
          if (Key == KEY_DN)
          {
            if (--Setup.MaxVentil < 0)
              Setup.MaxVentil = 0;
          }
          Setup.GainVentil = (float) AIO_FS / (Setup.MaxVentil - Setup.MinVentil);
          //TransmitInt (Setup.MaxVentil, 0, 0);
          //TransmitInt (GetSM9541Tryk(), 0, 1);
        }

        /* Ventilpos.:
        ------------------------------------------------------------------*/
        GetMotorPos();
        /*Setpunkt = 1023 - Setpunkt;*/
        Ventil(Setpunkt, 0);


        /* Analoge udgang:
        ------------------------------------------------------*/
        AoutAirFlow(VentilDef[Setup.PgmType].PgmType);

        /* Alarmudgang:
        ---------------------------------------------------------*/
        DoutState = Alarm;
        if (Alarm)
          DOUT_OK = 1;
        else DOUT_OK = 0;
        break; // -------  end ventilstyring   ---------------

      default:;
        }

      /* Check motordrive overload (reset evt. overload-latch)
      ---------------------------------------------------------*/
      ResetOverload();

      /* Programmeringsfunktioner -
         Jumper aktiv + tast aktiveret:
      ----------------------------------------------*/
      if ((Key >= KEY_PGM) AND KeyUnlocked)
      {
        Motor(MODE_STOP, 100);
        SetLed(LED_PGM, LED_FRQ2);
        SetLed(LED_OK, 0);
        InitTimer(TIMER_UTIL, 500);
        while (!Timeout(TIMER_UTIL))
          TrigWatchDog();
        switch (Key)
          {
        case SETUP_VENTIL_MAX: // #0  Ventil: Finjustering af max ventilstilling, Trykreg: Set regulator puls- og pausetider
          switch (Setup.PgmType)
            {
          case SW_VENTIL2100: // Finjustering af max ventilstilling
          case SW_VENTIL4000:
            if (ModeJusterVentilMin) // Funktion for finjust. af ventilmax afsluttes
              ModeJusterVentilMin = 0;
            else if (ModeJusterVentilMax) // Funktion for finjust. af ventilmax afsluttes
              ModeJusterVentilMax = 0;
            else
            { // Start fin-justering af max ventilstilling
              ModeJusterVentilMax = 1;
            }
            break;

          case SW_TRYKREG: //  Set regulator puls- og pausetider
            do
            { // regulator pulstid
              TrigWatchDog();
              Key = KeyActive();
              if (Key == KEY_UP)
              {
                if (++Setup.RegPulsTid > MAX_PULSTID)
                  Setup.RegPulsTid = MAX_PULSTID;
              }
              if (Key == KEY_DN)
              {
                if (--Setup.RegPulsTid < MIN_PULSTID)
                  Setup.RegPulsTid = MIN_PULSTID;
              }
              Aout = (int) (((long) Setup.RegPulsTid * AIO_FS) / MAX_PULSTID);
              //Aout = (int)( (Aout * Setup.GainAout) + Setup.MinAout + 0.5);
              SetAout(Aout);
            }
            while (Key != KEY_PGM);
            RegPulsTid = Setup.RegPulsTid * 10; /* -> pulstid i msek. */

            SetLed(LED_OK, 1);
            do
            { // regulator pausetid
              TrigWatchDog();
              Key = KeyActive();
              if (Key == KEY_UP)
              {
                if (++Setup.RegPauseTid > MAX_PAUSETID)
                  Setup.RegPauseTid = MAX_PAUSETID;
              }
              if (Key == KEY_DN)
              {
                if (--Setup.RegPauseTid < MIN_PAUSETID)
                  Setup.RegPauseTid = MIN_PAUSETID;
              }

              Aout = (int) (((long) Setup.RegPauseTid * AIO_FS) / MAX_PAUSETID);
              //Aout = (int)( (Aout * Setup.GainAout) + Setup.MinAout + 0.5);
              SetAout(Aout);
            }
            while (Key != KEY_PGM);
            RegPauseTid = Setup.RegPauseTid * 100; /* -> pausetid i msek. */
            break;
          default:;
            }
          break;

        case SETUP_SETP: // #1  Set min. og max. setpunkt input
          do
          { // min setpunkt
            TrigWatchDog();
          }
          while (KeyActive() != KEY_PGM);
          Setup.MinSetpunkt = GetAin(AIN_SETP);

          SetLed(LED_OK, 1);
          do
          { // max setpunkt
            TrigWatchDog();
          }
          while (KeyActive() != KEY_PGM);
          Setup.MaxSetpunkt = GetAin(AIN_SETP);
          break;

        case SETUP_PGMTYPE: // #2  Set programtype
          PrevPgmType = Setup.PgmType;
          do
          {
            TrigWatchDog();
            Key = KeyActive();
            if (Key == KEY_UP)
            {
              if (++Setup.PgmType > (MAX_VENTILDEF - 1))
                Setup.PgmType = MAX_VENTILDEF - 1;
            }
            if (Key == KEY_DN)
            {
              if (--Setup.PgmType < 0)
                Setup.PgmType = 0;
            }

            Aout = (int) (((long) Setup.PgmType * AIO_FS) / MAX_VENTILDEF);
            Aout = (int) ((Aout * Setup.GainAout) + Setup.MinAout + 0.5);
            SetAout(Aout);
          }
          while (Key != KEY_PGM);
          if (PrevPgmType != Setup.PgmType)
            Setup.Rs485Adr = VentilDef[Setup.PgmType].DefRS485Adr;
          break;

        case SETUP_AOUT: // #3  Set min. og max. AOUT
          JusterAout();
          break;

        case SETUP_SETP_VENTIL: // #4  Ventil: Set setpunkt for max ventil ved max tryk,  Trykreg: Set rampetid og regulatorpolaritet
          switch (Setup.PgmType)
            {
          case SW_VENTIL2100: // Set setpunkt for max ventil ved max tryk
          case SW_VENTIL4000:
            do
            {
              TrigWatchDog();
            }
            while (KeyActive() != KEY_PGM);
            Setup.MaxSetpunktVentil = GetAin(AIN_SETP);
            break;
          case SW_TRYKREG: // Set rampetid og regulatorpolaritet
            JusterRampetid();
            break;
          default:;
            }
          break;

        case SETUP_VENTIL: //  #5  Ventilyderstillinger
          /* Ventilmotor tilbage.
             Ventilmotor køres til min. pos.
          ---------------------------------------------------*/
          Setup.MinVentil = DEF_MIN_VENTIL;
          InitTimer(TIMER_UTIL, 2000);
          while (!Timeout(TIMER_UTIL))
          {
            TrigWatchDog();
            GetMotorPos();
            Ventil(Setup.MinVentil, 1);
          }
          Motor(MODE_STOP, 100);
          do
          {
            TrigWatchDog();
            //Tryk = (int)(((GetAin( AIN_TRYK ) - Setup.MinTryk) * Setup.GainTryk) + 0.5);
            Tryk = (int) (((GetSM9541Tryk() - Setup.MinTryk) * Setup.GainTryk) + 0.5);
            if (Tryk > AIO_FS)
              Tryk = AIO_FS;
            if (Tryk < 0)
              Tryk = 0;
            Tryk = Avg(Tryk, 1);
            Aout = (int) ((Tryk * Setup.GainAout) + Setup.MinAout + 0.5);
            SetAout(Aout);

            Key = KeyActive();
            if (Key == KEY_UP)
            {
              StepVentil(1);
              if (++Setup.MinVentil > AIO_FS - 2)
                Setup.MinVentil = AIO_FS - 2;
            }
            if (Key == KEY_DN)
            {
              StepVentil(0);
              if (--Setup.MinVentil < 0)
                Setup.MinVentil = 0;
            }
            ResetOverload();
          }
          while (Key != KEY_PGM);


          /* indlæs min. ventilpos. (potentiometer)
           og sæt max ventilstilling til deafultværdi */
          Setup.MinVentil = GetAin(AIN_FB);
          Setup.MaxVentil = DEF_MAX_VENTIL + Setup.MinVentil;
          InitTimer(TIMER_UTIL, 3000);
          SetLed(LED_OK, 1);

          /* Ventilmotor frem til default max pos. */
          while (!Timeout(TIMER_UTIL))
          {
            TrigWatchDog();
            GetMotorPos();
            Ventil(Setup.MaxVentil, 1);
          }
          Motor(MODE_STOP, 100);

          do
          {
            TrigWatchDog();
            /*Ventil( Setup.MaxVentil, 1 );*/
            Key = KeyActive();
            if (Key == KEY_UP)
            {
              StepVentil(1);
              if (++Setup.MaxVentil > AIO_FS - 2)
                Setup.MaxVentil = AIO_FS - 2;
            }
            if (Key == KEY_DN)
            {
              StepVentil(0);
              if (--Setup.MaxVentil < 0)
                Setup.MaxVentil = 0;
            }
            ResetOverload();
          }
          while (Key != KEY_PGM);

          /* Indlæs potm. stilling:
          ---------------------------------------------------------*/
          Setup.MaxVentil = GetAin(AIN_FB);
          Setup.GainVentil = (float) AIO_FS / (Setup.MaxVentil - Setup.MinVentil);

          break;

        case SETUP_MIN_TRYK: // #6  Min. trykmåling
          InitAvg(GetSM9541Tryk());
          do
          {
            TrigWatchDog();
            Setup.MinTryk = Avg(GetSM9541Tryk(), 0);
          }
          while (KeyActive() != KEY_PGM);
          break;

        case SETUP_MAX_TRYK: // #7  Max trykmåling
          InitAvg(GetSM9541Tryk());
          do
          {
            TrigWatchDog();
            Setup.MaxTryk = Avg(GetSM9541Tryk(), 0);
          }
          while (KeyActive() != KEY_PGM);
          break;

        default:;
          }

        /* Udregn div. gain:
        ------------------------------------------------------------------------------*/
        InitSetup();

        WriteSetup();

        SetLed(LED_PGM, 0);
        SetLed(LED_OK, 0);

        InitTimer(TIMER_UTIL, 1000);
        while (!Timeout(TIMER_UTIL))
          TrigWatchDog();
      }
        break; // SW_TRYKREG, SW_VENTIL2100, SW_VENTIL4000
        
        
      // Regulator only, no motor  
      case SW_TRYK_MODUL_SENSOR:
      case SW_TRYK_MODUL_REG:

//        ReadAlleAin();
        
        /* Regulering:
            skalering af tryksignal,
            skalering af setpunktsignal,
            udregning af fejlsignal,
            opdatering af integrator,
            regulator output.

        (Alle interne analoge signaler skaleres til område: 0..1023)
        ------------------------------------------------------------*/
//915        if (!Setup.RegOn)
        if ( Setup.PgmType == SW_TRYK_MODUL_SENSOR )
          LedOk = 1;
//915        Tryk = (int)(((GetAin( AIN_TRYK, 0 ) - Setup.MinTryk) * Setup.GainTryk) + 0.5);
        Tryk = (int)( ( ( GetSM9541Tryk() - Setup.MinTryk ) * Setup.GainTryk ) + 0.5 );
        
        if (Tryk > AIO_FS)
          {
          Tryk = AIO_FS;
//915          if (!Setup.RegOn)
          if ( Setup.PgmType == SW_TRYK_MODUL_SENSOR )
            LedOk = 0;
          }
        if (Tryk < 0)
          {
          Tryk = 0;
//915          if (!Setup.RegOn)
          if ( Setup.PgmType == SW_TRYK_MODUL_SENSOR )
            LedOk = 0;
          }
        Tryk = Avg(Tryk, 1);        

//915		Setpunkt = (int)(((GetAin( AIN_SETP, 0 ) - Setup.MinSetpunkt) * Setup.GainSetpunkt) + 0.5);
        // tilføjet mulighed fro fast setpunkt fra reg #23
        if ( ( Setup.PgmType == SW_TRYK_MODUL_REG ) AND ( Setup.InternSetpunkt ) )
        {
          Setpunkt = Setup.TrykSetpunkt;
        }
        else
        {
          Setpunkt = (int) ( ( ( GetAin( AIN_SETP ) - Setup.MinSetpunkt ) * Setup.GainSetpunkt ) + 0.5 );
          if (Setpunkt > AIO_FS)
            Setpunkt = AIO_FS;
          if (Setpunkt < 0)
            Setpunkt = 0;
          Setpunkt = AvgSetp(Setpunkt);
        }

        // Kopier data, så de kan hentes med PC tool
        SetpunktLin = Setpunkt;

        if (Timeout(TIMER_SAMPLE))
        {
          InitTimer(TIMER_SAMPLE, SAMPLE_TID);
          
// 915          Afvigelse = Setpunkt - Tryk;
          // nyt i forhold til 915
          if (Setup.RegPol)
          {
            Afvigelse = Setpunkt - Tryk;
          }
          else
          {
            Afvigelse = Tryk - Setpunkt;          
          }
          
          CountSample = SAMPLE_TID / ((float) Setup.Rampetid * 1000);
          if ( ( Afvigelse > TrykNeutral ) OR ( Afvigelse < -TrykNeutral ) )
          {
            Rampe += (float) Afvigelse * CountSample;
//915			    if (Setup.RegOn)
            if (Setup.PgmType == SW_TRYK_MODUL_REG)
              LedOk = 0;
          }
          else /* indenfor neutralzone */
          {
//915			    if (Setup.RegOn)
            if (Setup.PgmType == SW_TRYK_MODUL_REG)
              LedOk = 1;
          }
        }

        if (Rampe >= MAX_RAMPE)
        {
          Rampe = MAX_RAMPE;
//915          if (Setup.RegOn)
          if (Setup.PgmType == SW_TRYK_MODUL_REG)
            Alarm = 1;
        }
        if (Rampe <= -MAX_RAMPE)
        {
          Rampe = -MAX_RAMPE;
//915          if (Setup.RegOn)
          if (Setup.PgmType == SW_TRYK_MODUL_REG)
            Alarm = 1;
        }
        if (Rampe >= 0)
          Output = OUTPUT_NEUTRAL + (int) (Rampe + 0.5);
        else Output = OUTPUT_NEUTRAL + (int) (Rampe - 0.5);

        /* Outputsignal:
          Setup.RegOn = 1  -> regulator output.
                      = 0  -> trykmåling.
        -----------------------------------------------*/
//915        if (Setup.RegOn)
        if (Setup.PgmType == SW_TRYK_MODUL_REG)
          Aout = Output;
        else
          Aout = Tryk;

        /* Justering af rampetid
           (tid konverteres til analog output)
        --------------------------------------------*/
//915        Key = KeyActive();
        if (ModeJusterRampetid)
        {
          if (Key == KEY_UP)
          {
            if (++Setup.Rampetid > MAX_RAMPETID)
              Setup.Rampetid = MAX_RAMPETID;
          }
          if (Key == KEY_DN)
          {
            if (--Setup.Rampetid < MIN_RAMPETID)
              Setup.Rampetid = MIN_RAMPETID;
          }

          Aout = ((long) Setup.Rampetid * AIO_FS) / MAX_RAMPETID;
      }

      /* Analog udgang:
      ------------------------------------------------------*/
      Aout = (int) ((Aout * Setup.GainAout) + Setup.MinAout + 0.5);
      if ( Setup.PgmType == SW_TRYK_MODUL_SENSOR )
      {
        Aout = AvgAout( Aout, 1 );
      }
      SetAout( Aout );

      /* Alarmudgang og OK LED:
      ---------------------------------------------------------*/
      if (Alarm)
        DOUT_OK = 1;
      else 
        DOUT_OK = 0;
      if (LedOk)
        SetLed(LED_OK, 1);
      else
        SetLed(LED_OK, 0);

      /* Programmeringsfunktioner -
         Jumper aktiv + tast aktiveret:
      ----------------------------------------------*/
      /*Key = KeyActive();*/
//915      if ((Key >= KEY_PGM) AND !DIN_PGMEN)
      if ( ( Key >= KEY_PGM ) AND KeyUnlocked )
      {
        SetLed(LED_PGM, 1);
        SetLed(LED_OK, 0);
        switch (Key)
          {
          case SETUP_TRYK_JUSTER_RAMPETID: // on-line justering af rampetid
            ModeJusterRampetid = !ModeJusterRampetid;
            break;

          case SETUP_TRYK_SETP: // Set min. og max. setpunkt input
            do // min. setpunkt
            {
//915              ReadAlleAin();
              TrigWatchDog();
            }
            while (KeyActive() != KEY_PGM);
//915            Setup.MinSetpunkt = GetAin(AIN_SETP, 0);
            Setup.MinSetpunkt = GetAin( AIN_SETP );

            SetLed(LED_OK, 1);
            do // max. setpunkt
            {
//915              ReadAlleAin();
              TrigWatchDog();
            }
            while (KeyActive() != KEY_PGM);
//915            Setup.MaxSetpunkt = GetAin(AIN_SETP, 0);
            Setup.MaxSetpunkt = GetAin( AIN_SETP );
            break;

          case SETUP_TRYK_NEUTRAL: // Set neutralzone i 0,1% step
            do
            {
              TrigWatchDog();
              Key = KeyActive();
              if (Key == KEY_UP)
              {
                if (++Setup.Neutralzone > MAX_NEUTRAL)
                  Setup.Neutralzone = MAX_NEUTRAL;
              }
              if (Key == KEY_DN)
              {
                if (--Setup.Neutralzone < MIN_NEUTRAL)
                  Setup.Neutralzone = MIN_NEUTRAL;
              }

              Aout = (int) (((long) Setup.Neutralzone * AIO_FS) / MAX_NEUTRAL);
              Aout = (int) ((Aout * Setup.GainAout) + Setup.MinAout + 0.5);
              SetAout(Aout);
            }
            while (Key != KEY_PGM);
            TrykNeutral = (int) (((long) Setup.Neutralzone * AIO_FS) / 1000);
            break;

          case SETUP_TRYK_AOUT: // Set min. og max. AOUT
            do
            { // Min. AOUT..........
              TrigWatchDog();
              SetAout(Setup.MinAout);
              Key = KeyActive();
              if (Key == KEY_UP)
                if (++Setup.MinAout > AIO_FS - 2)
                  Setup.MinAout = AIO_FS - 2;
              if (Key == KEY_DN)
                if (--Setup.MinAout < 0)
                  Setup.MinAout = 0;
            }
            while (Key != KEY_PGM);

            SetLed(LED_OK, 1);
            do
            { // Max. AOUT .........
              TrigWatchDog();
              SetAout(Setup.MaxAout);
              Key = KeyActive();
              if (Key == KEY_UP)
                if (++Setup.MaxAout > AIO_FS - 2)
                  Setup.MaxAout = AIO_FS - 2;
              if (Key == KEY_DN)
                if (--Setup.MaxAout < 0)
                  Setup.MaxAout = 0;
            }
            while (Key != KEY_PGM);
            break;

          case SETUP_TRYK_AVG_TRYK: // Set trykmidling i 0,1 sek. step.
            do
            {
              TrigWatchDog();
              Key = KeyActive();
              if (Key == KEY_UP)
              {
                if (++Setup.TrykAvg > MAX_AVG_TRYK)
                  Setup.TrykAvg = MAX_AVG_TRYK;
              }
              if (Key == KEY_DN)
              {
                if (--Setup.TrykAvg < MIN_AVG_TRYK)
                  Setup.TrykAvg = MIN_AVG_TRYK;
              }

              Aout = ((long) Setup.TrykAvg * AIO_FS) / MAX_AVG_TRYK;
              Aout = (int) ((Aout * Setup.GainAout) + Setup.MinAout + 0.5);
              SetAout(Aout);
            }
            while (Key != KEY_PGM);
            AvgNbr = (Setup.TrykAvg * 100) / LOOP_TID; // AvgNbr i antal programgennemløb
            if (AvgNbr <= 0)
              AvgNbr = 1;
            break;

          case SETUP_TRYK_REG: // regulering on / off
            do
            {
              TrigWatchDog();
              Key = KeyActive();
              if (Key == KEY_UP)
//915                Setup.RegOn = 1;
                Setup.PgmType = SW_TRYK_MODUL_REG;
              if (Key == KEY_DN)
//915                Setup.RegOn = 0;
                Setup.PgmType = SW_TRYK_MODUL_SENSOR;

//915              Aout = (Setup.RegOn * AIO_FS);
              if ( Setup.PgmType == SW_TRYK_MODUL_SENSOR )
                Aout = 0;
              else
                Aout = AIO_FS;
              Aout = (int) ((Aout * Setup.GainAout) + Setup.MinAout + 0.5);
              SetAout(Aout);
            }
            while (Key != KEY_PGM);
            break;

          case SETUP_TRYK_MIN_TRYK: // Min. trykmåling
//915            InitAvg(GetAin(AIN_TRYK, 1));
            InitAvg( GetSM9541Tryk() );
            do
            {
              TrigWatchDog();
//915              Setup.MinTryk = Avg(GetAin(AIN_TRYK, 1), 0);
              Setup.MinTryk = Avg( GetSM9541Tryk(), 0 );
            }
            while (KeyActive() != KEY_PGM);
            break;

          case SETUP_TRYK_MAX_TRYK: // Max trykmåling
//915            InitAvg(GetAin(AIN_TRYK, 1));
            InitAvg( GetSM9541Tryk() );
            do
            {
              TrigWatchDog();
//915              Setup.MaxTryk = Avg(GetAin(AIN_TRYK, 1), 0);
              Setup.MaxTryk = Avg( GetSM9541Tryk(), 0 );
            }
            while (KeyActive() != KEY_PGM);
            break;

          default:;
          } // switch Programmering/setup

          Setup.GainSetpunkt = (float) AIO_FS / (Setup.MaxSetpunkt - Setup.MinSetpunkt);
          Setup.GainAout = (float) (Setup.MaxAout - Setup.MinAout) / AIO_FS;
          Setup.GainTryk = (float) AIO_FS / (Setup.MaxTryk - Setup.MinTryk);
          WriteSetup();

          if (!ModeJusterRampetid)
            SetLed(LED_PGM, 0);
          SetLed(LED_OK, 0);

          InitTimer(TIMER_UTIL, 1000);
          while (!Timeout(TIMER_UTIL))
            TrigWatchDog();
        }

        break; // SW_TRYK_MODUL_SENS, SW_TRYK_MODUL_REG
        
      default:
        InitTimer(TIMER_UTIL, 1000);
        while (!Timeout(TIMER_UTIL))
          TrigWatchDog();
        break;

    }
  }
}
