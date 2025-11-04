
#include	<pic18.h>

#include "data.h"
#include "main.h"



/***********************************************
Start funktioner PC - kommunikation.
***********************************************/
#define BAUD_9600	25		/* SPBRG værdi for 9600 baud */
#define PC_BAUD		BAUD_9600


/*---------------------------------------------
 * Defines fra 
 * Modtag styresignal, returner outputdata:
 * OutType = 0:  Ack returneres (ingen data).
 * OutType = 3:  3 stk 16 bit data returneres.

-----------------------------------------------*/
// Styresignaler fra PC / master:
#define	PC_AFSTILLYD_MASK   0x01	// for SN947
#define PC_ENERGYMODE_MASK	0x02	// for SN947
#define	PC_TAVSALARM_MASK   0x04	// for SN947
#define	PC_ONDISABLE_MASK   0x08	// for SN947, SN952
#define PC_DOOROPEN_MASK    0xF0	// for SN949
#define PC_TRYKREG_MASK     0x20	// for SN949 // ligger i samme maske som door register pas på bliver ikke brugt idag


/*
  if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
  {

  }
  else if( i8SelectDevice == SW_SN947_E )
  {

  }
  else if( i8SelectDevice == SW_SN952 )
  {

  }
*/
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//
//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

/*---------------------------------------------
 Udregn Cs for Pc comm.
----------------------------------------------*/
PcCsType PcCalcCs( PcLngType Lng )
  {
	int Idx;
	PcCsType Cs = 0;

	for (Idx = 0; Idx < (Lng-sizeof(PcTrlType)); Idx++)
		Cs -= ComBuf.IntCom[Idx];
	Cs -= ComBuf.IntCom[Lng-1];
	return Cs;
  }


/*---------------------------------------------
 Kontrol af Cs i Pc comm.
----------------------------------------------*/
/*
 * unsigned char PcCheckCs( PcLngType Lng )
  {
	int Idx;
	unsigned char Cs = 0;

	for (Idx = 0; Idx < Lng; Idx++)
		Cs += ComBuf.IntCom[Idx];
	return Cs;
  }
*/
/*------------------------------------------------------
 Load header- og trailerinformation for Pc comm.
-------------------------------------------------------*/
void LoadHeader( unsigned char Cmd, PcLngType Lng )
  {
    ComBuf.PcHeader.DstAdr = PC_ADR;			/* modtageradresse (PC) */
    ComBuf.PcHeader.SrcAdr = Setup.Rs485Adr;	/* afsenderadresse (egen adr.) */
    ComBuf.PcHeader.Cmd = Cmd;					/* telegram nr. */
    ComBuf.PcHeader.Lng = Lng;					/* længde */
    ComBuf.IntCom[Lng - 1] = PCCOM_STOP;		/* STOP */
    ComBuf.IntCom[Lng - 2] = PcCalcCs(Lng);		/* CS */
  }


/*------------------------------------------------------
 Start datatransmit. til PC.
-------------------------------------------------------*/
void PcStartTx( PcLngType Lng )
  {
    RCIE = 0;		/* disable Rx int. */
    RxOn = 0;
    DOUT_TXEN = 1;	/* enable RS485 transmitter */
    TxRdy = 0;
    TxLng = Lng;
    TxIdx = 0;
    BRGH1 = 1;
    SPBRG = PC_BAUD;			/* Baud rate: 9600 bps */
    SYNC1 = 0;
    SPEN1 = 1;
    TX91 = 1;		/* 9 bit data */
    //if( i8SelectDevice == SW_SN947_E || i8SelectDevice == SW_SN952 )
    {
        IOMODE_TXEN = 0;    /* output */
        TX9D1 = 1;
    }    
    TXEN1 = 1;		/* start Tx */
    TxOn = 1;
    TXIE = 1;		/* enable Tx int. */
     
  }

/*------------------------------------------------------
 Start datatmodtagelse fra PC.
-------------------------------------------------------*/
void PcStartRx( void )
{
    TXIE = 0;		/* disable Tx int. */
    TxOn = 0;
  	DOUT_TXEN = 0;	/* disable RS485 transmitter */
    RCIE = 0;		/* disable Rx int. */
    RxRdy = 0;
    RxErr = 0;
    RxIdx = 0;
    BRGH1 = 1;

	SYNC1 = 0;
	RX91 = 1;			/* 9 databit */
	ADDEN1 = 1;			/* adressedetect */
	SPEN1 = 1;

    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    {
        SPBRG = PC_BAUD;			/* Baud rate: 9600 bps */
        RxData = RCREG;		/* tøm modtager */
        RxData = RCREG;		/* tøm modtager */
    }
    else if( i8SelectDevice == SW_SN947_E )
    {
        IOMODE_TXEN = 0;    /* output */
        SPBRG = PC_BAUD;			/* Baud rate: 9600 bps */
        RxData = RCREG1;		/* tøm modtager */
        RxData = RCREG1;		/* tøm modtager */
    }
    else if( i8SelectDevice == SW_SN952 )
    {
        IOMODE_TXEN = 0;    /* output */
        SPBRG1 = PC_BAUD;			/* Baud rate: 9600 bps */
        RxData = RCREG;		/* tøm modtager */
        RxData = RCREG;		/* tøm modtager */
    }

    CREN1 = 0;
    CREN1 = 1;			/* clear OERR og start Rx */

    RxOn = 1;
    RCIE = 1;		/* enable Rx int. */    

}


/*---------------------------------------------
Send måleværdier til PC:
-----------------------------------------------*/
char PcTxMsgData(void)
{
    PcLngType Lng;
    char Ok = 0;
    
    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    {
        if (TxRdy)
        {
          ComBuf.PcRcvMsgData.MsgData.Co2 = MsgData[OUT_CO2];
          ComBuf.PcRcvMsgData.MsgData.Temp = MsgData[OUT_TEMP];
          //ComBuf.PcRcvMsgData.MsgData.Out0Part = MsgData[OUT_SET];
          //ComBuf.PcRcvMsgData.MsgData.Out1Part = MsgData[OUT_REG];
          ComBuf.PcRcvMsgData.MsgData.Out0Part = Out0Part;
          ComBuf.PcRcvMsgData.MsgData.Out1Part = Out1Part;
          ComBuf.PcRcvMsgData.MsgData.Co2Cnt = GetAin(AIN_PRES);
          Lng = sizeof(PcRcvMsgDataType);
          LoadHeader(RX_MSGDATA, Lng);
          PcStartTx(Lng);
          Ok = 1;
        }
    }
    else if( i8SelectDevice == SW_SN947_E || i8SelectDevice == SW_SN952 )
    {
        if (TxRdy  && !Setup.ShadowMode)
        {
          ComBuf.PcRcvMsgData.MsgData.Co2 = MsgData[OUT_CO2];
          ComBuf.PcRcvMsgData.MsgData.Temp = MsgData[OUT_TEMP];
          //ComBuf.PcRcvMsgData.MsgData.Out0Part = MsgData[OUT_SET];
          //ComBuf.PcRcvMsgData.MsgData.Out1Part = MsgData[OUT_REG];
          ComBuf.PcRcvMsgData.MsgData.Out0Part = Out0Part;
          ComBuf.PcRcvMsgData.MsgData.Out1Part = Out1Part;
          
          if( i8SelectDevice == SW_SN947_E )
          {
            ComBuf.PcRcvMsgData.MsgData.Co2Cnt = GetAin(AIN_PRES);
          }
          else if( i8SelectDevice == SW_SN952 )
          {
              ComBuf.PcRcvMsgData.MsgData.Co2Cnt = GetAinMCP();
          }

          Lng = sizeof(PcRcvMsgDataType);
          LoadHeader(RX_MSGDATA, Lng);
          PcStartTx(Lng);
          Ok = 1;
        }
    }

    return Ok;
}

