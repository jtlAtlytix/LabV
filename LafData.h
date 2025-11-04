/* Setupdata:
-----------------------------------------------------*/
#define MAX_AIN     10
#define MAX_FLOW    8
#define AOUT_NBR		4		/* antal analoge udgange */

typedef struct
  {    
    int Rs485Adr;           // register # 0
    int AinNbr;             // register # 1
    int FlowNbr;            // register # 2
    int OffsetA3;           // register # 3
    int AlarmDelay;         // register # 4
    
    int FlowLim[MAX_FLOW];  // register # 5, 6, 7, 8, 9, 10, 11, 12
    int FlowAuto[MAX_FLOW]; // register # 13, 14, 15, 16, 17, 18, 19, 20
    int FlowRampeTid;       // register # 21
    int FlowSetpunkt;       // register # 22
    int FlowNeutralZone;    // register # 23
    int FlowRegEnable;      // register # 24
    int PirEnable;          // register # 25
    int FlowRampePart;      // register # 26
    
    int TrykRegDelay;       // register # 27
    int DoorDelay;          // register # 28
    int TrykRegEnable;      // register # 29    
    int TrykSpringPos;      // register # 30    
    int TrykSpringEnable;   // register # 31    

    int PanelEnable;        // register # 32    
    int OffsetDinEnable;    // register # 33        
    int MinOutUdsug;        // register # 34        
    int LysToggle;          // register # 35
    int DioX2Active;        // register # 36
    int SumBox;   		    // register # 37
    int A1AlarmNiveau;      // register # 38
    int FlowModul8Ch;		// register # 39
    int FlowAlarmBlitz;		// register # 40
    int PSAlarmBuzzer;		// register # 41
    int PSAlarmDelay;       // register # 42
    int A1AlarmEnable;      // register # 43
    int DriftRel;           // register # 44    Relæ C1/C2 funktion
    int OffsetA1TilA3;      // register # 45
    int AntalPosOffset;		// register # 46
    int OffsetA1;           // register # 47
    int OffsetA2;           // register # 48
    int OffsetA4;           // register # 49
    int A4OffMin;			// register # 50
    int OffsetScale1;       // register # 51
    int OffsetScale2;       // register # 52
    int OffsetScale3;       // register # 53
    int OffsetScale4;       // register # 54
    int OffsetScale5;       // register # 55
    int PowerUpDrift;       // register # 56
    int OffsetLysEnable;    // register # 57
    int PIRinverteret;      // register # 58
    int AlarmRel;      		// register # 59
    int FlowInputA1;		// register # 60
    int OffsetScale6;       // register # 61
    int OffsetScale7;       // register # 62
    int AntalFlowOffset;    // register # 63
    int OffsetA3Off;        // register # 64        
    int SumAlarmBlitz;		// register # 65
    int OffsetScale8;       // register # 66
    int A1Rumsug;			// register # 67
    int DoutEnable;			// register # 68
    int ExtBuzzerX2_34;		// register # 69
    int BalanceX1_33;		// register # 70
    int PsugOkX1_32;		// register # 71
    int BalanceSetp;		// register # 72
    int LaageMax;			// register # 73
    int SwVer;				// register # 74
    int MinAinRumsug;		// register # 75
    int MaxAinRumsug;		// register # 76
    int OffsetA1Enable;		// register # 77
    int OffsetA2Enable;		// register # 78
    int OffsetA3Enable;		// register # 79
    int OffsetA4Enable;		// register # 80
    int MaxFlowregRampe;	// register # 81
    int FlowregSetKor;		// register # 82
    int A2Rumsug;			// register # 83    
    int AoutSumAntal[AOUT_NBR];	// register # 84,85,86,87    
    int PIRdelay;			// register # 88    
    int PIRreduktion;		// register # 89    
    int AoutSumStart[AOUT_NBR];	// register # 90,91,92,93    
	int Blitz1FlowStart;	// register # 94
	int Blitz1FlowAntal;	// register # 95
	int Blitz2FlowStart;	// register # 96
	int Blitz2FlowAntal;	// register # 97
	int Blitz1Mode;			// register # 98
	int Blitz2Mode;			// register # 99
	int HighSpeedSetp;		// register # 100
    int MAXdelay;			// register # 101
	int Blitz3FlowStart;	// register # 102
	int Blitz3FlowAntal;	// register # 103
	int Blitz4FlowStart;	// register # 104
	int Blitz4FlowAntal;	// register # 105
	int Blitz3Mode;			// register # 106
	int Blitz4Mode;			// register # 107
	int CtsMode;			// register # 108
	int PS1timeout;			// register # 109
	int PS2timeout;			// register # 110
	int PS3timeout;			// register # 111
	int PS4timeout;			// register # 112
	int PSToggle;			// register # 113
	int TavsAlarmAktiv;		// register # 114
	int OffsetRampetid;		// register # 115
	int RumsugScale;		// register # 116
	
	int StartSerPanel;		// register # 117
	int AntalSerPanel;		// register # 118   // antal SN947/952 slaver med punktsugsstyring
	int EnergiPanel;		// register # 119
	int EnergiModeDelay;            // register # 120
	int StinkskabAndel;		// register # 121
	int EnergipanelMax;		// register # 122
	
	int MBA3Scale;			// register # 123
	int MBA4Scale;			// register # 124
	int Rum1TrykSetp;		// register # 125
	int Rum1LuftSetp;		// register # 126
	int Rum2TrykSetp;		// register # 127
	int Rum2LuftSetp;		// register # 128
	int TrykFunk;			// register # 129
	int Ver1020SerPanel;            // register # 130
	int OffsetScalePir;		// register # 131
	int ModbusBaudrate;		// register # 132
	int MBA3Offset;			// register # 133
	int MBA4Offset;			// register # 134
	int Dspl955Name[8];		// register # 135,136,137,138,139,140,141,142
	int AntalSerStyring;            // register # 143   // antal 937 slaver
	int AntalSerTrykStyring;	// register # 144   // antal SN949 slaver med trykstyring - anvendes ikke
	int RS485AdrMB;         	// register # 145
	int AntalSerSpjldStyring;	// register # 146   // antal SN949 slaver med spjældstyring - anvendes ikke - nu midlertidig anable individuelle BACNET grupper (8)
	int AntalSerTrykVisning;	// register # 147   // antal SN947/952 slaver med trykvisning
	int AntalSerAlarmPanel; 	// register # 148   // antal SN955 alarmpanel
	int MBA3OffsetMin;		// register # 149
	int MBA3OffsetMax;		// register # 150
    int RumPirInverteret;		// register # 151
    int MaxLugeflytReg;		// register # 152
    int LugeFlytSpring;		// register # 153
    int PsugOffsetScale1;		// register # 154
    int PsugOffsetScale2;		// register # 155
    int PsugOffsetScale3;		// register # 156
    int PsugOffsetScale4;		// register # 157
    int PsugOffsetScale5;		// register # 158
    int PsugOffsetScale6;		// register # 159
    int PsugOffsetScale7;		// register # 160
    int PsugOffsetScale8;		// register # 161
    int PsugOffsetA1Enable;		// register # 162
    int PsugOffsetA2Enable;		// register # 163
    int PsugOffsetA3Enable;		// register # 164
    int PsugOffsetA4Enable;		// register # 165
    int StinkSkabScale;         // register # 166
    int IblScale;               // register # 167
    int LysSlukPuls;            // register # 168   // lyssluk pulslængde ved lysrelæ ikke toggle.
    int MMPause;                // register # 169   // Mastermode pausetid i min.
    int MBRumPirDelay;          // register # 170   // MODBUS RumPir timeout i sek.
    int MBRel;                  // register # 171   // MODBUSrelæ - anvendes ikke mere !!!!  nu midlertidig Bacnet device id x 10000
    int A1MinOut;               // register # 172   // A1 min. output
    int A2MinOut;               // register # 173   // A2 min. output
    int RumsugSignal;           // register # 174   // rumsug signal
    int RumsugOffset;           // register # 175   // rumsug offset
    int LugePosDrift;           // register # 176   // lugepos. for drift drift aout-on
    int AinNoTemp;              // register # 177   // Analog input for temperaturmåling
    int X1RelMode;              // register # 178   // Relæ X1 funktion
    int X2RelMode;              // register # 179   // Relæ X2 funktion
    int TrykAlarmDelay;         // register # 180   // Trykalarmforsinkelse
    int MBAoutMin;              // register # 181   // AoutxMin ved MODBUS drift = 0
    int FlowInputA1Min;         // register # 182   // Flow input #x til A1 - min.
    int FlowInputA1Max;         // register # 183   // Flow input #x til A1 - max.
    int A3OutMax;               // register # 184   // A3 max output (indblæsning).
    int EnergiModeOffsetAir;    // register # 185   // Energimode offset luftmængde i m3.
    int OffsetAirPrV;           // register # 186   // Offsetluftmængde pr. V (100 cnt) i m3.
    int GasDetectType;          // register # 187   // Gasdetektor 1, 2 gastype: ch2,  ch 1
    int SerPsug949Nbr;          // register # 188   // Antal serielle SN949 ON/OFF PsugAlarm (i stedet for SN952)
    int FlowAlarmUdrift;        // register # 189   // Flowalarm mode (ikke aktiv eller aktiv ved Drift = 0) 
    int MinAinTempMB;           // register # 190   // Temp. måling via AinX.  min skalering for MB307
    int MaxAinTempMB;           // register # 191   // Temp. måling via AinX.  max skalering for MB307
    int BacNetDeviceID;         // register # 192   // BACnet device ID ( object instance)
    int RS485AdrBACnet;       	// register # 193   // BACnet RS485 adresse (MAC adresse)
    int BACnetBaudrate;         // register # 194   // BACnet baudrate
    int A1AntalSP;              // register # 195   // Antal spjæld på A1 ( adr. 100..109 )
    int A2AntalSP;              // register # 196   // Antal spjæld på A2 ( adr. 110..119 )
    int A3AntalSP;              // register # 197   // Antal spjæld på A3 ( adr. 120..127 )   128 reserveret til master
    int A4AntalSP;              // register # 198   // Antal spjæld på A4 ( adr. 130..139 )  
    int TSAntalSP;              // register # 199   // Antal trykstyrede spjæld ( adr. 90..94, 95..99 ) (erstatter 144)
    int SSKAntal;               // register # 200   // Antal stinkskabe.    
    int RVDAntal;               // register # 201   // Antal 'rum værdier' (enkeltværdier).
    int BacNetVal[10];          // register # 202..211   // BACnet object 1..10 data (MODBUS Reg.)
    int Com2Master;             // register # 212   // Mastermode på COM2 (i stedet for modbus)
    int MBReg310Offset;         // register # 213   // offset for MBreg. 310
    int MBReg310Gain;           // register # 214   // Gain for MBreg 310 x.xxx  gg
    int MBReg312Offset;         // register # 215   // offset for MBreg. 312
    int MBReg312Gain;           // register # 216   // Gain for MBreg 312 x.xxx  gg
    int InDigSignalMask;        // register # 217   // X1 og X2 digital input signal masking for setting relay( RELFUNC_OFFSET )
    int BusSignalMask;          // register # 218   // Bus data masking for setting relay( RELFUNC_OFFSET )
    int OffsetRampetidLuk;  		// register # 219
    int MBHDriftMaskReg;        // register # 220   // Maske til de første 16 panel enheder 26...
    int MBCombiTypeAlCnt;          // Register # 221  Værdi: enere angiver antal kemiskabe med Combi, tiere angiver antal sugebokse, hundrede andre og resten betragtes som PSUG
    int MBSSSDriftMaskReg;        // register # 222   // Maske til visning af Seriel Stinkskabs drift på modbus 106, som reg 220
    int Relay1Follow;              // Register #223 // Mulighed for at relæ 1 følger anden funktion 0:normal, 1:følg relæ 2, 3:følg X1 (#178), 4:følg X2 (#179)
  } RegType;


  
