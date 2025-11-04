

#ifndef	_Data_H_
#define _Data_H_


/* Setupdata:
-----------------------------------------------------*/


#define MAX_AOSU        2		/* antal min/max datasæt i 'Setup' */
#define AOSU_CO2        0		/* datasæt index i 'Setup' (RegType) */
#define AOSU_TEMP       1
typedef struct
  {
	char Mode;
	int Min[MAX_AOSU];
	int Max[MAX_AOSU];
	int MinOut;
	int MaxOut;
  } AoutSUType;
  
typedef struct
  {
  	int MinInput;
  	int MaxInput;
  	int MinInputKorr;
  	int MaxInputKorr;
  	int MinDisplay[MAX_AOSU];
  	int MaxDisplay[MAX_AOSU];
  	int SensorReftemp;
  } CO2SUType;
  
typedef struct
  {
  	int Ref;
  	int Offset;
  } TempSUType;

typedef struct
  {
  	char Mode;
  	char Select;
  	int LedLight;
  } DsplType;


typedef int SetpunktType[MAX_AOSU];

typedef struct
  {
  	char Mode;
  	//int Setpunkt[MAX_AOSU];
  	SetpunktType Setpunkt;
  	int Limit[MAX_AOSU];
  	int DinOffset[MAX_AOSU];
  	int SecWindow[MAX_AOSU];
  } RegType;

typedef struct
{
  char ModuleType;
  long Signature;
} tModuleType;


typedef struct 
{
  AoutSUType AoutSU0;
  AoutSUType AoutSU1;
  CO2SUType CO2SU;
  TempSUType TempSU;
  DsplType Dspl;
  RegType Reg;
  int Rs485Adr;
  char DioMode;	
  int DinTO;
  int AlarmDelay;
  char AlarmLyd;
  char Unit;
  char Amode;
	char AccessLevel;
	char EnEnergyMode;
	char DinToggle;
	char ShadowMode;
	int EnergyModeDelay;
	int PirDelay;
	char PressMode;
	int DoutOffDelay;
	int OnDelay;
	int PowerFailLimit;
	char ADgain;
	int AvgNbr;
  long Signature;
} SetupType;


typedef struct 
{
  AoutSUType AoutSU0;
  AoutSUType AoutSU1;
  CO2SUType CO2SU;
  TempSUType TempSU;
  DsplType Dspl;
  RegType Reg;
  int Rs485Adr;
  char DioMode;	
  int DinTO;
  int AlarmDelay;
  char AlarmLyd;
  char Unit;
  char Amode;  
  char AccessLevel;
  int AvgNbr;
  int PowerFailLimit;
  long Signature;
} SetupType_SN947T;


typedef struct 
{
  AoutSUType AoutSU0;
  AoutSUType AoutSU1;
  CO2SUType CO2SU;
  TempSUType TempSU;
	DsplType Dspl;
	RegType Reg;
	int Rs485Adr;
	char DioMode;	
	int DinTO;
	int AlarmDelay;
	char AlarmLyd;
	char AccessLevel;
	char EnEnergyMode;
	char DinToggle;
	char ShadowMode;
	int EnergyModeDelay;
	int PirDelay;
	int PressMode;
	int DoutOffDelay;
	int OnDelay;
    int PowerFailLimit;
	long Signature;
} SetupType_SN947E;
  
  
  typedef struct 
  {
    AoutSUType AoutSU0;
    AoutSUType AoutSU1;
    CO2SUType CO2SU;
    TempSUType TempSU;
    DsplType Dspl;
    RegType Reg;
    int Rs485Adr;
    char DioMode;	
    int DinTO;
    int AlarmDelay;
    char AlarmLyd;
    char AccessLevel;
    char EnEnergyMode;
    char DinToggle;
    char ShadowMode;
    int EnergyModeDelay;
    int PirDelay;
    char PressMode;
    int DoutOffDelay;
    int OnDelay;
    char Unit;
    int PowerFailLimit;
    char ADgain;
    int AvgNbr;
    long Signature;
  } SetupType_SN952;
  
  