char PcTxMsgDataExt( void )
{
  PcLngType Lng;
  char Ok = 0;
  char cRegType = GetRegType();
  
  if ( TxRdy )
  {
    TrigWatchDog();

    ComBuf.PcRcvMsgDataExt.MsgData.Ain[0] = i8SelectDevice; // Hvem er jeg?
    ComBuf.PcRcvMsgDataExt.MsgData.Ain[1] = DoorIndication; // Door kun relevant ved trykvisning
    ComBuf.PcRcvMsgDataExt.MsgData.Ain[2] = Energy; // Energimode kun relevant ved energipanel
    ComBuf.PcRcvMsgDataExt.MsgData.Ain[3] = 0; 
    ComBuf.PcRcvMsgDataExt.MsgData.Ain[4] = 0;
    ComBuf.PcRcvMsgDataExt.MsgData.Ain[5] = 0;
    ComBuf.PcRcvMsgDataExt.MsgData.Ain[6] = 0;
    ComBuf.PcRcvMsgDataExt.MsgData.Ain[7] = 0;
    ComBuf.PcRcvMsgDataExt.MsgData.Ain[8] = 0;
    ComBuf.PcRcvMsgDataExt.MsgData.Ain[9] = SW_VER;

    ComBuf.PcRcvMsgDataExt.MsgData.Aout[0] = GetOutputValue(); // Aout i volt
    ComBuf.PcRcvMsgDataExt.MsgData.Aout[1] = GetDisplayData(); // Display value
    ComBuf.PcRcvMsgDataExt.MsgData.Aout[2] = 0; // Alarm
    ComBuf.PcRcvMsgDataExt.MsgData.Aout[3] = 0;

    // #3
    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
      ComBuf.PcRcvMsgDataExt.MsgData.Flow[0] = Setup.AoutSU1.MinOut;
    else
      ComBuf.PcRcvMsgDataExt.MsgData.Flow[0] = Setup.DinToggle; //Setup.DioMode #3
    
    ComBuf.PcRcvMsgDataExt.MsgData.Flow[1] = Setup.DioMode; //Setup.DioMode #22

    // #23
    if( (i8SelectDevice == SW_SN947_T) || (i8SelectDevice == SW_SN947_D) || (i8SelectDevice == SW_SN947_E) )
      ComBuf.PcRcvMsgDataExt.MsgData.Flow[2] = Setup.Reg.Limit[cRegType];
    else if( i8SelectDevice == SW_SN952 )      
    {
      if ( (Setup.DioMode == DIOM_INLOW) OR (Setup.DioMode == DIOM_INHIGH) ) 
        ComBuf.PcRcvMsgDataExt.MsgData.Flow[2] = Setup.Reg.DinOffset[cRegType];
      else
        ComBuf.PcRcvMsgDataExt.MsgData.Flow[2] = Setup.Reg.Limit[cRegType];
    }

    ComBuf.PcRcvMsgDataExt.MsgData.Flow[3] = Setup.AlarmDelay; // Setup.AlarmDelay #28
    ComBuf.PcRcvMsgDataExt.MsgData.Flow[4] = Setup.Reg.Setpunkt[ cRegType ]; //Setpunkt
    ComBuf.PcRcvMsgDataExt.MsgData.Flow[5] = 0;
    ComBuf.PcRcvMsgDataExt.MsgData.Flow[6] = 0;
    ComBuf.PcRcvMsgDataExt.MsgData.Flow[7] = 0;

    ComBuf.PcRcvMsgDataExt.MsgData.Setup[0] = 0;
    ComBuf.PcRcvMsgDataExt.MsgData.Setup[1] = 0;

    ComBuf.PcRcvMsgDataExt.MsgData.DIO[0] = 0;


    Lng = sizeof (PcRcvMsgDataExtType);
    LoadHeader(RX_MSGDATA_EXT, Lng );
    PcStartTx( Lng );
    Ok = 1;
  }
  return Ok;
}