typedef struct
  {
	int Min;	
	int Max;
	float Gain;    
  } AinScaleType;

typedef struct
  {
	float Gain;    
  } AinTempScaleType;

typedef struct
  {
	int Min;	
	int Max;
	float Gain;    
  } SumScaleType;
  
typedef struct
  {
	int Offset;	
	char Gain;
  } FlowScaleType;

typedef struct
  {
    AinScaleType AinScale[MAX_AIN];
    int AinLimit[MAX_AIN];
    AinTempScaleType AinTempScale;
    SumScaleType SumScale[AOUT_NBR];
    FlowScaleType FlowScale[MAX_FLOW];
	int MinAout0;
	int MaxAout0;
    float GainAout0;
	int MinAout1A;
	int MaxAout1A;
    float GainAout1A;
	int MinAout1B;
	int MaxAout1B;
	float GainAout1B;
	int MinAout2;
	int MaxAout2;
	float GainAout2;
	int MinAout3;
	int MaxAout3;
	float GainAout3;
    float AinTempScaleGainMB;
	char AccessLevel;
	//int SwVer;
  } SetupType;  /* 205 bytes */
  

typedef struct
  {
    union
      {
        RegType Reg;
        int RegTab[];    // Registre - som tabel
      } Setup;
    char Dummy;
  } SystemSetupType;  // 

