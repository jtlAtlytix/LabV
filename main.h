



#ifndef	_Main_H_
#define _Main_H_

#include "data.h"

// defines


#define EEP_SIGNATURE	0x55aa55aaL		/* EEPROM testværdi */

extern char i8SelectDevice;
extern char Out0Part, Out1Part;


//extern SetupType_SN947T Setup_SN947T;
//extern SetupType_SN947E Setup_SN947E;
//extern SetupType_SN952  Setup_SN952;
extern SetupType Setup;

typedef struct
{
    int Data;
} sSlaveData;

extern sSlaveData SlaveData;

extern char LeadingZeroBlank;

extern tModuleType sModuleType;

extern int MsgData[];		

extern char PCMsgData ;

extern char TIMER_PCSETPUNKT;
extern int  Energy;


extern char TIMER_DOUTOFFDELAY;
extern char NySetup;
extern char AfstilLyd;


extern char TavsAlarm;
extern char DoorIndication;
extern char FlowAlarm;
extern char TIMER_UTIL;

extern char cDIOM_IN0;



/*---------------------------------------------
 * Init defines in Combi software
 * Same define is used for different software
 * so we will change them to variabelse
----------------------------------------------*/
/*---------------------------------------------
Defines fra Modtag 16 bit måleværdi fra PC:
-----------------------------------------------*/
#define OFFSET_MASK       0x02	// fra SN947
#define NYSETUP_MASK      0x04	// fra SN947
#define AFSTIL_MASK       0x08	// fra SN947
#define ALARMLYD_MASK     0x10	// fra SN947
#define FLOWALARM_MASK    0x20	// fra SN947
#define DELAY_MASK        0xf0	// info only !!


/* Setup.AccessLevel skal være 0 for aktivering af
   kalib. funktioner (kommando 0x81..) via RS485.
-------------------------------------------------------------*/
#define RX_CALTEMP          0x81	/* telegram: modtag temperaturkalibreringsværdi */
#define RX_CALCO2MIN        0x82	/* telegram: modtag CO2-min. kalibreringsværdi */
#define RX_CALCO2MAX        0x83	/* telegram: modtag CO2-max. kalibreringsværdi */
#define RX_CO2COR           0x84	/* telegram: modtag CO2   korrektionsværdi */
#define RX_SETUP            0x85	/* telegram: modtag setupdata */

#define MIN_CMD             TX_ID		/* min command */
#define MAX_CMD             RX_SETUP	/* max command */
#define CAL_START           RX_CALTEMP	/* start kalibreringskomm. */		




#define TRUE        1
#define FALSE       0
#define AND         &&
#define OR          ||
#define BITAND      &
#define BITOR       |




#define MAX_SDATA       5		/* antal output / displaymuligheder */
#define MAX_AOUTSEL		4		/* outputmuligheder 0..3 */
#define MAX_DSPLSEL		2		/* displaymuligheder 0..1 */



#define SETPUNKT_TIMEOUT	600000	/* max tid for modtagelse af setpunkt fra master - 10 min. */



#define ADCON0_INIT		0x01	/* A/D conv. on  */
//#define ADCON1_INIT		0xdd	/* PIC18F2420: VSS=Vref-, RA3=Vref+ */
								/* NB!  RA1 er analog indgang  !!!!!!!!!!!!!!!! */
#define ADCON1_INIT		0x00	/* PIC18F24K22:  VSS=Vref-, VDD=Vref+ */
#define ADCON2_INIT		0xce	/* right just. A/D acq=2 TAD, Fosc/64 */
								
#define AIN_PRES	0	/* indgang for tryksignal */
#define AIN_DIN		1	/* indgang for digital input - bit */
#define AIN_VDD		17	/* VDD monitorering */

/* Midlingsfunktioner:
-------------------------------------------------------------------*/
#define AVG_TEMP		0
#define AVG_CO2			1
#define AVG_SENTEMP		2

/* div. CO2:
-------------------------------------------------------------------------*/
#define CO2COR_SCALE	100				/* skalering af CO2 korrektionsfaktor */