/*---------------------------------------------
Send setup til PC:
-----------------------------------------------*/
char PcTxSetup(void)
  {
    PcLngType Lng;
    char Ok = 0;
    
    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    {
        if (TxRdy)
          {

            ComBuf.PcRcvSetup_SN947T.Setup.AoutSU0 = Setup.AoutSU0;
            ComBuf.PcRcvSetup_SN947T.Setup.AoutSU1 = Setup.AoutSU1;
            ComBuf.PcRcvSetup_SN947T.Setup.CO2SU = Setup.CO2SU;
            ComBuf.PcRcvSetup_SN947T.Setup.TempSU = Setup.TempSU;
            ComBuf.PcRcvSetup_SN947T.Setup.Dspl = Setup.Dspl;
            ComBuf.PcRcvSetup_SN947T.Setup.Reg = Setup.Reg;
            ComBuf.PcRcvSetup_SN947T.Setup.Rs485Adr = Setup.Rs485Adr;
            ComBuf.PcRcvSetup_SN947T.Setup.DioMode = Setup.DioMode;
            ComBuf.PcRcvSetup_SN947T.Setup.DinTO = Setup.DinTO; 
            ComBuf.PcRcvSetup_SN947T.Setup.AlarmDelay = Setup.AlarmDelay;
            ComBuf.PcRcvSetup_SN947T.Setup.AlarmLyd = Setup.AlarmLyd;
            ComBuf.PcRcvSetup_SN947T.Setup.Unit = Setup.Unit;
            ComBuf.PcRcvSetup_SN947T.Setup.Amode = Setup.Amode;
            ComBuf.PcRcvSetup_SN947T.Setup.AccessLevel = Setup.AccessLevel;
            ComBuf.PcRcvSetup_SN947T.Setup.AvgNbr = Setup.AvgNbr;
            ComBuf.PcRcvSetup_SN947T.Setup.PowerFailLimit = Setup.PowerFailLimit;
            ComBuf.PcRcvSetup_SN947T.Setup.Signature = Setup.Signature;
            
            Lng = sizeof(PcRcvSetupType_SN947T);
            LoadHeader(RX_SETUP, Lng);
            PcStartTx(Lng);
            Ok = 1;
          }
    }
    else if( i8SelectDevice == SW_SN947_E )
    {
        if (TxRdy  AND !Setup.ShadowMode)
          { 
            ComBuf.PcRcvSetup_SN947E.Setup.AoutSU0 = Setup.AoutSU0;
            ComBuf.PcRcvSetup_SN947E.Setup.AoutSU1 = Setup.AoutSU1;
            ComBuf.PcRcvSetup_SN947E.Setup.CO2SU = Setup.CO2SU;
            ComBuf.PcRcvSetup_SN947E.Setup.TempSU = Setup.TempSU;
            ComBuf.PcRcvSetup_SN947E.Setup.Reg = Setup.Reg;
            ComBuf.PcRcvSetup_SN947E.Setup.Rs485Adr = Setup.Rs485Adr;
            ComBuf.PcRcvSetup_SN947E.Setup.DioMode = Setup.DioMode;
            ComBuf.PcRcvSetup_SN947E.Setup.DinTO = Setup.DinTO;
            ComBuf.PcRcvSetup_SN947E.Setup.AlarmDelay = Setup.AlarmDelay;
            ComBuf.PcRcvSetup_SN947E.Setup.AlarmLyd = Setup.AlarmLyd;
            ComBuf.PcRcvSetup_SN947E.Setup.AccessLevel = Setup.AccessLevel;
            ComBuf.PcRcvSetup_SN947E.Setup.EnEnergyMode = Setup.EnEnergyMode;
            ComBuf.PcRcvSetup_SN947E.Setup.DinToggle = Setup.DinToggle;
            ComBuf.PcRcvSetup_SN947E.Setup.ShadowMode = Setup.ShadowMode;
            ComBuf.PcRcvSetup_SN947E.Setup.EnergyModeDelay = Setup.EnergyModeDelay;
            ComBuf.PcRcvSetup_SN947E.Setup.PirDelay = Setup.PirDelay;
            ComBuf.PcRcvSetup_SN947E.Setup.PressMode = Setup.PressMode;
            ComBuf.PcRcvSetup_SN947E.Setup.DoutOffDelay = Setup.DoutOffDelay;
            ComBuf.PcRcvSetup_SN947E.Setup.OnDelay = Setup.OnDelay;
            ComBuf.PcRcvSetup_SN947E.Setup.PowerFailLimit = Setup.PowerFailLimit;
            ComBuf.PcRcvSetup_SN947E.Setup.Signature = Setup.Signature;

            Lng = sizeof(PcRcvSetupType_SN947E);
            LoadHeader(RX_SETUP, Lng);
            PcStartTx(Lng);
            Ok = 1;
          }
    }
    else if( i8SelectDevice == SW_SN952 )
    {
        if (TxRdy  AND !Setup.ShadowMode)
          {
            ComBuf.PcRcvSetup_SN952.Setup.AoutSU0 = Setup.AoutSU0;
            ComBuf.PcRcvSetup_SN952.Setup.AoutSU1 = Setup.AoutSU1;
            ComBuf.PcRcvSetup_SN952.Setup.CO2SU = Setup.CO2SU;
            ComBuf.PcRcvSetup_SN952.Setup.TempSU = Setup.TempSU;
            ComBuf.PcRcvSetup_SN952.Setup.Dspl = Setup.Dspl;
            ComBuf.PcRcvSetup_SN952.Setup.Reg = Setup.Reg;
            ComBuf.PcRcvSetup_SN952.Setup.Rs485Adr = Setup.Rs485Adr;
            ComBuf.PcRcvSetup_SN952.Setup.DioMode = Setup.DioMode;
            ComBuf.PcRcvSetup_SN952.Setup.DinTO = Setup.DinTO;
            ComBuf.PcRcvSetup_SN952.Setup.AlarmDelay = Setup.AlarmDelay;
            ComBuf.PcRcvSetup_SN952.Setup.AlarmLyd = Setup.AlarmLyd;
            ComBuf.PcRcvSetup_SN952.Setup.AccessLevel = Setup.AccessLevel;
            ComBuf.PcRcvSetup_SN952.Setup.EnEnergyMode = Setup.EnEnergyMode;
            ComBuf.PcRcvSetup_SN952.Setup.DinToggle = Setup.DinToggle;
            ComBuf.PcRcvSetup_SN952.Setup.ShadowMode = Setup.ShadowMode;
            ComBuf.PcRcvSetup_SN952.Setup.EnergyModeDelay = Setup.EnergyModeDelay;
            ComBuf.PcRcvSetup_SN952.Setup.PirDelay = Setup.PirDelay;
            ComBuf.PcRcvSetup_SN952.Setup.PressMode = Setup.PressMode;
            ComBuf.PcRcvSetup_SN952.Setup.DoutOffDelay = Setup.DoutOffDelay;
            ComBuf.PcRcvSetup_SN952.Setup.OnDelay = Setup.OnDelay;
            ComBuf.PcRcvSetup_SN952.Setup.Unit = Setup.Unit;
            ComBuf.PcRcvSetup_SN952.Setup.PowerFailLimit = Setup.PowerFailLimit;
            ComBuf.PcRcvSetup_SN952.Setup.ADgain = Setup.ADgain;  
            ComBuf.PcRcvSetup_SN952.Setup.AvgNbr = Setup.AvgNbr;
            ComBuf.PcRcvSetup_SN952.Setup.Signature = Setup.Signature;
            
            Lng = sizeof(PcRcvSetupType_SN952);
            LoadHeader(RX_SETUP, Lng);
            PcStartTx(Lng);
            Ok = 1;
          }
    }    
    
    return Ok;
  }

/*---------------------------------------------
Send setpunktdata til PC:
-----------------------------------------------*/
char PcTxSetpunkt(void)
  {
    PcLngType Lng;
    char Ok = 0;
    
    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    {
        if (TxRdy)
        {
            ComBuf.PcRcvSetpunkt.DinTO = Setup.DinTO;
            ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_CO2] = Setup.Reg.Setpunkt[AOSU_CO2];
            ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_TEMP] = Setup.Reg.Setpunkt[AOSU_TEMP];
            Lng = sizeof(PcRcvSetpunktType);
            LoadHeader(RX_SETPUNKT, Lng);
            PcStartTx(Lng);
            Ok = 1;
        }
    }
    else if( i8SelectDevice == SW_SN947_E )
    {
        if (TxRdy  AND !Setup.ShadowMode)
        {
            ComBuf.PcRcvSetpunkt.DinTO = (int)Setup.AlarmLyd;
            ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_CO2] = Setup.EnergyModeDelay;
            ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_TEMP] = Setup.PirDelay;
            Lng = sizeof(PcRcvSetpunktType);
            LoadHeader(RX_SETPUNKT, Lng);
            PcStartTx(Lng);
            Ok = 1;
        }
    }
    else if( i8SelectDevice == SW_SN952 )
    {
        if (TxRdy  AND !Setup.ShadowMode)
        {
            ComBuf.PcRcvSetpunkt.DinTO = (int)Setup.AlarmLyd;
            ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_CO2] = Setup.EnergyModeDelay;
            ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_TEMP] = (int)Setup.EnEnergyMode;
            Lng = sizeof(PcRcvSetpunktType);
            LoadHeader(RX_SETPUNKT, Lng);
            PcStartTx(Lng);
            Ok = 1;
        }
    }
    
    return Ok;
  }