/* Måleværdier:
----------------------------------------------------------------------------*/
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
    short int Flow[4];
    short int Setup[2];
    short int DIO[2];
  } PcMsgDataExtV1Type;	// anvendes ikke mere - kun info!!

typedef struct
  {
    short int Ain[10];
    short int Aout[4];
    short int Flow[8];
    short int Setup[2];
    short int DIO[2];
    short int Option[4];
  } PcMsgDataExtType;
    
typedef struct
  {
    int ProtocolVer;
    int X12;
    int Relay;
    int SSKinput[10];
    int EnergiPanOutputValue;
    int TrykvisPanInputValue;
    int Setpunkt;
    int door;
    int LydAfstilStatus;
    int MBRumsugSignal;
    int MBBitData;
    int MB206;
    int MB310;
    int MB312;
    int X2X1IOmode;
  } PcMsgDataServiceType;

#define NO_DATA -125    /* illegal korrektionsdata-værdi */

typedef struct
  {
    int SwType;
    int SwVariant;
    int SwVersion;
    int Hardware;
    int SerNo;
    int Option1;
    int Option2;
  } IdType;

/*-------------------------------------------------------------
MODBUS definitioner:
---------------------------------------------------------------*/
#define FC_READ_HOLDING_REGS	0x03	// function codes:
#define FC_WRITE_HOLDING_REG	0x06	// function codes:

#define MBSTART_HRWRITE         31      // 1. index der må skrives
#define MBEND_HRWRITE           32      // 1. index der ikke må skrives

#define MBSTART_HRREAD          0       // 1. index der må læses
#define MBEND_HRREAD            935     // 1. index der ikke må læses


#define MBSTART_HOLDINGREGS1    100 // 1. public adresse i gruppe 100
#define MBSTART_HOLDINGIDX1     0   // 1. index i intern RAM, i gruppe 100
#define MBEND_HOLDINGREGS1      118 // DummyEnd100; // sidste public adresse i gruppe 100
#define MBSTART_HOLDINGREGS2	200
#define MBSTART_HOLDINGIDX2     19
#define MBEND_HOLDINGREGS2      217 // DummyEnd200;
#define MBSTART_HOLDINGREGS3	300
#define MBSTART_HOLDINGIDX3     37
#define MBEND_HOLDINGREGS3      314 // DummyEnd300;
#define MBSTART_HOLDINGREGS4	400
#define MBSTART_HOLDINGIDX4     52
#define MBEND_HOLDINGREGS4      429 // DummyEnd400;
#define MBSTART_HOLDINGREGS5	500
#define MBSTART_HOLDINGIDX5     412
#define MBEND_HOLDINGREGS5      779