/* Måleværdier:
----------------------------------------------------------------------------*/
typedef struct
  {
    int Co2;
    int Temp;
    int Out0Part;
    int Out1Part;
    int Co2Cnt;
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


/*###########################################################################
  Seriel comm. med PC
#############################################################################*/

/* Datastrukturer for datacom. trannsmitter -> PC:
---------------------------------------------------*/
typedef unsigned char PcCsType;
typedef unsigned char PcLngType;

typedef struct
 {
   unsigned char DstAdr;
   unsigned char SrcAdr;
   unsigned char Cmd;
   PcLngType Lng;
 } PcHdrType;				/* comm. data - header */

typedef struct
 {
   PcCsType Cs;
   unsigned char Stop;
 } PcTrlType;				/* comm. data - trailer */


typedef struct
 {
   PcHdrType Hdr;
   SetupType Setup;
   PcTrlType Trl;
 } PcRcvSetupType;		/* comm. buffer for 'Modtag setupdata' (til og fra PC) */

 typedef struct
 {
   PcHdrType Hdr;
   SetupType_SN952 Setup;
   PcTrlType Trl;
 } PcRcvSetupType_SN952;		/* comm. buffer for 'Modtag setupdata' (til og fra PC) */

  typedef struct
 {
   PcHdrType Hdr;
   SetupType_SN947E Setup;
   PcTrlType Trl;
 } PcRcvSetupType_SN947E;		/* comm. buffer for 'Modtag setupdata' (til og fra PC) */

  typedef struct
 {
   PcHdrType Hdr;
   SetupType_SN947T Setup;
   PcTrlType Trl;
 } PcRcvSetupType_SN947T;		/* comm. buffer for 'Modtag setupdata' (til og fra PC) */

 
typedef struct
 {
   PcHdrType Hdr;
   PcMsgDataType MsgData;
   PcTrlType Trl;
 } PcRcvMsgDataType;		/* comm. buffer for 'Modtag måleværdier' */

 typedef struct
  {
  PcHdrType Hdr;
  PcMsgDataExtType MsgData;
  PcTrlType Trl;
  } PcRcvMsgDataExtType; /* comm. buffer for 'Modtag alle måleværdier' (til og fra PC) */

typedef struct
 {
   PcHdrType Hdr;
   unsigned char Status;
   PcTrlType Trl;
 } PcRcvAckType;		/* comm. buffer for 'Modtag ack' */


typedef struct
 {
   PcHdrType Hdr;
   unsigned int DinTO;
   //int Setpunkt[MAX_AOSU];
   SetpunktType Setpunkt;
   PcTrlType Trl;
 } PcRcvSetpunktType;		/* comm. buffer for 'Modtag setpunktdata' (til og fra PC) */


typedef struct
 {
   PcHdrType Hdr;
   int Temp;
   PcTrlType Trl;
 } PcRcvCalTempType;	/* comm. buffer for 'Modtag temp. kalib. data' (fra PC) */


typedef struct
 {
   PcHdrType Hdr;
   int Co2;
   PcTrlType Trl;
 } PcRcvCalCo2Type;		/* comm. buffer for 'Modtag CO2 kalib. værdi' (fra PC) */


typedef struct
 {
   PcHdrType Hdr;
   int MsgData;
   PcTrlType Trl;
 } PcRcvMsgData16Type;		/* comm. buffer for 'Modtag 16 bit måleværdi' */


typedef struct
 {
   PcHdrType Hdr;
   int RegNo;
   int RegData;
   PcTrlType Trl;
 } PcRcvIRegType;		/* comm. buffer for 'modtag / send et 16 bit register' (til / fra PC) */

 
typedef struct
 {
   PcHdrType Hdr;
   int CtlData;
   unsigned char CtlBits;	// oprindelig ikke en del af strukturen (se OutType)
   unsigned char OutType;	// OutType oprindelig int (16bit)
   PcTrlType Trl;
 } PcRcvCtlType;			/* comm. buffer for 'modtag styresignal (r/w) fra PC) */


typedef struct
 {
   PcHdrType Hdr;
   int OutData[3];
   PcTrlType Trl;
 } PcRcvCtlRetType;			/* comm. buffer for 'returner outputdata'  til PC) */

 
/* Ser. comm. buffer:
----------------------------------------------------------------------------------------------*/
#define MAX_COMBUF	81		/* 1 byte større end 'PcRcvSetupType' */

bank3 union
{
	unsigned char IntCom[MAX_COMBUF];		/* com.buffer for seriel com. interruptrutine */  	

  PcHdrType             PcHeader;			/* header - adr, cmd. lng */
  PcRcvMsgDataType      PcRcvMsgData;		/* måledata til PC (svar på 'send måleværdier') */
  PcRcvMsgDataExtType   PcRcvMsgDataExt; /* alle måledata til PC (svar på 'send måleværdier') */
  PcRcvSetupType        PcRcvSetup;			/* Setupdata til PC  (svar på 'send setupdata') */
  PcRcvSetupType_SN952  PcRcvSetup_SN952;			/* Setupdata til PC  (svar på 'send setupdata') */
  PcRcvSetupType_SN947E PcRcvSetup_SN947E;			/* Setupdata til PC  (svar på 'send setupdata') */    
  PcRcvSetupType_SN947T PcRcvSetup_SN947T;			/* Setupdata til PC  (svar på 'send setupdata') */    
  PcRcvAckType          PcRcvAck;			/* ack. til PC (svar på data modtaget fra PC) */
  PcRcvSetpunktType     PcRcvSetpunkt;		/* setpunktdata til PC  (svar på 'send setpunktdata') */
  PcRcvCalTempType      PcRcvCalTemp;		/* temp. kalibreringsdata fra PC */
  PcRcvCalCo2Type       PcRcvCalCo2;		/* CO2 kalibreringsværdi fra PC */
  PcRcvMsgData16Type	PcRcvMsgData16;		/* 16 bit måledata fra PC */ 
  PcRcvIRegType         PcRcvIReg;          /* send / modtag 16 bit register */
  PcRcvCtlType          PcRcvCtl;			/* modtag styresignal, send outputdata retur */
  PcRcvCtlRetType       PcRcvCtlRet;		/* returner outputdata til PC (svar på modtag styresignal) */
} ComBuf;


bank3 signed char TxIdx = 0;
bank3 char TxRdy = 1;
bank3 char TxLng = 0;
bank3 signed char RxIdx = 0;
bank3 char RxRdy = 0;
bank3 char RxErr = 0;
//bank3 char ComStat = 0;
bank3 char RxOn = 0;
bank3 char TxOn = 0;

#endif