/* PC kommandoer:
--------------------------------------------------------------------*/
#define TX_ID               0x01	/* telegram: send identifikation */
#define TX_SETUP            0x02	/* telegram: send setupdata */
#define TX_MSGDATA          0x03	/* telegram: send måleværdier */
#define RX_ID               0x04	/* telegram: modtag identifikation */
#define RX_MSGDATA          0x06	/* telegram: modtag måleværdier */
#define RX_ACK              0x08	/* telegram: modtag ack */
#define TX_MSGDATA16        0x09	/* telegram: send måleværdi - 16 bit heltal */
#define RX_MSGDATA16        0x0A	/* telegram: modtag måleværdi - 16 bit heltal */

#define TX_SETPUNKT         0x11	/* telegram: send setpunkter */
#define RX_SETPUNKT         0x12	/* telegram: modtag setpunkter */

#define TX_IREG             0x21    /* telegram: send register (16 bit heltal) */
#define RX_IREG             0x22    /* telegram: modtag register (16 bit heltal) */

#define TX_MSGDATA_EXT      0x30    /* telegram: send alle måleværdier */
#define RX_MSGDATA_EXT      0x31    /* telegram: modtag alle måleværdier */
#define RX_SET_MIN_AIN      0x32    /* telegram: indlæsning af min tryk */
#define RX_SET_MAX_AIN      0x33    /* telegram: indlæsning af max tryk */

#define RX_CTLRW            0x58	/* telegram: modtag styresignal (+ send outputdata) */
#define RX_CTLRET           0x59	/* telegram: modtag outputdata (svar på modtag styresignal) */

#define OUT_CO2       0
#define OUT_TEMP      1
#define OUT_SET       2
#define OUT_REG       3
#define OUT_SENTEMP		4

unsigned char RxData;
unsigned char RxParity;

 /* RS485 kommunikation:
---------------------------------------------------------------------*/


#define MIN_RSADR           1		/* min. RS485 adresse */
#define MAX_RSADR           127		/* max. RS485 adresse */

#define BROADCAST_ADR       255		/* alle svarer på adressen - ingen ack. */	
#define TEST_ADR            254		/* alle svarer på adressen - normal ack. (punkt til punkt komm.) */	
#define DOUT_TXEN           LATAbits.LATA0 // PORTAbits.RA0
#define IOMODE_TXEN         TRISA0

#define PC_ADR              128		/* PC adresse - 0x80 */
#define PCCOM_STOP          0xAA	/* stop char - PC com. */



/*---------------------------------------
Globale definitioner:
-----------------------------------------*/
#define SW_VER          111		// software version x.xx 


#define MAX_AOUT        0x03ff	/* PWM opløsning */
#define MAX_AIN         0x03ff
#define AIO_FS            1023    /* full scale analoge signaler - intern */
#define MIN_DACNT            0		/* min. D/A værdi         */
#define MAX_DACNT        0xFFF	/* max. D/A værdi  - 4095 */
#define MIN_DISPL         -999
#define MAX_DISPL         9999
#define ENERGY_MODE      10000	/* display viser OFF */

#define DIN_KEY_UP        PORTBbits.RB6		/* input f. tast 'Up'  - NB! anvendes ikke ved RS485 driver mont.*/
#define DIN_KEY_DN        PORTBbits.RB7		/* input f. tast 'Down' (pin 1+2 på 5 pol. header) */
#define DIN_KEY_AFSTIL    PORTAbits.RA5		/* input for tast 'Afstil' */
#define DIN_PRESSOSTAT    PORTAbits.RA2		/* input for pressostat - NB!! dummy */
#define DIN_DIGINP        PORTAbits.RA1		/* input digital input (active low) */

#define KEY_AFSTIL        3		/* tast 'Afstil' */
#define KEY_UP            2		/* tast 'Up' */
#define KEY_DN            1		/* tast 'Down' */
#define KEY_DOUBLE        KEY_UP+KEY_DN				/* tast UP og DN aktiveret samtidig */