void DecodeSetupData( char *_PtrD );
/*---------------------------------------------
Modtag setupdata fra  PC:
-----------------------------------------------*/
char PcRxSetup(void)
{    
  char cStatus = FALSE;
  
    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    {
      if (ComBuf.PcRcvSetup_SN947T.Setup.Signature == EEP_SIGNATURE)
      {
        Setup.AoutSU0         = ComBuf.PcRcvSetup_SN947T.Setup.AoutSU0;
        Setup.AoutSU1         = ComBuf.PcRcvSetup_SN947T.Setup.AoutSU1;
        Setup.CO2SU           = ComBuf.PcRcvSetup_SN947T.Setup.CO2SU;
        Setup.TempSU          = ComBuf.PcRcvSetup_SN947T.Setup.TempSU;
        Setup.Dspl            = ComBuf.PcRcvSetup_SN947T.Setup.Dspl;
        Setup.Reg             = ComBuf.PcRcvSetup_SN947T.Setup.Reg;
        Setup.Rs485Adr        = ComBuf.PcRcvSetup_SN947T.Setup.Rs485Adr;
        Setup.DioMode         = ComBuf.PcRcvSetup_SN947T.Setup.DioMode;
        Setup.DinTO           = ComBuf.PcRcvSetup_SN947T.Setup.DinTO;
        Setup.AlarmDelay      = ComBuf.PcRcvSetup_SN947T.Setup.AlarmDelay;
        Setup.AlarmLyd        = ComBuf.PcRcvSetup_SN947T.Setup.AlarmLyd;
        Setup.Unit            = ComBuf.PcRcvSetup_SN947T.Setup.Unit;
        Setup.Amode           = ComBuf.PcRcvSetup_SN947T.Setup.Amode;
        Setup.AccessLevel     = ComBuf.PcRcvSetup_SN947T.Setup.AccessLevel;
        Setup.AvgNbr          = ComBuf.PcRcvSetup_SN947T.Setup.AvgNbr;
        Setup.PowerFailLimit  = ComBuf.PcRcvSetup_SN947T.Setup.PowerFailLimit;
        Setup.Signature       = ComBuf.PcRcvSetup_SN947T.Setup.Signature;
        cStatus = TRUE;        
      }
    }
    else if( i8SelectDevice == SW_SN947_E)
    {
      if (ComBuf.PcRcvSetup_SN947E.Setup.Signature == EEP_SIGNATURE)
      {
        Setup.AoutSU0         = ComBuf.PcRcvSetup_SN947E.Setup.AoutSU0;
        Setup.AoutSU1         = ComBuf.PcRcvSetup_SN947E.Setup.AoutSU1;
        Setup.CO2SU           = ComBuf.PcRcvSetup_SN947E.Setup.CO2SU;
        Setup.TempSU          = ComBuf.PcRcvSetup_SN947E.Setup.TempSU;
        Setup.Reg             = ComBuf.PcRcvSetup_SN947E.Setup.Reg;
        Setup.Rs485Adr        = ComBuf.PcRcvSetup_SN947E.Setup.Rs485Adr;
        Setup.DioMode         = ComBuf.PcRcvSetup_SN947E.Setup.DioMode;
        Setup.DinTO           = ComBuf.PcRcvSetup_SN947E.Setup.DinTO;
        Setup.AlarmDelay      = ComBuf.PcRcvSetup_SN947E.Setup.AlarmDelay;
        Setup.AlarmLyd        = ComBuf.PcRcvSetup_SN947E.Setup.AlarmLyd;
        Setup.AccessLevel     = ComBuf.PcRcvSetup_SN947E.Setup.AccessLevel;
        Setup.EnEnergyMode    = ComBuf.PcRcvSetup_SN947E.Setup.EnEnergyMode;
        Setup.DinToggle       = ComBuf.PcRcvSetup_SN947E.Setup.DinToggle;
        Setup.ShadowMode      = ComBuf.PcRcvSetup_SN947E.Setup.ShadowMode;
        Setup.EnergyModeDelay = ComBuf.PcRcvSetup_SN947E.Setup.EnergyModeDelay;
        Setup.PirDelay        = ComBuf.PcRcvSetup_SN947E.Setup.PirDelay;
        Setup.PressMode       = ComBuf.PcRcvSetup_SN947E.Setup.PressMode;
        Setup.DoutOffDelay    = ComBuf.PcRcvSetup_SN947E.Setup.DoutOffDelay;
        Setup.OnDelay         = ComBuf.PcRcvSetup_SN947E.Setup.OnDelay;
        Setup.PowerFailLimit  = ComBuf.PcRcvSetup_SN947E.Setup.PowerFailLimit;
        Setup.Signature       = ComBuf.PcRcvSetup_SN947E.Setup.Signature;
        cStatus = TRUE;
      }
    }
    else if( i8SelectDevice == SW_SN952)
    {
      if (ComBuf.PcRcvSetup_SN952.Setup.Signature == EEP_SIGNATURE)
      {
        Setup.AoutSU0         = ComBuf.PcRcvSetup_SN952.Setup.AoutSU0;
        Setup.AoutSU1         = ComBuf.PcRcvSetup_SN952.Setup.AoutSU1;
        Setup.CO2SU           = ComBuf.PcRcvSetup_SN952.Setup.CO2SU;
        Setup.TempSU          = ComBuf.PcRcvSetup_SN952.Setup.TempSU;
        Setup.Dspl            = ComBuf.PcRcvSetup_SN952.Setup.Dspl;
        Setup.Reg             = ComBuf.PcRcvSetup_SN952.Setup.Reg;
        Setup.Rs485Adr        = ComBuf.PcRcvSetup_SN952.Setup.Rs485Adr;
        Setup.DioMode         = ComBuf.PcRcvSetup_SN952.Setup.DioMode;
        Setup.DinTO           = ComBuf.PcRcvSetup_SN952.Setup.DinTO;
        Setup.AlarmDelay      = ComBuf.PcRcvSetup_SN952.Setup.AlarmDelay;
        Setup.AlarmLyd        = ComBuf.PcRcvSetup_SN952.Setup.AlarmLyd;
        Setup.AccessLevel     = ComBuf.PcRcvSetup_SN952.Setup.AccessLevel;
        Setup.EnEnergyMode    = ComBuf.PcRcvSetup_SN952.Setup.EnEnergyMode;
        Setup.DinToggle       = ComBuf.PcRcvSetup_SN952.Setup.DinToggle;
        Setup.ShadowMode      = ComBuf.PcRcvSetup_SN952.Setup.ShadowMode;
        Setup.EnergyModeDelay = ComBuf.PcRcvSetup_SN952.Setup.EnergyModeDelay;
        Setup.PirDelay        = ComBuf.PcRcvSetup_SN952.Setup.PirDelay;
        Setup.PressMode       = ComBuf.PcRcvSetup_SN952.Setup.PressMode;
        Setup.DoutOffDelay    = ComBuf.PcRcvSetup_SN952.Setup.DoutOffDelay;
        Setup.OnDelay         = ComBuf.PcRcvSetup_SN952.Setup.OnDelay;
        Setup.Unit            = ComBuf.PcRcvSetup_SN952.Setup.Unit;
        Setup.PowerFailLimit  = ComBuf.PcRcvSetup_SN952.Setup.PowerFailLimit;
        Setup.ADgain          = ComBuf.PcRcvSetup_SN952.Setup.ADgain;  
        Setup.AvgNbr          = ComBuf.PcRcvSetup_SN952.Setup.AvgNbr;
        Setup.Signature       = ComBuf.PcRcvSetup_SN952.Setup.Signature;
        
        cStatus = TRUE;
      }
    }
  
    return cStatus;
}

/*---------------------------------------------
Modtag setpunktdata fra  PC:
-----------------------------------------------*/
char PcRxSetpunkt(void)
  {    


    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    {
        Setup.DinTO = ComBuf.PcRcvSetpunkt.DinTO;
        Setup.Reg.Setpunkt[AOSU_CO2] = ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_CO2];
        Setup.Reg.Setpunkt[AOSU_TEMP] = ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_TEMP];
    }
    else if( i8SelectDevice == SW_SN947_E )
    {
        Setup.AlarmLyd = (char)ComBuf.PcRcvSetpunkt.DinTO;
        Setup.EnergyModeDelay = ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_CO2];
        Setup.PirDelay = ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_TEMP];
    }
    else if( i8SelectDevice == SW_SN952 )
    {
        Setup.AlarmLyd = (char)ComBuf.PcRcvSetpunkt.DinTO;
        Setup.EnergyModeDelay = ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_CO2];
        Setup.EnEnergyMode = (char)ComBuf.PcRcvSetpunkt.Setpunkt[AOSU_TEMP];

    }
  	return TRUE;
  }