// For MOD bus registre gruppe 400 opdelt og kan læses fra 800
#define MBSTART_HOLDINGREGS_AL_KEMISKAB  800
#define MBSTART_HOLDINGREGS_AL_SUGEBOKS  810
#define MBSTART_HOLDINGREGS_AL_ANDET     820
#define MBSTART_HOLDINGREGS_AL_PSUG      830
#define MBEND_HOLDINGREGS8      859 // DummyEnd800 10+10+29
  
// For MOD bus registre efter ny opdeling
#define MBSTART_HOLDINGREGS_A1  1000
#define MBSTART_HOLDINGREGS_A2  2000
#define MBSTART_HOLDINGREGS_A3  3000
#define MBSTART_HOLDINGREGS_A4  4000
#define MBSTART_HOLDINGREGS_PSUG  5000
#define MBSTART_HOLDINGREGS_LAF  6000
#define MBSTART_HOLDINGREGS_SSK  7000
  
//#define START_RVDPOS            240     // startpos. for RVD i MBREG500 (MBreg 500+240=740))
  
#define MBSTART_SYSTEMREGS	40000   // 1. publig adresse i systemregistre
#define MBSTART_SYSTEMIDX	82      // 1. index i intern RAM,  i systemregistre
#define MBEND_SYSTEMREGS	40319   // sidste adresse: (10 styringer * 4 kanaler * 8 registre) + public startadresse = (10 * 4 * 8) + 40000 = 40319
                                        // 40320 + 10 stk. Spare5[] : 40329
  
#define MAX_MBPSUGALARM         26      // antal modbus reg. for ser. punktsug alarmtilstand