#define KEY_AFSTIL_CNT    13		/* tast 'Afstil' */
#define KEY_UP_CNT        12		/* tast 'Up' */
#define KEY_DN_CNT        11		/* tast 'Down' */
#define KEY_DOUBLE_CNT    KEY_UP_CNT+KEY_DN_CNT				/* tast UP og DN aktiveret samtidig */

#define REPEAT_DELAY_KORT   2000  		// delay for detektering af vedvarende aktivering: 2 sek
#define REPEAT_DELAY_LANG   10000  		// delay for detektering af vedvarende aktivering: 10 sek


/* Menutekster:
 * xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
---------------------------------------------------------------------------*/
#define TEXT_LNG		4		/* antal char (digit) i displaytekster */
#define MAX_SETUP		8		/* antal indgange i hovedmenu */
#define MIN_SETUPFUNC	0		/* første funktionskode */
#define MAX_SETUPFUNC	41		/* antal funktionskoder */


/* Display modes m.v.
--------------------------------------------------------------------------------------------*/

#define MAX_PREFIX_SN947T     5
#define MAX_PREFIX_SN947E     3
#define MAX_PREFIX_SN952      4

#define MAX_PREFIX            5

#define CA0					LATCbits.LATC0 //PORTCbits.RC0		/* fælles anode */
#define CA1					LATCbits.LATC1 //PORTCbits.RC1		/* fælles anode */
#define CA2					LATAbits.LATA7 //PORTAbits.RA7		/* fælles anode */
#define CA3					LATAbits.LATA6 //PORTAbits.RA6		/* fælles anode */
#define CA4					LATCbits.LATC2//  PORTCbits.RC2		/* fælles anode */

#define SW_AMODE     		LATAbits.LATA2 //       PORTAbits.RA2       /* Control analog mode */

#define MIN_LIGHT           5		/* min LED light */
#define MAX_LIGHT           20		/* max LED light */
#define DEFAULT_LIGHT       15		/* default LED light */
#define TEMP_DPPOS          1		/* DP pos. temperaturvisning */

#define TEXT_TIME           1000	/* tid for visning af text for dataindtastning */
#define SETUP_TIMEOUT       10000	/* timeout for setupfunktioner */
#define SETUPAO_TIMEOUT     10000	/* timeout for analog outp. setupfunktioner */
#define DISPLAY_TIMEOUT     120000	/* tid før display slukker ved auto off displaymodes */

#define MAX_DM				6		/* antal display modes */
#define LAST_DMON			2		/* sidste mode med konstant tændt display */

#define DM_SELON			0		/* display mode: valgfri visning - altid on */
#define DM_CO2ON			1		/* display mode: CO2 visning - altid on */
#define DM_TEMPON			2		/* display mode: temp. visning - altid on */
#define DM_SELOFF			3		/* display mode: valgfri visning - forsinket sluk */
#define DM_CO2OFF			4		/* display mode: CO2 visning - forsinket sluk */
#define DM_TEMPOFF		5		/* display mode: temp. visning - forsinket sluk */




/* Setupkode:
---------------------------------------------------------*/
#define KODE1		5		/* adgangskode for setup  */
#define KODE2		7		/* adgangskode for setup  */
#define KODE3		9		/* adgangskode for setup  */
#define KODE4		11		/* adgangskode for setup  */
#define KODE5		13		/* adgangskode for setup  */

#define SETUP_SETPUNKT	0		/* setupfunktion for alarmsetpunkt */
#define SETUP_LIMIT     23		/* setupfunktion for alarmgrænse */
#define SETUP_OPT1      23		/* setupfunktion for  */
#define SETUP_OPT2      23		/* setupfunktion for  */
#define SETUP_OPT3      23		/* setupfunktion for  */


/* LEDs og buzzer:
---------------------------------------------------------*/
#define LED_RED       0		/* LED  STOP */
#define LED_GREEN     1		/* LED  OK */

#define LED_OFF     	0   	/* LED slukket */
#define LED_ON      	1   	/* LED med konstant lys */
#define LED_BLINK    	2   	/* LED med blinkfrekvs */
#define BUZZER_ON       1
#define BUZZER_BLINK	2