/*---------------------------------------------
Modtag temperatur kalibreringsdata fra  PC:
-----------------------------------------------*/
char PcRxCalTemp(void)
  {    
	
	Setup.TempSU.Ref = ComBuf.PcRcvCalTemp.Temp;
  	Setup.TempSU.Offset += Setup.TempSU.Ref - GetRoomTemp();
  	return TRUE;
  }


/*---------------------------------------------
Modtag 16 bit måleværdi fra PC:
-----------------------------------------------*/
char PcRxMsgData16(void)
  { 
	char Status = 0;

    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    {
    }
    else if( i8SelectDevice == SW_SN947_E )
    {
        Status = ((Setup.PirDelay / 10) << 4) & 0xf0;	// Pir delay i min. * 10
        Status |= 0x01;	// Status: OK
        SlaveData.Data = ComBuf.PcRcvMsgData16.MsgData;
        PCMsgData = 1;
        InitTimer(TIMER_PCSETPUNKT, SETPUNKT_TIMEOUT);	// timeout for setpunkt via RS485 - 10min.
        if ( !Energy OR (((Setup.DioMode == DIOM_IN0_SN947E) || (Setup.DioMode == DIOM_INPOWEROK_SN947E)) && !Timeout(TIMER_DOUTOFFDELAY) ) )	// ventilator startet
          Status |= OFFSET_MASK;
        if (NySetup)	// setup ændret
          {
            NySetup = 0;
            Status |= NYSETUP_MASK;
          } 
        if (AfstilLyd)	// lyd afstillet
          Status |= AFSTIL_MASK;
    }
    else if( i8SelectDevice == SW_SN952 )
    {
        Status = 0x01;
        
        SlaveData.Data= ComBuf.PcRcvMsgData16.MsgData;
        PCMsgData = 1;
        InitTimer(TIMER_PCSETPUNKT, SETPUNKT_TIMEOUT);	// timeout for setpunkt via RS485 - 10min.
        if ( !Energy || (( (Setup.DioMode == DIOM_IN0) || (Setup.DioMode == DIOM_OUTON) || (Setup.DioMode == DIOM_OUTOFF) ) && !Timeout(TIMER_DOUTOFFDELAY) ) )	// ventilator startet
          Status |= OFFSET_MASK;
        if (NySetup)	// setup ændret
          {
            NySetup = 0;
            Status |= NYSETUP_MASK;
          } 
        if (AfstilLyd)	// lyd afstillet
          Status |= AFSTIL_MASK;
        if (!Setup.AlarmLyd)	// lyd afstillet permanent
          Status |= ALARMLYD_MASK;
    }

    return Status;	// == TRUE under alle omstændigheder
}


/*-----------------------------------------------------------------
Modtag ordre: indlæs min. tryk:
 (funktion for indlæsn. af min ain anvendes af hensyn
  til eksisterende PC-setup-program)
------------------------------------------------------------------*/
char PcRxSetMinAin(void)
{
  int Idx;
/*
  InitAvg(GetSM9541Tryk());
  for (Idx = 0; Idx < 100; Idx++)
  {
    TrigWatchDog();
    Setup.MinTryk = Avg(GetSM9541Tryk(), 0);
  }*/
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
/*
  InitAvg(GetSM9541Tryk());
  for (Idx = 0; Idx < 100; Idx++)
  {
    TrigWatchDog();
    Setup.MaxTryk = Avg(GetSM9541Tryk(), 0);
  }*/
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
  return 1;
}

/*---------------------------------------------
Modtag CO2-min kalibreringsdata fra  PC:
-----------------------------------------------*/
char PcRxCalCo2Min(void)
{    

  Setup.CO2SU.MinDisplay[AOSU_CO2] = ComBuf.PcRcvCalCo2.Co2;	

  if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) || i8SelectDevice == SW_SN947_E)
  {
      Setup.CO2SU.MinInput = GetAin(AIN_PRES);
  }
  else if( i8SelectDevice == SW_SN952 )
  {
    Setup.CO2SU.MinInput = GetAinMCP();
  }  
  
  return TRUE;
}

/*---------------------------------------------
Modtag CO2-max kalibreringsdata fra  PC:
-----------------------------------------------*/
char PcRxCalCo2Max(void)
{
  Setup.CO2SU.MaxDisplay[AOSU_CO2] = ComBuf.PcRcvCalCo2.Co2;  
	
  if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) || i8SelectDevice == SW_SN947_E)
  {
    Setup.CO2SU.MaxInput = GetAin(AIN_PRES);
  }
  else if( i8SelectDevice == SW_SN952 )
  {
    Setup.CO2SU.MaxInput = GetAinMCP();
  }  
	
	InitAvg ( Setup.CO2SU.MaxInput, AVG_CO2 );
  	return TRUE;
  }


/*---------------------------------------------
Modtag CO2 korrektionsværdi fra  PC
Modtaget faktor: 0..1000 / 0..10,00
-----------------------------------------------*/
char PcRxCo2Cor(void)
{    
  float Cor;

  Cor = (float)ComBuf.PcRcvCalCo2.Co2;
  Cor /= CO2COR_SCALE;
  Setup.CO2SU.MaxInput = (int)(Setup.CO2SU.MaxInput / Cor);
  
  return TRUE;
}