typedef struct
	{
		int Drift;		// register 100, index 0
		int Alarm;
		int Max;
		int Lys;
		int EcoMode;		// 104
        int AfstilAlarm;        // 105   index 5
		int DriftGlobal;        // 106
                int Dummy107;
                int Dummy108;
		int LaagePos;		// 109
		int LuftUdsugning;
		int LuftIndblaesning;   // 111
		int AirFlow;
		int MotorposUdsug;	// 113
		int A3OffsetAdd;        // 114  index 14
        int ForceretDriftCTS;
                int Dummy116;       // 116   index 16
                int Dummy117;       // 117   index 17
                int DummyEnd100;        // sidste register i gruppe 100

                int MaxAlarmRum;        // 200, index 19
                int DoorOpen;           // 201
                int TrykLab;
                int TrykSluse;
                int SetpLab;
                int SetpSluse;
                int LuftIndblLab;       // 206
                int SkaevLuftMaengde;   // Funktion ændret fra "MotorposIndblLab"
                int RumsugLab;
                // MOD bus reg #209 bruges ikke længere her. Brugt til ny funktion
                // int MotorPosRumsug;
                int SetRelayFromModBus; // 209
                int LuftUdsugLab;       // 210
                int AlarmLab;           // 211
                int TavsAlarmLab;       // 212, index 31
                int LuftBalancefejl;    // 213, index 32
                int AlarmSSkabCommon;   // 214, index 33
                int ForceretDriftDin;   // 215, index 34
                int RumsugSignal;       // 216, index 35
                int DummyEnd200;           // sidste register i gruppe 200  (reg. 217, index 36)

                int AlarmKemiskab;           // 300, index 37
                int AlarmPunktsug;
                int AlarmLaf;
                int PirLab;             // 303  index 40
                int CommError;
                int CommErrorAdr;
                int EnergiDriftLab;     // 306  index 43
                int TempLab;            // 307  index 44
                int GasAlarm[2];        // 308  index 45
                                        // 309  index 46
                int SPLuftIndblLab;     // 310  index 47
                int RumPirSignal;       // 311  index 48
                int SPLuftUdsugLab;     // 312  index 49   
                int CTSMultiState;      // 313  index 50
                int DummyEnd300;        // sidste register i gruppe 300  (reg. 314, index 51)

                int SerPsugAlarm[MAX_MBPSUGALARM];          // 400..425, index 52..77
                int Dummy426;   // motorluft - udsugning
                int Dummy427;   // motorluft - indblæsning
                int Dummy428;   // Setpunkt udsugning
                int Dummy429;   // setpunkt indblæsning     // DummyEnd400;    429, index 81   sidste register i gruppe 400

                //int SystemDetails[768];       // register 40000..40767 , index 82..849    24 stk SN937 hver m. 4 kanaler (24 * 4  * 8 registre: 768)
                //int Spare5[10];               // register 40768..40778,  index 850 859
                                                // 40768: com cycle cnt, 1. comm fejl adr
                                                // 40770: com cycle cnt, 2. comm fejl adr
                                                // 40772: com cycle cnt, 3. comm fejl adr
                                                // 40774: com cycle cnt, 4. comm fejl adr
                                                // 40776: com cycle cnt, 5. comm fejl adr
                
                //int SystemDetails[640];         // register 40000..40639 , index 82..721    20 stk SN937 hver m. 4 kanaler (20 * 4  * 8 registre: 640)
                //int Spare5[10];                 // register 40640..40650,  index 722 731
                                                // 40640: com cycle cnt, 1. comm fejl adr
                                                // 40642: com cycle cnt, 2. comm fejl adr
                                                // 40644: com cycle cnt, 3. comm fejl adr
                                                // 40646: com cycle cnt, 4. comm fejl adr
                                                // 40648: com cycle cnt, 5. comm fejl adr

                int SystemDetails[320];         // register 40000..40319 , index 82..401    10 stk SN937 hver m. 4 kanaler (10 * 4  * 8 registre: 320)
                int Spare5[10];                 // register 40320..40329,  index 402 411
                                                // 40320: com cycle cnt, 1. comm fejl adr
                                                // 40321: com cycle cnt, 2. comm fejl adr
                                                // 40322: com cycle cnt, 3. comm fejl adr
                                                // 40323: com cycle cnt, 4. comm fejl adr
                                                // 40324: com cycle cnt, 5. comm fejl adr

                int MBReg500[260];              // register 500..759,       index 412..671
                int BacNetSetup[20];            // register 760..779,       index 672..691  RS485adr, DeviceID, antal spjæld, antal stinkskabe, antal rumværdier
                                                //                                          RVD0 MBreg.......RVD9 MBreg    
                
                
                
	} HoldingRegsType;

typedef union
	{
		HoldingRegsType HoldingRegs;
		unsigned char HoldingRegsTab[];
		unsigned int HoldingRegsTabI[];
	}  MBHoldingRegsType;
		

typedef struct
	{
		unsigned char DstAdr;
		unsigned char FuncCode;
		unsigned int StartAdr;
		unsigned int Number;
		unsigned int CRC;
	} MBReadRegsType;			// 0x03  Read Holding Registers
		
typedef struct
	{
		unsigned char DstAdr;
		unsigned char FuncCode;
		unsigned char ByteCnt;
		unsigned int Registers[];
		unsigned int CRC;
	} MBReadRegsRspType;			// 0x03  Response to Read Holding registers

typedef struct
	{
		unsigned char DstAdr;
		unsigned char FuncCode;
		unsigned int RegisterAdr;
		unsigned int RegisterValue;
		unsigned int CRC;
	} MBWriteRegType;			// 0x06  Write Holding Register

typedef struct
	{
		unsigned char DstAdr;
		unsigned char FuncCode;
		unsigned int StartAdr;
		unsigned int Number;
                unsigned char ByteCnt;
                unsigned int Value[];
		unsigned int CRC;
	} MBWriteMltRegsType;			// 0x16  Write Multible Holding Registers

        typedef struct
	{
		unsigned char DstAdr;
		unsigned char FuncCode;
		unsigned int StartAdr;
		unsigned int Number;
		unsigned int CRC;
	} MBWriteMltRegsRspType;			// 0x16  Response to Write Multible Holding Registers