/* Moduletyper:
-------------------------------------------------------------------*/
#define MAX_MODULETYPE  4

#define SW_SN947_E      0
#define SW_SN947_T      1
#define SW_SN952        2
#define SW_SN947_D      3  // SW_SN947_D = SW_SN947_T, "D" is the digital version get and send values on RS485 


/* Midlingsfunktioner:
-------------------------------------------------------------------*/
#define AVG_TEMP		0
#define AVG_CO2			1
#define AVG_SENTEMP		2



/* Regulatormodes:
----------------------------------------------------------------------*/
#define MAX_REGMODE		5		/* antal regulatormodes */

#define REGM_OFF      0		/* ingen regulering */
#define REGM_CO2      1		/* CO2 regulering */
#define REGM_CO2TEMP	2		/* CO2 og temperaturregulering */
#define REGM_TEMP     3		/* temperaturregulering */
#define REGM_TEMPCO2	4		/* Temperatur og CO2 regulering */


/* ON / OFF valg:
----------------------------------------------------------------------*/
#define MAX_ONOFFMODE	2		

#define OFF		0
#define ON		1

/* Din tiogglemodes:
----------------------------------------------------------------------*/
#define MAX_TOGGLEMODE  5		

#define TOGGLEMODE_OFF		0   // Ikke toggle mode (timer 27 i sek.)
#define TOGGLEMODE_ON		1   // Toggle mode  (timer 27 i sek.)
#define TOGGLEMODE_OFFL     2   // Ikke toggle mode (timer 27 i min.)
#define TOGGLEMODE_ONL      3   // Combi ON og OFFL mode (timer 27 i min.)
#define TOGGLEMODE_DRIFT    4   // I combi mode, altid i drift

/* Enable energimode (tillad fjern-sluk):
----------------------------------------------------------------------*/
#define MAX_ENENERGIMODE	2		

//AK: gentages
//#define OFF		0
//#define ON		1

/*  Power fail:
------------------------------------------------------*/
#define VDD_9V		9  //292
#define VDD_12V		12 //410
#define VDD_15V		15 //507
#define VDD_20V		20 //690
#define VDD_21V		21 //
#define VDD_24V		24 //837


#define POWER_FAIL	VDD_15V


/* AD conv. gain:
------------------------------------------------------*/
#define MAX_ADGAIN	4

#define ADGAIN_1X	0
#define ADGAIN_2X	1
#define ADGAIN_4X	2
#define ADGAIN_8X	3


/* Kalibreringsfunktioner:
-------------------------------------------------------------------------*/
#define CALIB_CODE		22		/* adgangskode til kalib. data */

/* Digital input/output modes:
----------------------------------------------------------------------*/
#define DOUT_ALARM      LATAbits.LATA4 // PORTAbits.RA4		/* digital udgang (ALARM) */
#define DOUT_BUZZER     LATAbits.LATA3 // PORTAbits.RA3		/* buzzer */


#define MAX_DIOMODE_SN947E    11

#define MAX_DIOMODE           10		/* antal modes for digital input */


//#define LAST_DIOMIN		3		/* sidste mode som input */



#define DIOM_OFF_SN947E             0		/* digital input/output: ingen funktion */
#define DIOM_INALARM_SN947E         1		/* digital input: alarmvisning */
#define DIOM_INTAVS_SN947E          2		/* digital input: tavs alarm */
#define DIOM_IN0_SN947E             3		/* digital input: start / stop punktsug */
#define DIOM_INPOWEROK_SN947E       4       // //TODO: AK SW_SN947_E case 4
#define DIOM_INLOW_SN947E           5		/* digital input: sænkning af output m. offset */
#define DIOM_INHIGH_SN947E          6		/* digital input: forøgelse af output m. offset */
#define DIOM_INSETPINP_SN947E       7		/* digital input: setpunkt sættes = input */
#define DIOM_INSETPINPL_SN947E  	8		/* digital input: (DIN =  0V) setpunkt sættes = input */
#define DIOM_OUTON_SN947E   		9		/* digital output: udgang aktiveres (+24V) for stigende signal (Din: start punktsug) */
#define DIOM_OUTOFF_SN947E  		10		/* digital output: udgang deaktiveres (0V) for stigende signal (Din: start punktsug) */