/*---------------------------------------------
Modtag 16 bit register:
-----------------------------------------------*/
char PcRxIReg(int No, int Data)
{
  int Idx;
  
  char Status = 1;
  
  char cRegType = 0;
  
  cRegType = GetRegType();

  switch( No )
  {
    case 0: 
      Setup.Reg.Setpunkt[cRegType] = Data;
    break;

  	case 1:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Setup.AoutSU0.MinOut = Data;
      else if( i8SelectDevice == SW_SN952 )
        Setup.CO2SU.MinInputKorr = Data;
	  break;       
 
    case 2:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Setup.AoutSU0.MaxOut = Data;
      else if( i8SelectDevice == SW_SN952 )
        Setup.CO2SU.MaxInputKorr = Data;
		break;
  	case 3:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Setup.AoutSU1.MinOut = Data;
      else
        Setup.DinToggle = Data;
 	  break;
  	case 4:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Setup.AoutSU1.MaxOut = Data;
      else 
        Setup.ShadowMode = Data;
 	  break;
  	case 5:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Setup.Reg.DinOffset[cRegType] = Data;
      else
        Setup.EnEnergyMode = Data;
  	break;
    case 6:
      if( i8SelectDevice == SW_SN947_E )
        Setup.EnergyModeDelay = Data;
      else if( i8SelectDevice == SW_SN952 )
      {
        Setup.EnergyModeDelay = Data;
        if (Setup.EnergyModeDelay == 0)
          InitTimer(TIMER_OFFDELAY, 0);
      }
  	break;
    case 7:
      Setup.PirDelay = Data;
    break;
    case 8:
      Setup.Amode = Data;
    break;
  	case 10:
  	  Setup.AoutSU0.Mode = Data;
    break;
    case 11:
        Setup.AoutSU0.Min[GetAoType(0)] = Data;
    break;
   	case 12:
        Setup.AoutSU0.Max[GetAoType(0)]  = Data;
    break;
   	case 13:
      if( (i8SelectDevice == SW_SN947_T) || (i8SelectDevice == SW_SN947_D) || (i8SelectDevice == SW_SN952) )
        Setup.Unit = Data;
    break;
    case 15:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Setup.AoutSU1.Mode = Data;
      else if(i8SelectDevice == SW_SN952)
        Setup.AoutSU0.MinOut = Data;
    break;
    case 16:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Setup.AoutSU1.Min[GetAoType(1)] = Data;
      else if(i8SelectDevice == SW_SN952)
        Setup.AoutSU0.MaxOut = Data;     
    break;
    case 17:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        Setup.AoutSU1.Max[GetAoType(1)] = Data;
      else
        Setup.OnDelay = Data;
 	  break;
    case 18:
      if( (i8SelectDevice == SW_SN947_E) || (i8SelectDevice == SW_SN952) )
        Setup.PressMode = Data;
 	  break;
  	case 19:
 	    Setup.PowerFailLimit =  Data;
 	  break;
  	case 20:
  	  Setup.Dspl.Mode = Data;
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
      Setup.Reg.Mode = Data;
		  if (Setup.Reg.Mode == REGM_CO2)
		  {
		    Setup.Dspl.Mode = DM_CO2ON;
        Setup.Dspl.Select = OUT_CO2;
      }
		  if (Setup.Reg.Mode == REGM_TEMP)
		  {
		    Setup.Dspl.Mode = DM_TEMPON;
        Setup.Dspl.Select = OUT_TEMP;
      }
  	break;
  	case 22:
		    Setup.DioMode = Data;
  	break;    
    case 23:
      if( (i8SelectDevice == SW_SN947_T) || (i8SelectDevice == SW_SN947_D) || (i8SelectDevice == SW_SN947_E) )
        Setup.Reg.Limit[cRegType] = Data;
      else if( i8SelectDevice == SW_SN952 )      
      {
        if ( (Setup.DioMode == DIOM_INLOW) OR (Setup.DioMode == DIOM_INHIGH) ) 
          Setup.Reg.DinOffset[cRegType] = Data;
        else
            Setup.Reg.Limit[cRegType] = Data;
      }
		break;
  	case 24:
      Setup.Reg.SecWindow[cRegType] = Data;
    break;
  	case 25:
      Setup.Rs485Adr = Data;
  	break;
    case 26:
      LeadingZeroBlank = 0;
    	do
	  	{  
	      TrigWatchDog();
  	    Setup.Dspl.LedLight = Data;
  	    SetLedLight();
	    } while ( !Timeout(TIMER_SETUP) );  	
	    LeadingZeroBlank = 1;
  	break;
  	case 27:
      Setup.DinTO = Data;
  	break;
  	case 28:
      Setup.AlarmDelay = Data;
  	break;
  	case 29:
      if( (i8SelectDevice == SW_SN947_E) || (i8SelectDevice == SW_SN952) )
        Setup.DoutOffDelay = Data;
  	break;
    case 30:	// registerer min CO2
      Setup.CO2SU.MinInput = Data;
   /*   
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
      }*/
    break;
    case 31:	// registerer max CO2
      Setup.CO2SU.MaxInput = Data;
      /*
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
      }*/
    break;    
    case 32:
        Setup.CO2SU.MinDisplay[cRegType] = Data;
    break;
    case 33:
      Setup.CO2SU.MaxDisplay[cRegType] = Data;
    break;      
    case 34:
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) || (i8SelectDevice == SW_SN952) )
        Setup.AvgNbr = Data;
      else if( i8SelectDevice == SW_SN947_E )
      {
        Setup.TempSU.Ref = Data;
        Setup.TempSU.Offset += Setup.TempSU.Ref - GetRoomTemp();
      }
    break;
    case 35:
    {
      int CalibCode;
      float Cor;
      CalibCode = Data;
      Cor = (float)CalibCode / CO2COR_SCALE;
      Setup.CO2SU.MaxInput = (int)(Setup.CO2SU.MaxInput / Cor);
    }
    break;
    case 36:  // A/D gain gainindstilling
      if( i8SelectDevice == SW_SN952 )
        Setup.ADgain = Data;
    break;
    case 37:
      Setup.AccessLevel = Data;
    break;
    case 40:
      sModuleType.ModuleType = Data;
      if ( sModuleType.ModuleType != i8SelectDevice )
      {
        EepPutString((unsigned char *)&sModuleType, (unsigned int)sizeof sModuleType, (unsigned int)sizeof Setup );
        RESET();
      }
    break;
    
    default:
    break;
  }
  
  InitSetup();
  WriteSetup();

  InitTimer(TIMER_UTIL, 1000);
  while (!Timeout(TIMER_UTIL))
    TrigWatchDog();
  
  
  return Status;
}