typedef struct
	{
		unsigned char DstAdr;
		unsigned char ErrorCode;
		unsigned char ExcCode;
		unsigned int CRC;
	} MBSendErrorCodeType;			// 0x8x  Error response 



/*###########################################################################
  Seriel comm. med PC
#############################################################################*/

/* Datastrukturer for datacom. trannsmitter -> PC:
---------------------------------------------------*/

typedef struct	// data fra 937 slave til 937 master (sumboks)
{
    int Type;
    unsigned char AlarmTilstand;
    unsigned char FejlKode;
    int Data[5];	// Drifttilstand, flow, luft, ventilpos, lugepos (v. stinkskab)
} UnitDataType;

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
   PcTrlType Trl;
 } PcRcvCommandType;		/* comm. buffer for 'only command' (til og fra PC) */
 
typedef struct
 {
   PcHdrType Hdr;
   SetupType Setup;
   PcTrlType Trl;
 } PcRcvSetupType;		/* comm. buffer for 'Modtag setupdata' (til og fra PC) */

typedef struct
 {
   PcHdrType Hdr;
   PcMsgDataType MsgData;
   PcTrlType Trl;
 } PcRcvMsgDataType;        /* comm. buffer for 'Modtag måleværdier' (til og fra PC) */

typedef struct
 {
   PcHdrType Hdr;
   PcMsgDataExtType MsgData;
   PcTrlType Trl;
 } PcRcvMsgDataExtType;        /* comm. buffer for 'Modtag alle måleværdier' (til og fra PC) */

typedef struct
 {
   PcHdrType Hdr;
   PcMsgDataServiceType MsgData;
   PcTrlType Trl;
 } PcRcvMsgDataServiceType;        /* comm. buffer for 'Modtag alle serviceværdier' (til og fra PC) */

typedef struct
 {
   PcHdrType Hdr;
   IdType Id;
   PcTrlType Trl;
 } PcRcvIdType;        			/* comm. buffer for 'Modtag ID' (til PC) */


typedef struct
 {
   PcHdrType Hdr;
   unsigned char Status;
   PcTrlType Trl;
 } PcRcvAckType;		/* comm. buffer for 'Modtag ack' */

typedef int SetpunktType[2];

typedef struct
 {
   PcHdrType Hdr;
   unsigned int DinTO;
   /*int Setpunkt[MAX_AOSU];*/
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
   int RegNo;
   int RegData;
   PcTrlType Trl;
 } PcRcvIRegType;		/* comm. buffer for 'modtag / send et 16 bit register' (til / fra PC) */

typedef struct
 {
   PcHdrType Hdr;
   int RegNo;
   unsigned char RegData;
   PcTrlType Trl;
 } PcRcvCRegType;		/* comm. buffer for 'modtag / send et 8 bit register' (til / fra PC) */

typedef struct
 {
   PcHdrType Hdr;
   unsigned char Adresse;
   PcTrlType Trl;
 } PcRcvAdrType;		/* comm. buffer for 'Modtag RS485 adresse fra PC */
		

typedef struct
 {
   PcHdrType Hdr;
   char Ch;
   char Max;
   PcTrlType Trl;
 } PcRcvSetAinType;		/* comm. buffer for 'Set Ain x min eller max (fra PC) */
		
  
typedef struct
 {
   PcHdrType Hdr;
   int MsgData;
   PcTrlType Trl;
 } PcRcvMsgData16Type;		/* comm. buffer for 'Modtag 16 bit måleværdi (fra PC) */
	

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
   int CtlDataAdr;      // startadresse for data
   int CtlDataCnt;      // antal 16bit værdier (max. 100stk. 16 bit værdier af hensyn til combuffer.)
   int CtlData[5];       // data   NB! indtil videre altid 5 værdier !!!!!!
   unsigned char CtlBits;
   unsigned char OutType;
   PcTrlType Trl;
 } PcRcvMltCtlType;			/* comm. buffer for 'modtag styresignal/data (r/w) fra PC) */