#define DIOM_OFF              		0		/* digital input/output: ingen funktion */
#define DIOM_INALARM              	1		/* digital input: alarmvisning */
#define DIOM_INTAVS             	2		/* digital input: tavs alarm */
#define DIOM_IN0              		3		/* digital input: start / stop punktsug */
#define DIOM_INLOW            		4		/* digital input: sænkning af output m. offset */
#define DIOM_INHIGH            		5		/* digital input: forøgelse af output m. offset */
#define DIOM_INSETPINP          	6		/* digital input: setpunkt sættes = input */
#define DIOM_INSETPINPL            	7		/* digital input: (DIN =  0V) setpunkt sættes = input */
#define DIOM_OUTON          		8		/* digital output: udgang aktiveres (+24V) for stigende signal (Din: start punktsug) */
#define DIOM_OUTOFF            		9		/* digital output: udgang deaktiveres (0V) for stigende signal (Din: start punktsug) */





//#define DIOM_INP         DIOM_INSETPINPL		/* sidste inputmode - resten er outputmodes */
#define REL_HYST          10		/* relæhysterese i % */
#define DIN_TIMERSCALE    1000	/* Setup.DinTO er i hele sek. */
#define DIN_TIMERSCALEL   60000	/* Setup.DinTO er i hele min. */ //AK: SN952


/* Modes for pressostatindgang:
 * AK: SN947E
------------------------------------------------------*/
#define PRESSMODE_OFF           0
#define PRESSMODE_LOWALARM      1
#define PRESSMODE_HIGHALARM     2

/* Modes for valg af input:
 * AK: SN952
------------------------------------------------------*/
#define MAX_INPUTMODE				4

#define INPUTMODE_RS485				0
#define INPUTMODE_PRESSLOALARM		1
#define INPUTMODE_PRESSHIALARM		2
#define INPUTMODE_FLOWINPUT			3

#define TIMER_RXTIMEOUT       0	/* timer for timeout ved modtagelse af RS485 data */
								/* NB! spec. timer for int.rutine - skal være nummer 0 !!! */

char TIMER_UTIL          = 1;		/* generel timer */
char TIMER_REPEAT        =	2;       /* timer for tastgentagelse */
char TIMER_DISPLAY       = 3;		/* timer for udkobling af display */
char TIMER_SETUP         = 4;		/* timer for udkobling af setupfunktioner */
char TIMER_RAMPE         = 5;		/* timer for div. rampe / delayfunktioner */
char TIMER_TASTKODE      =	6;		/* timer for kodeindtastning */
char TIMER_ALARM         = 7;		/* timer for alarmforsinkelse */
char TIMER_ONDELAY       =	8;		/* timer for alarmforsinkelse ved start punktsug */
char TIMER_OFFDELAY      =	9;		/* timer for forsinkelse af energimode / OFF */
char TIMER_DOUTOFFDELAY  = 10;		/* timer for forsinkelse af dout v. OFF */
char TIMER_ENERGI        = 11;		/* timer for alarm inden energimode */
char TIMER_PCSETPUNKT    = 12;		/* timer for overvågning af PC-kommunikation */



//functions

int GetAin (unsigned char Kanal);
int xGetAin (unsigned char Kanal);
void TrigWatchDog(void);
char InitSetup( void );
void WriteSetup(void);

void InitTimer( char No, long Tid );
char Timeout( char No );
void InitAvg ( int InitData, char Ch );
int Avg (int InData, char Ch, char Res, char FilterOn);


int GetAinMCP(void);
int GetRoomTemp(void);

char GetRegType( void );
char GetAoType( char Ch );
void SetLedLight(void);
char ADmcpOk(void);

extern int GetOutputValue();
extern int GetDisplayData();

void EepPutString(unsigned char *str, unsigned int Number, unsigned int Adr);

#endif