/*---------------------------------------------
Send 16 bit register til PC:
-----------------------------------------------*/
char PcTxIReg ( int No, unsigned char Adr)
{
  PcLngType Lng;
	char Ok = 0;
  char cRegType = 0;
  
  cRegType = GetRegType();
	
  if (TxRdy)
	{
    ComBuf.PcRcvIReg.RegNo = No;
    
		switch (No)
		  {
		    case 0: 
          ComBuf.PcRcvIReg.RegData = Setup.Reg.Setpunkt[cRegType];
			  break;
			case 1: 
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
        ComBuf.PcRcvIReg.RegData = Setup.AoutSU0.MinOut;
      else if( i8SelectDevice == SW_SN952 )
        ComBuf.PcRcvIReg.RegData = Setup.CO2SU.MinInputKorr;
			break;
			case 2:  
        if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
          ComBuf.PcRcvIReg.RegData = Setup.AoutSU0.MaxOut;
        else if( i8SelectDevice == SW_SN952 )
          ComBuf.PcRcvIReg.RegData = Setup.CO2SU.MaxInputKorr;        
      break;
      case 3:  
        if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
          ComBuf.PcRcvIReg.RegData = Setup.AoutSU1.MinOut;
        else
          ComBuf.PcRcvIReg.RegData = Setup.DinToggle;
			break;
			case 4:  
        if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
          ComBuf.PcRcvIReg.RegData = Setup.AoutSU1.MaxOut;
        else 
          ComBuf.PcRcvIReg.RegData = Setup.ShadowMode;
			break;
			case 5:  
        if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
          ComBuf.PcRcvIReg.RegData = Setup.Reg.DinOffset[cRegType];
        else
          ComBuf.PcRcvIReg.RegData = Setup.EnEnergyMode;
			break;
			case 6:  
          ComBuf.PcRcvIReg.RegData = Setup.EnergyModeDelay;
			break;
			case 7:  
        ComBuf.PcRcvIReg.RegData = Setup.PirDelay;
			break;
			case 8:  
        ComBuf.PcRcvIReg.RegData = Setup.Amode;
			break;
			case 10:  
        ComBuf.PcRcvIReg.RegData = Setup.AoutSU0.Mode;
			break;
			case 11:  
        ComBuf.PcRcvIReg.RegData = Setup.AoutSU0.Min[GetAoType(0)];
			break;
      case 12:  
        ComBuf.PcRcvIReg.RegData = Setup.AoutSU0.Max[GetAoType(0)];
      break;
      case 13:  
        ComBuf.PcRcvIReg.RegData = Setup.Unit;
        break;
      case 15:  
        if(i8SelectDevice == SW_SN952)
          ComBuf.PcRcvIReg.RegData = Setup.AoutSU0.MinOut;
        else
          ComBuf.PcRcvIReg.RegData = Setup.AoutSU1.Mode;
		break;
	  case 16:  
        if(i8SelectDevice == SW_SN952)
          ComBuf.PcRcvIReg.RegData = Setup.AoutSU0.MaxOut;
        else
          ComBuf.PcRcvIReg.RegData = Setup.AoutSU1.Min[GetAoType(1)];
		break;
      case 17:  
        if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
          ComBuf.PcRcvIReg.RegData = Setup.AoutSU1.Max[GetAoType(1)];
        else
          ComBuf.PcRcvIReg.RegData = Setup.OnDelay;
			break;
			case 18:  
        ComBuf.PcRcvIReg.RegData = Setup.PressMode;
			break;
			case 19:  
        ComBuf.PcRcvIReg.RegData = Setup.PowerFailLimit;
			break;	  
			case 20:  
        ComBuf.PcRcvIReg.RegData = Setup.Dspl.Mode; // ??AK
			break;
			case 21:  
        ComBuf.PcRcvIReg.RegData = Setup.Reg.Mode;
			break;
			case 22:  
        ComBuf.PcRcvIReg.RegData = Setup.DioMode;
			break;
      case 23:
      if( (i8SelectDevice == SW_SN947_T) || (i8SelectDevice == SW_SN947_D) || (i8SelectDevice == SW_SN947_E) )
        ComBuf.PcRcvIReg.RegData = Setup.Reg.Limit[cRegType];
      else if( i8SelectDevice == SW_SN952 )      
      {
        if ( (Setup.DioMode == DIOM_INLOW) OR (Setup.DioMode == DIOM_INHIGH) ) 
          ComBuf.PcRcvIReg.RegData = Setup.Reg.DinOffset[cRegType];
        else
          ComBuf.PcRcvIReg.RegData = Setup.Reg.Limit[cRegType];
      }
			break;
      case 24:  
        ComBuf.PcRcvIReg.RegData = Setup.Reg.SecWindow[cRegType];
			break;
      case 25:
        ComBuf.PcRcvIReg.RegData = Setup.Rs485Adr;
			break;
      case 26:  
        ComBuf.PcRcvIReg.RegData = Setup.Dspl.LedLight;
      break;
      case 27:  
        ComBuf.PcRcvIReg.RegData = Setup.DinTO ;
      break;
      case 28:  
        ComBuf.PcRcvIReg.RegData = Setup.AlarmDelay;
      break;
      case 29:
        ComBuf.PcRcvIReg.RegData = Setup.DoutOffDelay;
      break;
      case 30:
        ComBuf.PcRcvIReg.RegData = Setup.CO2SU.MinInput;
      break;
      case 31:
        ComBuf.PcRcvIReg.RegData = Setup.CO2SU.MaxInput;
      break;
      case 32:
        ComBuf.PcRcvIReg.RegData = Setup.CO2SU.MinDisplay[cRegType];
      break;
      case 33:
        ComBuf.PcRcvIReg.RegData = Setup.CO2SU.MaxDisplay[cRegType];
      break;
      case 34:  
      if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) || (i8SelectDevice == SW_SN952) )
        ComBuf.PcRcvIReg.RegData = Setup.AvgNbr;
      else if( i8SelectDevice == SW_SN947_E )
      {
        ComBuf.PcRcvIReg.RegData = Setup.TempSU.Ref;
        //Setup.TempSU.Offset += Setup.TempSU.Ref - GetRoomTemp();//??AK
      }        
      break;
      case 35:
        ComBuf.PcRcvIReg.RegData = Setup.CO2SU.MaxInput; // this is a calculated value
      break;
      case 36:  
        ComBuf.PcRcvIReg.RegData = Setup.ADgain;
      break;
      case 37:
        ComBuf.PcRcvIReg.RegData = Setup.AccessLevel;
      break;

      case 39:
        ComBuf.PcRcvIReg.RegData = SW_VER;
      break;
      case 40:
        ComBuf.PcRcvIReg.RegData = i8SelectDevice;
      break;
    }
	}
  
  
  
//  if (TxRdy && !Setup.ShadowMode)
//  {
//    ComBuf.PcRcvIReg.RegNo = No;
//    ComBuf.PcRcvIReg.RegData = Setup.Reg.Setpunkt[AOSU_CO2];//SlaveData.Data;
//  }
    Lng = sizeof(PcRcvIRegType);
    
    LoadHeader(RX_IREG, Lng);
     PcStartTx(Lng);
    Ok = 1;
  
  
  return Ok;
}


/*---------------------------------------------
Modtag styresignal, returner outputdata:
OutType = 0:  Ack returneres (ingen data).
OutType = 3:  3 stk 16 bit data returneres.
Data som modtages fra Sumboks
-----------------------------------------------*/
char PcRxCtlRW ( int CtlData, unsigned char OutType, unsigned char CtlBits, unsigned char Adr)
{
	PcLngType Lng;
	char Status = 0x00;
	char Ok = 0;
	char PCEnergyMode = 0;
	char PCAfstilLyd = 0;
 
  Status |= 0x01;	// Status: OK
  if( i8SelectDevice == SW_SN947_E )
  {  
    Status = ((Setup.PirDelay / 10) << 4) & 0xf0;	// Pir delay i min. * 10
  }
  
  SlaveData.Data    = CtlData;	// måleværdi
  PCAfstilLyd       = CtlBits BITAND PC_AFSTILLYD_MASK;
  TavsAlarm         = CtlBits BITAND PC_TAVSALARM_MASK; 
  DoorIndication    = CtlBits BITAND PC_DOOROPEN_MASK;
  PCEnergyMode      = CtlBits BITAND PC_ENERGYMODE_MASK;


    if ((PCEnergyMode) AND (SlaveData.Data < ENERGY_MODE))
      SlaveData.Data += ENERGY_MODE;

    PCMsgData = 1;

    InitTimer(TIMER_PCSETPUNKT, SETPUNKT_TIMEOUT );	// timeout for setpunkt via RS485 - 10 min.

    if (TxRdy AND (OutType == 3) AND !Setup.ShadowMode )
      {
        if( i8SelectDevice == SW_SN952 )
        {
        if ( !Energy OR (( (Setup.DioMode == DIOM_IN0) OR (Setup.DioMode == DIOM_OUTON) OR (Setup.DioMode == DIOM_OUTOFF) ) AND !Timeout(TIMER_DOUTOFFDELAY) ) )	// ventilator startet
            Status |= OFFSET_MASK;
        }
        else
        {
          if ( !Energy OR (((Setup.DioMode == cDIOM_IN0) OR (Setup.DioMode == DIOM_INPOWEROK_SN947E)) AND !Timeout(TIMER_DOUTOFFDELAY) ) )	// ventilator startet
            Status |= OFFSET_MASK;
        }

        if (NySetup)	// setup ændret
            {
                NySetup = 0;
                Status |= NYSETUP_MASK;
            }
        if (AfstilLyd AND !Energy)	// lyd afstillet
            Status |= AFSTIL_MASK;

        if( i8SelectDevice == SW_SN952 )
        {
          if (!Setup.AlarmLyd)	// lyd afstillet permanent
            Status |= ALARMLYD_MASK;
          if (FlowAlarm AND !Energy)	// Alarm aktiv
            Status |= FLOWALARM_MASK;
        }

        ComBuf.PcRcvCtlRet.OutData[0] = (int)Status;

        if( i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D )
        {
          // Danotek setting pressure set point    
          ComBuf.PcRcvCtlRet.OutData[1] = (int)(Setup.Reg.Setpunkt[AOSU_CO2]) * 10; // multiply by 10, because it's presseure is send in 1/1000 pa
          ComBuf.PcRcvCtlRet.OutData[2] = 0x0000;
        }
        else
        {       
          ComBuf.PcRcvCtlRet.OutData[1] = Setup.EnergyModeDelay;        
          ComBuf.PcRcvCtlRet.OutData[2] = (int)Setup.EnEnergyMode;
        }

        Lng = sizeof(PcRcvCtlRetType);
        LoadHeader(RX_CTLRET, Lng);
        PcStartTx(Lng);
        Ok = 1;
      }
	
	if (!AfstilLyd AND !Energy)
	    AfstilLyd = PCAfstilLyd;
  
	return Ok;
}
  
  
/*---------------------------------------------
Send ack (incl. status) til PC:
-----------------------------------------------*/
char PcTxAck( unsigned char Status )
{
  PcLngType Lng;
  char Ok = 0;

    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) || i8SelectDevice == SW_SN947_E)
    {
      if(TxRdy)
      {
        ComBuf.PcRcvAck.Status = Status;
        Lng = sizeof(PcRcvAckType);
        LoadHeader(RX_ACK, Lng);
        PcStartTx(Lng);
        Ok = 1;
      }
    }
    else if( i8SelectDevice == SW_SN952 )
    {
      if(TxRdy && !Setup.ShadowMode)
      {
      	ComBuf.PcRcvAck.Status = Status;
        Lng = sizeof(PcRcvAckType);
        LoadHeader(RX_ACK, Lng);
        PcStartTx(Lng);
        Ok = 1;
      }
    }

  return Ok;
}