typedef struct
 {
   PcHdrType Hdr;
   int OutData[3];
   PcTrlType Trl;
 } PcRcvCtlRetType;			/* comm. buffer for 'returner outputdata'  til PC, outtype 3 */

 typedef struct
 {
   PcHdrType Hdr;
   int OutData[8];
   PcTrlType Trl;
 } PcRcvCtlRet4Type;			/* comm. buffer for 'returner outputdata'  til PC, outtype 4 */


typedef struct
 {
   PcHdrType Hdr;
   UnitDataType UnitData[8];
   PcTrlType Trl;
 } PcRcvCtlRetLType;			/* comm. buffer for 'returner (lang) outputdata'  til PC */



/* Ser. comm. buffer:
----------------------------------------------------------------------------------------------*/
#define MAX_COMBUF  256  /* større end største MODBUS telegram (256 bytes */

typedef union
  {
	unsigned char IntCom[MAX_COMBUF];		/* com.buffer for seriel com. interruptrutine */  	

    PcRcvCommandType    PcRcvCommand;       /* Command type only */
    PcHdrType 			PcHeader;			/* header - adr, cmd. lng */
	PcRcvMsgDataType    PcRcvMsgData;       /* m?ledata til PC (svar p? 'send m?lev?rdier') */
	PcRcvMsgData16Type  PcRcvMsgData16;     /* 16 bit m?ledata til slave */	
	PcRcvMsgDataExtType PcRcvMsgDataExt;    /* alle måledata til PC (svar på 'send måleværdier') */
	PcRcvMsgDataServiceType PcRcvMsgDataService;    /* alle servicedata til PC (svar på 'send måleværdier') */
    PcRcvSetupType      PcRcvSetup;         /* Setupdata til / fra PC */
	PcRcvAckType        PcRcvAck;           /* ack. til PC (svar p? data modtaget fra PC) */
	PcRcvSetpunktType   PcRcvSetpunkt;      /* setpunktdata til PC  (svar p? 'send setpunktdata') */
	PcRcvCalTempType	PcRcvCalTemp;		/* temp. kalibreringsdata fra PC */
	PcRcvCalCo2Type     PcRcvCalCo2;        /* CO2 kalibreringsv?ærdi fra PC */
    PcRcvIRegType       PcRcvIReg;          /* send / modtag 16 bit register */
    PcRcvCRegType       PcRcvCReg;          /* send / modtag 8 bit register */
    PcRcvAdrType        PcRcvAdr;           /* modtag RS485 adresse */
    PcRcvSetAinType     PcRcvSetAin;        /* set Ain x min. eller max */
    PcRcvIdType			PcRcvId;			/* ID til PC */
    PcRcvCtlType		PcRcvCtl;			/* modtag styresignal, send outputdata retur */
    PcRcvMltCtlType		PcRcvMltCtl;			/* modtag styresignal (var. antal), send outputdata retur */
    PcRcvCtlRetType		PcRcvCtlRet;		/* returner outputdata til PC (svar på modtag styresignal) */
    PcRcvCtlRet4Type	PcRcvCtlRet4;		/* returner outputdata til PC (svar på modtag styresignal) */
    PcRcvCtlRetLType	PcRcvCtlRetL;		/* returner outputdata (lang) til PC (svar på modtag styresignal) */

    MBReadRegsType		MBReadRegs;			/* MODBUS request read holding registers */
   	MBReadRegsRspType   MBReadRegsRsp;
   	MBWriteRegType		MBWriteReg;
    MBWriteMltRegsType		MBWriteMltRegs;
    MBWriteMltRegsRspType	MBWriteMltRegsRsp;
    MBSendErrorCodeType MBSendErrorCode;
  } ComBufType;