/*--------------------------------------------------
Verifikation af telegram modtaget fra PC:
Hvis telegram indeholder kalib. ordre checkes
dipswitchskode.
---------------------------------------------------*/
char PcDataOk( void )
{
  char Ok = 1;

  if (RxErr)
      Ok = 0;
  if ( (ComBuf.PcHeader.DstAdr != Setup.Rs485Adr) AND (ComBuf.PcHeader.DstAdr != TEST_ADR) )
      Ok = 0;
  if ( (ComBuf.PcHeader.Cmd < MIN_CMD) OR (ComBuf.PcHeader.Cmd > MAX_CMD) )
      Ok = 0;
  if ( (ComBuf.PcHeader.Lng < (sizeof(PcHdrType)+sizeof(PcTrlType)) ) OR ( ComBuf.PcHeader.Lng >= MAX_COMBUF) )
      Ok = 0;
  if ( PcCalcCs(ComBuf.PcHeader.Lng) != ComBuf.IntCom[ComBuf.PcHeader.Lng - sizeof(PcTrlType)] )
      Ok = 0;
  if ( ComBuf.IntCom[ComBuf.PcHeader.Lng - 1] != PCCOM_STOP )
      Ok = 0;
  if ( (ComBuf.PcHeader.Cmd >= CAL_START) AND (Setup.AccessLevel != 0) )
      Ok = 0;

  if (!Ok)
      PcStartRx();
 
  return Ok;
}

char NySetup = 0;
/*------------------------------------------------
Fortolkning af data modtaget fra PC:
---------------------------------------------------*/
char PcDataDecode( void )
{
  char Ok = 0;
  
  char Ack = 0;
  //NySetup = 0;
  	
 	InitTimer(TIMER_UTIL, 30);
 	while ( !Timeout(TIMER_UTIL) )
 	  TrigWatchDog();		/* afvent modtager (PC) klar */

  switch( ComBuf.PcHeader.Cmd )
  {
 		case TX_SETUP:		/* telegram: send setupdata */
 		  Ok = PcTxSetup();
		  break;
 		case TX_MSGDATA:	/* telegram: send måleværdier */
 		  Ok = PcTxMsgData();
		  break;
      
    case TX_MSGDATA_EXT: /* telegram: send alle måleværdier */
      Ok = PcTxMsgDataExt();
      break;

 		case TX_SETPUNKT:		/* telegram: send setpunktdata */
 		  Ok = PcTxSetpunkt();
		  break;
      
    // kun i SN947E og SN952
		case TX_IREG:        /* telegram: send 16 bit register */
		  Ok = PcTxIReg(ComBuf.PcRcvIReg.RegNo, PC_ADR);
		  break;
      
		case RX_SETUP:		/* telegram: modtag setupdata */
		  Ok = PcRxSetup();
		  NySetup = 1;
		  break;
		case RX_SETPUNKT:		/* telegram: modtag setpunktdata */
		  Ok = PcRxSetpunkt();
		  NySetup = 1;
		  break;
		case RX_CALTEMP:		/* telegram: modtag temp. kalib. værdi */
		  Ok = PcRxCalTemp();
		  NySetup = 1;
		  break;
		case RX_CALCO2MIN:		/* telegram: modtag CO2-min. kalib. værdi */
		  Ok = PcRxCalCo2Min();
		  NySetup = 1;
		  break;
		case RX_CALCO2MAX:		/* telegram: modtag CO2-max. kalib. værdi */
		  Ok = PcRxCalCo2Max();
		  NySetup = 1;
		  break;
		case RX_CO2COR:			/* telegram: modtag CO2 korrektionsværdi */
		  Ok = PcRxCo2Cor();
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
      
      // kun i SN947E og SN952
   		case RX_MSGDATA16:
 		  Ok = PcRxMsgData16();		//  Ok indeholder ventilator status (startet = 0x03, stoppet = 0x01)
 		  Ack = 1;
		  break;
		case RX_IREG:               /* telegram: modtag 16 bit register */
		  Ok = PcRxIReg(ComBuf.PcRcvIReg.RegNo, ComBuf.PcRcvIReg.RegData);
		  Ack = 1;
		  //NySetup = 1;
		  break;
		case RX_CTLRW:               /* telegram: modtag styresignal (returner outputdata) */
		  Ok = PcRxCtlRW(ComBuf.PcRcvCtl.CtlData, ComBuf.PcRcvCtl.OutType, ComBuf.PcRcvCtl.CtlBits, PC_ADR);
		  if (ComBuf.PcRcvCtl.OutType == 0)
		      Ack = 1;
		  break;

 		default:;
 	  };
 
  if (NySetup)
	{
	  if (Ok) 
      Ok = InitSetup();
		
    if (Ok) 
      WriteSetup();
		
    if( (i8SelectDevice == SW_SN947_T || i8SelectDevice == SW_SN947_D) )
    {
      Ok = PcTxAck( Ok );	
    }
    else if( i8SelectDevice == SW_SN947_E || i8SelectDevice == SW_SN952 )
    {
      Ack = 1;
    }
	}
 	 
      // TODO JA hack. Er lavet på anden måde i andre moduler
      if ( ComBuf.PcHeader.Cmd == RX_IREG)
      Ok = PcTxAck( Ok );	 
      
  if( i8SelectDevice == SW_SN947_E || i8SelectDevice == SW_SN952 )
  {  
    if (Ack)
    {
      if ( (ComBuf.PcHeader.DstAdr != BROADCAST_ADR) && (!Setup.ShadowMode) )
        Ok = PcTxAck( Ok );
    }
  }

 	InitTimer(TIMER_UTIL, 2000);
 	while ( !TRMT1 AND !Timeout(TIMER_UTIL) )
 	    TrigWatchDog();		/* afvent data afsendt */
 
 	if (!TxRdy OR !TRMT1)
  {
    Ok = 0;		/* fejl i transmission til PC */
  }
 	    
 	InitTimer(TIMER_UTIL, 2);
 	while ( !Timeout(TIMER_UTIL) )
 	    TrigWatchDog();		/* pause før transmitter disables */

 	PcStartRx();

 	return Ok;
}


/*-------------------------------------------
 Check om PC er online:
--------------------------------------------*/
char PcOnline( void )
{  	
  if (RxRdy)
  {
    RxRdy = 0;
		return TRUE;
  }
	else return FALSE;
}



/***********************************************
Slut funktioner PC - kommunikation.
***********************************************/

