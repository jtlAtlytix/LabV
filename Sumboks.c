/********************************************************************
 ** NAVN    :   Laf.c                                               **
 ** PROJEKT :   Ventilatorstyring, SN937.                           **
 ** FUNKTION:   Hovedmodul.                                         **
 ** ENTRIES :   main.                                               **
 **                                                                 **
 ** GLOBALE :   -                                                   **
 **                                                                 **
 ** MODUL TYPE  :   main.                                           **
 **                                                                **
 **                                                                 **
 ** FIRMA   :   SN Electronics                                      **
 ********************************************************************/
/* Opdateringer:

------->  Oprindelse: STD43A (herefter Skb)

2/3-2006:  Kode tilpasset SN937.ain
           Processor: PIC18F6520.
           1. version.

10/3-2006:  Div. ændringer / tilpasninger.

11/3-2006:  Defaultværdier ændret.
            Nyt register, 18: flowreg.rampedel (def. 3 -> 30mV).
            Flowreg: lågepos.indflydelse på setpunkt ændret til 0 %.

12/3-2006:  Funktioner for send/modtag komplet setup tilføjet.
            Trykregulering (2 kanaler) tilføjet.

13/3-2006:  Fejl i forb. med indlæsning af 12V flowføler udbedret.


------->  Oprindelse: Skb (herefter Laf)

13/3-2006:  Offsetindgange tilføjet.
            Mulighed for valg mellem panel og offsetindgange (reg. 24).
            
15/3-2006:  Udgang A4 (udsugning begrænses til ca. 150mV
            Flowrampe påvirker kun udgang A4 (udsugning)

18/3-2006:  Summering er aktiv ved Drift = off.
            Afstil lyd på blitzlampe er aktiv ved Drift = off.
            Ekstern alarm (motoralarm) aktiverer blitzlampe, også ved Drift=off.            

19/3-2006:  Reduktion ved manglende PIR sænker flowreg.setpunkt med 10,0 %

20/3-2006:  Timer PIR_OFF (2 timer) startes ikke ved Drift = off.

22/3-2006:  'Permanent afstil lyd' - via panel - flyttet fra 'Alarm' til 'Drift'.
            Antal sumindgange ændret til 6 (klemme 20..17 og 12..11).
            Udgang A4 (udsugning begrænses til ca. 490mV
            Motoralarm (X1_31) sætter aout A1 til ca. 4 mA.
  
  
------->  Oprindelse: Laf (herefter Laf2)            

22/3-2006:  Din X2_33 kan være offsetindgang eller dørkontaktindgang (reg.25).
            Min. output for udsugning sættes via reg. 26.


30/3-2006:  Ind-/udkobling af lys toggle funktion indført (reg. 27).

30/4-2006:  Ind- / udkobling af DIO X2 indført (reg. 28).

31/7-2006:	Div. tekster vedr. defaultværdier tilpasset de aktuelle defaultværdier.
      (ingen defaultværdier ændret ).


------->  Oprindelse: Laf2 (herefter Laf2flow8)     

28/8-2006:	Support for 8 ch. flowmodul (SN943).
      Ekstra delay (800msek) tilføjet ved skift fra PIR-kanal til flowkanal 0 tilføjet.
      Registerliste udviddet med 2x4 ekstra registre for 8 ch. flowmodul.
      Analog output A1 alarmniveau sættes via register #38.
      Valg af flowmodultype mulig via register #39.
      Mulighed for udkobling af enkeltvis skalering af analoge indgange (reg.37).    
      PIR-status overføres til PC.  			

7/9-2006:	Nye defaultværdier.
      Ain-sum udlæses på A2 når trykregulering ikke er aktiveret.

25/9-2006:	Flowalarm på skab aktiverer blitzudgang (enables via register 40).			
      PSalarm aktiverer alarmlyd og relæ (enables via register 41).
      Alle 4 dørkontaktindgange kan være offsetindgange (register 33).
      Aktiveret offsetindgang enabler 4 første PS-flowalarm.

2/10-2006:	Alarmforsinkelse på 4 første PS-flowmålinger (reg. 42).
      Offsetindgange er aktive, selvom skabet ikke er i drift.
			
	
4/10-2006:	Nye defaultværdier for aout A3 og A4.
      Fejl i forb. med manglende PS-flowalarm ved anvendelse af dørkontaktindgange - udbedret.

25/10-2006:	Et offsetreg for hver analog output (register 3,46,47,48).
      Ain-sum begrænset til indstillet min / max analog output.
      Indikering af motoralarm på aout A1 enables via register 43.
      Mulighed for valg af rel2 funktion: driftrelæ eller alarmrelæ (register 44).
      Mulighed for valg af polaritet for offsetindgange (register 46).
      Mulighed for overførsel af offset (modsat pol.) fra aout A1 til aout A3 (register 45).
      Ekstern alarm er aktiv selv om driftindgang er aktiveret.

13/11-2006:	Fejl i forb. med manglende flowalarm på indgang 5-7, udbedret.

18/12-2006:	Aout A4 værdi ved off vælges via reg. 50 (0: A4 = 0,   1: A4 = Setup.Min.Aout3).
      Disable panel (reg.32 = 0) medfører at ekstern alarm indgang (X1-31) disables.
      Antal offsetindgange ændret til 9 (4 stk. på X1 og 5 stk. på X2). 
      Mulighed for skalering af de 5 offsetindgange på X2 (reg. 51 - 55) i % -
        d.v.s. tallet 100 medfører 1 X og tallet 50 medfører 0.5 X.                 27/9-2021 ændret til 1000 = 1x  og 500 = 0,05x   !!
        Default skalering: 100 -> 1 X. 

7/1-2007:	'Drift' - tilstand efter power-up vælges via register 56.

22/1-2007:	Default antal pos. offset ændret til 9.
      Register 57 vælger offset on/off på X1/34 (lysfunktion er altid aktiv).
			

7/5-2007:	Inverteret PIR -funktion register 58.

11/5-2007:	Hvis PIR-reduktion (funkt. 25) er aktiveret og flowregulering ikke er
      aktiveret - reduceres lågesignalet 30% og flowalarm undertrykkes. Ellers
      reduceres flowreg.setpunkt 10% og flowalarm undertrykkes ikke.

28/5-2007:  Anvendelse af programmerbare tider (via registre) ændret, således at
            der kan anvendes tider længere end 30 sek.
            
13/8-2007:	Alarmrelæ aktiveres af flowalarm. ekstern alarm eller begge (reg. 59).
      Flowinput (1..8) kan sendes til aout A1 (reg. 60).
      Antal offsetskaleringsregistre udviddet til 7 (reg.61 0g 62).
      Flowinput #2-8 kan enables som offsetindgange (reg. 63).
      Ny funktion af sumboksregister (reg. 37):
        0: skab med 1 eller flere låger.
        1: kombineret skab og sumboks.
        2: udelukkende sumboks.
			  
15/8-2007:	Fejl i forb. med håndtering af EEPROMdata antal > 256 - udbedret (nu max 1024 bytes).

21/10-2007: Flowregulering - begrænsning (MAX_RAMPE) ændret til 50%.

4/11-2007:	Hvis 'antal flow offsetindgange' (reg. 63) er >= tot. antal flowindgange (4 eller 8),
      anvendes 1. flowinput også som flow-offsetindgang, ellers anvendes den som flowmåle-indgang.
      Ved drift=off adderes register 64 til output for indblæsning (A3). 
      Hvis sum af analoge indgange overstiger indlæst max sum og reg. 65 == 1, sættes blitzalarm.
      Hvis analog output A3 overstiger max analog output og reg. 65 == 1, sættes blitzalarm.
      Hvis SumBox (reg. 37) == 2 aktiveres lågealarm (1. ain) ikke.
      Antal offsetskaleringsregistre udviddet til 8 (reg.66).

10/11-2007:	Alarmgrænse for ain-sum > indlæst max sum,  ændret til 110% af max.

17/11-2007: Reg. 43 - ny default (0: ikke alarmniveau på A1).

27/2-2008:	Max antal analoge indgange for summering ændret fra 6 til 10.			

13/4-2008:	Alarmrelæ aktiveres (hvis funktion er valgt i reg. 59) hvis en eller flere
      offsetindgange er aktiveret aktiveret.

12/5-2008:	Styring af rumsug på A1 tilføjet (aktiveres via reg. 67).
						
12/5-2008:	Rumsugstyring ændret således at ainsum > max også medfører reduktion af A1 (rumsug).

25/5-2008:	Ekstern alarmindgang (X1/30) trækker relæ (dout9) på X1, uanset om panel er aktivt (reg.32).
      Register 68:
        'Dørkontaktudgang' (X2/34) og 'Tavs blitzalarmudgang' (X2/36)
        aktiveres kun hvis dørkontaktindgang 3 (X2/32) ikke er aktiveret.

26/5-2008:	Yderligere funktioner ved aktivering af reg. 68:
        Indgang 'Dørkontakt 4' (X2/34) inverteres og aktiverer offsetrelæ (hvis reg. 59 = 4).
        Indgang 'TavsAlarm' aktiverer offsetrelæ (hvis reg. 59 = 4).
        Indgang 'Laf 1' (X1/34) aktiverer ikke offsetrelæ.				

10/8-2008:	Paneludgange (X1/30, X1/32, X1/33) og ekstern alarmindgang (X1/31) anvendes som
      offsetindgange når panel er disablet (reg. 32 = 0).          
			
11/8-2008:	Tavs alarm indgang (X2/35) trækker X2-printrelæ.

9/9-2008:	DINOUT_DOOROPEN (X2/34) kan anvendes som ekstern buzzer udgang (reg. 69 = 1).
      DINOUT_DRIFT (X1/33) kan - ved trykreg. - anvendes som balance udgang (reg. 70 = 1).
        Hvis forskellen mellem Tryksignal (AIN/13) og AOUT A2 er mindre end reg. 72  -> balance.
      DINOUT_MAX (X1/32) kan anvendes som PunktsugOK udgang (reg. 71 = 1).
      Flowalarm delay (reg. 4) ændret til generel alarmdelay.
			
2/12-2008:	Ver. 2.20
      Alarm for overskridelse af den elkelte låges max. tilføjet.
      Låge max grænse indlæses i stedet for låge max skalering ('set max sum' knap på PC) når reg 73 = 1.
      Reg. 73 0-stilles automatisk efter indlæsning af grænseværdi.
      Låge max grænse disables (1024) i stedet for låge max skalering ('set max sum' knap på PC) når reg 73 = 2.
      Software version udlæses via reg. 74.
			
3/12-2008:	Ver. 2.21
      Fejl i forb. med manglende undertrykkelse af flowalarm ved opstart - udbedret.
			
8/12-2008:	Ver. 2.22
      Ændring i styring af rumsug - udgang A1. Ny funktion af register 67.
      Ved aktiveret rumsug skaleres temp. ain via registrene 75, 76 og 67.
			
7/1-2009:	Ver. 2.23
      Alarm for overskridelse af den enkelte låges max ændret til at være aktiv for alle aktive 
      analoge indgange - og uanset værdi af register 37 (sumbox).

7/1-2009:	Ver. 2.24
      Alarm for Sum > 110% eller Aout2 > 110% kontrolleres af register 65:
        0: ingen alarm
        1: alarm på blitzlampe (udgang X2/37).
        2: alarm på buzzer
        3: alarm på blitzlampe og buzzer.
				
      Alle analoge indgange kan overskride max (har kun indflydelse på PC-visning).				
			
5/2-2009:	Ver. 2.30
      Mulighed for at bestemme hvilke offsetindgange der der mu påvirke hver af de 4 analoge udgange.
      (register 77(A1),78(A2),79(A3),80(A4))

2/3-2009:	Ver. 2.31
      Korrektion af flowreg.-setpunkt i forhold til lågepos. styres via reg. 82 (0..100,0%)
      Min flowreg.rampe begrænses af register 34 (0..1000/0..10V)
      Max flowreg.rampe begrænses af register 81.(0..1000/0..10V)

26/4-2009:	Ver. 2.32
      Sumboxmode 3 (via register 37)  -> analog output A4 følger ainsum i stedet for AIN 1.

27/4-2009:	Ver. 2.33
      Ny betydning af register 32:
        PanelEnable == 0 -> X1 kort ikke monteret.			
        PanelEnable == 1 -> Panel tilsluttet X1.			
        PanelEnable == 2 -> Offsetindgange på X1 (panelind/udgange).			


3/5-2009:	Ver. 2.34
      Rumsugsstyring ændret således at A1 (reg. 67) eller A2 (reg. 83) kan være rumsugsudgang.
      Ved aktiveret rumsug på A1 skaleres temp. ain via registrene 75, 76, 47 og 67.
      Ved aktiveret rumsug på A2 skaleres temp. ain via registrene 75, 76, 48 og 83.
      Skalering af runsugsstørrelse (A1 eller A2) ved summering for indblæsning (A3) ændret:
        AxRumsug = 100 ->  x 1                                                                             27/9-2021 ændring  ??????
        AxRumsug = 200 ->  x 2
        AxRumsug =  50 ->  x 0.5				
				
4/5-2009:	Ver. 2.35
      Fejl der medførte at A4 kunne gå over 100% - udbedret.
      Fejl i forb. med skalering af analoge indgange ved rumsugsfunktion indkoblet - udbedret.
			

28/5-2009:	Ver. 2.40
      Induviduel summering af antal analoge indgange for hver af de 4 analoge udgange indført.
      4 nye registre:
        84: A1 - antal analoge indgange for sum
        85: A2 - antal analoge indgange for sum
        86: A3 - antal analoge indgange for sum
        87: A4 - antal analoge indgange for sum

9/6-2009:	Ver. 2.41
      Fejl i forb. med rumsug indkoblet og sumboks (reg. 37) = 0 - udbedret.
			
29/6-2009:	Ver. 2.42
      Fejl i forb. med manglende (for lidt) korrektion af rumsug - udbedret.
			
21/9-2009:	Ver. 2.43
      Fejl i forb. med offset enable register for A4 (reg. 80) udbedret.

11/10-2009:	Ver. 2.44
      Ny funktion via register 25:
        Reg. 25 = 0:	PIR ikke aktiv.
        Reg. 25 = 1;	PIR aktiv - reducer luftmængde (efter timeout).
        Reg. 25 = 2;	PIR aktiv - reducer luftmængde og sluk lys (efter timeout).
      Nyt register 88: PIR delay i sek. (max 32000 sek -> 8,8 timer).

14/10-2009:	Ver. 2.45
      Ny funktion via register 25:
        Reg. 25 = 3;	PIR aktiv - reducer luftmængde, samt tænder og slukker lys.
                Lysrelæ og driftrelæ aktiveres/deaktiveres.
      Nyt register 89: Størrelsen af PIR-reduktionen i %.
	

2/11-2009:	Ver. 2.46
      Fejl i forb. med summering for de enkelte udgange - udbedret.
      4 nye registre:
        90: A1 - start analog indgange for sum
        91: A2 - start analog indgange for sum
        92: A3 - start analog indgange for sum
        93: A4 - start analog indgange for sum

8/11-2009:	Ver. 2.47
      Fejl i forb. med summering med sumboxreg. = 1  udbedret (reg. 37).
			
11/11-2009:	Ver. 2.48			
      Ændret virkemåde for funktion 3 i regt. 25:
        Reg. 25 = 3;	PIR aktiv - reducer luftmængde, samt tænder skab og slukker lys og skab.
                Driftrelæ aktiveres/deaktiveres, lysrelæ deaktiveres. 


6/12-2009:	ver. 2.50
      Nye registre:
      Register 94:  Første flowføler for alarm på blitz 1 (X2_37) 1..8.
      Register 95:  Antal flowfølere for alarm på blitz 1 (X2_37) 0..8.
      Register 96:  Første flowføler for alarm på blitz 2 (X2_36) 1..8.
      Register 97:  Antal flowfølere for alarm på blitz 2 (X2_36) 0..8.
      Register 98:  Blitz 1 mode (0: OFF,  1: ON, 2: blink).
      Register 99:  Blitz 2 mode (0: OFF,  1: ON, 2: blink).
			

28/1-2010:	ver. 2.60
      EepRd og WrEep funktioner ændret for anvendelse med compiler ver. 9.51PL2.
      Nyt register 100: 	1..1000 (0,1..100,0%) grænse for lav/høj skift via Rel_X1 (A4)
                0 -> Rel_X1 følger ekstern alarm indgang (X1/31).
      Flowrampetid (reg. 21) indtastes i msek fra 10 msek til 30000 msek (default 1000 msek).
      Flowregulering - fast begrænsning (MAX_RAMPE) ændret til 100%.


23/9-2010:	ver. 2.70
      Luftreduktion aktiveret af inaktiv PIR kan suppleres med lyd (reg. 25 med nye modes - 11,12,13).
			
25/11-2010:	ver. 2.71
      MAX timeout tilføjet (reg. 101 i sek). Default 1 time.

5/12-2010:	ver. 2.72
      Mulighed for udkobling af MAX timeout (reg. 101 = 0).

      Mulighed for flow (tryk) regulering med input fra flowføler 0 (skab) eller
      analog indgang 0..9 via register 24 (FlowRegEnable):
          Register 24 = 0:	ingen regulering
          Register 24 = 1:	regulering via flowføler 1 (index 0, skab).
                Register 24 = x:	regulering via flowføler x (2..8).
          Register 24 = 11..20:	regulering via analog indgang 0..9.

      Mulighed for 2 ekstra (ialt 4) blitzlamper (X2_35 og X2_34):
			
        Register 102:  Første flowføler for alarm på blitz 3 (X2_35) 1..8.
        Register 103:  Antal flowfølere for alarm på blitz 3 (X2_35) 0..8.
        Register 104:  Første flowføler for alarm på blitz 4 (X2_34) 1..8.
        Register 105:  Antal flowfølere for alarm på blitz 4 (X2_34) 0..8.
        Register 106:  Blitz 3 mode (0: OFF,  1: ON, 2: blink).
        Register 107:  Blitz 4 mode (0: OFF,  1: ON, 2: blink).

5/12-2010:	ver. 2.73
      Fejl i forb. med opdatering af blitz 3 (X2_35) udbedret.
			

6/12-2010:	ver. 2.74
      Fejl i forb. med at reg. 105 styrer opdatering af blitz 3 (X2_35) udbedret.
			
23/12-2010:	ver. 2.75
      Register 72 (balanceSetp) ændret far 5% til 100%.

17/4-2011:	ver. 2.80			
      Nye modes i reg. 32 (PanelEnable):
        0: 	X1 modul ikke monteret.
        1:	X1 panel ind/udgange, X1_31 = alarmindgang.
        2:	X1 offsetindgange
        3:	X1 paneltilslutning, X1_31 = CTS indgang (slukker punktsug),
            X2_30..31 er offsetindgange 1,2 (toggle), X2_32..33 er punktsug udgange 1,2.
            Flowindgange 1,2: 71..,81..
						
        4:	X1_31 = CTS indgang (slukker punktsug),
            X2_30..31 er offsetindgange 1,2 (toggle), X2_32..33 er punktsug udgange 1,2.
            X1_34..35 er offsetindgange 3,4 (toggle), X1_36..37 er punktsug udgange 3,4.
            Flowindgange 1,2: 1..,71..
            Flowindgange 3,4: 81..,91..

18/4-2011:	ver. 2.81
      Fejl i forb. anvendelse af offset / enable indgange ved 4 (max antal) flowindgange udbedret.
			
			
10/7-2011:	ver. 2.82
      Register 32 (PanelEnable) ny funktion i mode 3 og 4:
        CTS indgang (X1_31) disabler punktsug udgang (og offset) - d.v.s hvis punktsug var tændt
        før det blev slukket af et aktivt CTS-signalet, tændes det igen når CTS-signalet forsvinder.
	 			
10/7-2011:	ver. 2.83
      Register 32 (PanelEnable) ny funktion i mode 3 og 4:
        Aktiveret CTS indgang (X1_31) slukker 4 punktsug (med toggle funktion) og fjerner offset.
        Deaktiveret CTS-indgang tænder 4 punktsug (incl. offset) - uanset om de tidligere vær slukket.

17/10-2011:	ver. 2.84
      Nyt register 108 (CtsMode) - default 0:
        0: Punktsug forbliver slukket når CTS-signal forsvinder (CTS signal går fra 24V til 0V).
        1: Punktsug tænder når CTS-signal forsvinder (CTS signal går fra 24V til 0V).
        2: Punktsug får status som før CTS signal slukkede dem - når CTS-signal forsvinder (CTS signal går fra 24V til 0V).
	
17/10-2011:	ver. 2.85
      Fejl i forb. med register 108 = 2 ( status huskes ikke ) udbedret.
			
6/12-2011:	ver. 2.86
      Timeout (timer 0) indført for ser. datamodtagelse.

      Nye modes i reg. 33 (OffsetDinEnable):
        0: 	Offsetindgange (X2_30, X2_31, X2_32 og X2_33) ikke aktive.
        1:	Offsetindgange (X2_30, X2_31, X2_32 og X2_33) aktive og flow 0 = flowføler på skab.
            X2_30 enabler flow 1 PS alarm.
            X2_31 enabler flow 2 PS alarm.
            X2_32 enabler flow 3 PS alarm.
            X2_33 enabler flow 4 PS alarm (kun på 8 ch. flowmodul).
        2:	Offsetindgange (X2_30, X2_31, X2_32 og X2_33) aktive og flow 0 = PS flowføler.
            X2_30 enabler flow 0 PS alarm.
            X2_31 enabler flow 1 PS alarm.
            X2_32 enabler flow 2 PS alarm.
            X2_33 enabler flow 3 PS alarm.

6/6-2012:	ver. 2.90
      Nye modes i reg. 35 (LysToggle):
        00:	Driftindgang toggler ikke / lysindgang toggler ikke
        01: Driftindgang toggler ikke / lysindgang toggler
        10:	Driftindgang toggler / lysindgang toggler ikke
        11: Driftindgang toggler / lysindgang toggler (default)


12/6-2012:	ver. 2.91
      Ekstern buzzer (X2_24) kan anvendes selv om offsetindgange er valgt via OffsetDinEnable( reg. 33).
			

5/7-2012:	ver. 2.92
      Reg. 32 (PanelEnable) : mode 3 og 4 toggler ikke.
			
9/7-2012:	ver. 2.93
      Timeout indført på PS1..4 indgange (gælder for reg. 32 mode = 4).
      Timeout tider i reg. 109..112 (svarende til PS1..4). 0-> ingen timeout.

9/7-2012:	ver. 2.94
      Timeout indtastes i min. (reg. 109..112).
			
10/7-2012:	ver. 2.95
      Nyt register (114): 0 -> ingen tavs alarm funktion via DIN_X2_35.
			
11/7-2012:	ver. 2.96
      Fejl i forb. med timeout i toggle mode (reg. 113 = 1) udbedret.
			
1/10-2012:	ver. 2.97
      Nye modes i AlarmRel ( reg. 59):
        1. Flowalarm deaktiverer alarmrelæ (default værdi).
        2. Ekstern alarm (DIN X1_31) deaktiverer alarmrelæ.
        3. Flowalarm og ekstern alarm deaktiverer alarmrelæ.
        4. Aktiveret offsetindgang aktiverer alarmrelæ.

        11. Flowalarm aktiverer alarmrelæ.
        12. Ekstern alarm (DIN X1_31) aktiverer alarmrelæ.
        13. Flowalarm og ekstern alarm aktiverer alarmrelæ.
        14. Aktiveret offsetindgang deaktiverer alarmrelæ.
		
30/10-2012:	ver. 2.98
      Setupfunktion (via pgm. box) 4,5,6,7 fjernet. Herefter ingen setupmulighed via pgm. box.
      Rampe tilføjet offset A1, A2, A3, A4. 
      Nyt register 115 : rampetid i sek.
			
31/10-2012:	ver. 2.99
      Fejl i forb. med rampe med negativ offset - udbedret.
			
11/2-2013:	ver. 3.00
      Rumsug skalering flyttet fra registrene OffsetA1 (47) og OffsetA2 (48) til nyt register RumsugScale (116).
      Offset er nu muligt på A1 eller A2 i rumsugmode.
			
11/2-2013:	ver. 3.01
      Rumsugfunktion ændret:
      Hvis temp.signal for rumsug er <= min reduceres rumsug ved øget udsugningskrav fra stinkskab.

18/2-2013:	ver. 3.02
      Rumsugsfunktion ændret:
        Fejl i forb. med antal skabe > 1 udbedret.
        Fejl i forb. med korrektion af indblæsning ved helt lukket rumsug - udbedret.

20/3-2013:	ver. 3.03
      Ændring af lugepos. for anullering af PIR aktiveret reduktion ændret fra 4% til 25%.
      Ekstern alarm (motoralarm/bagtryksalarm) aktiverer kun blitz 1 når 'FlowAlarmBlitz' (reg. 40) = 1.
      REL_X1 slipper når PIR aktiveres (trækker ved inaktiv PIR og udløb af PIR delay).
      Default HighSpeedSetup (reg. 100) = 0 -> funktion via REL_X1 udkoblet.

20/3-2013:	ver. 3.04
      PIR-status opdateres hver gang der skiftes kanal -> hurtigere PIR.
			
23/4-2013:	ver. 3.05
      RS485 funktion PcTxId fjernet.
            Flowalarm er aktiv under reduktion (PIR ikke aktiveret). Flowalarmgrænse reduceres tilsvarende.
      Default: Driftrelæ

24/6-2013:	ver. 3.10
      Flowalarm undertrykkes i 10 sek. (tidligere 15 sek.) efter energimode er ophørt (PIR aktiveret).
      Hvis flowalarm er aktiv (i mere end 10 sek.) i energimode, undertrykkes alarm ikke ved ophør af energimode.
      Flowoffset og flowalarm kan anvendes samtidig (reg. 5..12 indeholder 2 grænser hhv. offset og alarm - f.eks. 220)
      Nye defaultværdier (8 stk.) for flowoffset/flowalarm: 320 (offsetgrænse: 30, alarmgrænse: 20).
      Alarm enables for offset-flowindgange når signalet har været over offsetgrænsen.

13/8-2013:	ver. 3.11
      Ny modes i reg.44 (Driftrel):
        0: Alarmrelæ
        1: Rel 2 er driftrelæ
        2: Rel_X1 er driftrelæ.
				
21/9-2013	ver 3.20
      Ny hardware ver. 3.3
      Ny CPU: PIC18F67K22 m. 12 bit A/D conv.
      Ingen XTAL - int osc. anvendes.
      12 bit A/D resultat ændret til 10 bit.
			

24/9-2013	ver 3.21
      Testprogram includeret.
      Registre 117..122 medtaget (for endnu ikke implementeret modbus og ser. punktsug).
      Testprogram aktivere ved at kortslutte DIO4 / pin 4 og 10 under power-up.
			
27/9-2013	ver 3.22			
      Efter power-up tænder lysdiode i 1 sek. efter indlæsning af data.
			
			
2/10-2013	ver 3.23
      Flowreg. udenfor grænse (+/- BallanceSetpunkt /reg. 72) aktiverer alarrelæ.


26/12-2013	ver 4.00
      Ny mode i register TavsAlarmAktiv (114): 
        0 -> ingen tavs alarm funktion via DIN_X2_35 eller DIN_X2_34 (default)
        1 -> Tavs alarm funktion via DIN_X2_35.
        2 -> Tavs alarm funktion via DIN_X2_34.

      Håndtering af op til 50 punktsugpaneler (adr.26..76) og 1 stk. energipanel (sidste af anvendte adr.) tilføjet.
      Håndtering af rum-PIR føler tilføjet (DIN X2_35).
      Nye registre:
      117:  start seriel panel (1.flowføler) 0..7  (default 0)
      118:  antal paneler (incl. energipanel) 0..50 / adr. 26..76 (default 0)
      119:  Energipanel tilkoblet 0..1 (default 0)
      120:  Energimode delay (hvis ingen energipanel) i min. (default 180 min.)
      Paneler opdateres med 1 sek. imellem hver.
      Hvis PC-master detekteres, eller hvis der detekteres en adresse (bit 9 = 1) til en anden styring (SN937 eller SN950) i perioden hvor der afventes adresser,
      startes 60 sek. delay før kommunikation med punktsug genoptages.
      Hvia et telagram sendt til master-adr. ikke er afsendt fra en af punktsug-slaverne (adr. 26..76) kaseres telegrammet. 
      Hvia et telagram sendt til master-adr. ikke er afsendt fra den adresserede punktsug-slave kaseres telegrammet. 
      AddOffset funktion behandler alle offset 'indgange' > 12 som offset nr. 12.

      Ny mode i reg. 113: 2 -> toggle uden sluk (kun timeout)  (ver. 3.24)

      PS1..4 timeout (reg. 109..112):  værdien -1 -> ingen timeout  (ver. 3.25).
      Ved udløb af PIR-tid (energimode påbegyndes) forsinkes reduktionen af lufthastigheden i 60 sek.

      Nyt register (121) for anfgivelse af max for energipanel. Max uden offset: 1000  (ver. 10.222)

      Register 121 ny funktion: stinkskabets andel af den samlede indblæsningsmængde (1000 -> 100%)  (ver. 10.232)
      Nyt register 122: max indblæsning i forhold til skaleret max ( 	1000 -> max luftmængde er til rådighed)

      Telegrammer (egen protokol) accepteres i 8 bit og 9 bit (adresse markering) mode. Telegrammer sendes i 9 bit mode.
      MODBUS implementeret.
						
      Nyt register 123 (MBA3Scale): skalering af modbus udlæsning af Tryk Rum 1  (100 -> 1.00).   (tidligere A3 skalering)
      Nyt register 124 (MBA4Scale): skalering af modbus udlæsning af Tryk Rum 2  (100 -> 1.00).   (tidligere A4 skalering)

      Nye registre:
        Rum1TrykSetp ( register 125 ): 0..500 / 0..50,0 PA
        Rum1LuftSetp ( register 126 ): 500..1000
        Rum2TrykSetp ( register 127 ): 0..500 / 0..50,0 PA
        Rum2LuftSetp ( register 128 ): 500..1000
        TrykFunk ( register	129 ): 	0 -> trykreg. off
                      1 -> trykreg. on


12/1-2014	ver 4.01
      Nye MODBUS adresser: 
        130: Drift (kopi)
        131: Rumtryk stue ok
        132: Trykreg. rum1
        133: tryk rum1
        134: tryk rum2

		
23/2-2014	ver 4.011
      Ny timeoutfunktion for MODBUS.
      Pause efter detektion af transmitter empty til RS485-bus sættes til input (Rx).
      Trykregulering i rum 2 er muligt selv om ExtBuzzerX2_34 (reg. 69) er sat = 1.
			
6/6-2014:  ver 4.03
           (Ver. 4.02 anvendt til spec. trykdifferes-program)
      Start af ser. punktsug (offset aktiveres), aktivering DRIFT, MAX, ALARM, LYS og ændring af lågepos. starter timer -
      svarende til aktivering af RumPir.
      1. serielle panel anvender altid offset 1 (svarende til X2/30) uanset værdien af reg. 117 (StartSerPanel).
      Reg. 117 bestemmer udelukkende om data kommer fra flow 0 eller 1.
      Nyt register (130) styrer om der kommunikeres med punktsugpaneler med sw. ver. >= 10.20.
      Afstillyd til / fra punktsugpaneler håndteres (kræver SN947 sw. ver. 10.20 eller højere).
      Register 131 og 132 er medtaget for kompatibilitet med senere sw. for håndtering af digitale motorstyringer.
      Trykregulering ændret til 'oprindelig' version for anvendelse sammen med analog trykvisningspanel og uden MODBUS styring.
				
26/8-2014:  ver 4.04
      Modbusmode aktiveres kun hvis der detekteres et fejlfrit (CRC ok) MODBUS telegram.
      Modbus timeout (3,5msek) anvendes ikke hvis SLAVEconnector er isat pgmbox connector (8 pol hvid conn.)
			
2/10-2014:  ver 4.05
      Offset nr. 9..49 (bortset fra 14) størrelse bestemmes af reg. 66 (OffsetScale8).
      Offset nr. 14 (X2_35 / Rum Pir) størrelse bestemmes af reg, 131 (OffsetScalePir).
      Flowalarm fra punktsugspaneler aktiverer alarmrelæ som on-board flowalarmer.

29/10-2014:  ver 4.06
      Nyt register ModbusBaudrate (reg. 132) tilføjet:
        0: 9600,
        1: 19200,
        2: 38400,
        3: 57600.
      Isat PGM-stik medfører 9600bps (uanset værdien i reg. 132).
      Nye modbus register-adresser.
      Nye registre for A3 og A4 Modbus offset skalering (reg. 133 og 134).

16/11-2014:  ver 4.07
            COM2 ( via modul SN953) tilføjet.
            Kun MODBUS protokol.
            Register 132 (baudrate) påvirker kun COM2 (COM2 kører altid 8 databit, no parity, 2 stopbit)
            ( COM1 kører altid 9600, 8 databit, no parity, 1 stopbit).
            Modbus adresser som specificeret af ABB for dissektionsstuer.
            Modbus registre opdateres ikke, default data for test af modbuskommunikation.

19/11-2014:  ver 4.08
            Paritetsgenerering / check tilføjet.
            COM2 kører altid 8 databit, EVEN parity, 1 stopbit.
            Fejlhåndtering ændret i Modbus funktionerne 03 og 06.
            Modbus funktion 16 (write multiple registers) tilføjet.

8/12-2014:  ver 4.081
            Div. mastermode funktioner tilføjet.

14/12-2014:  ver 4.082
            Modbusregister 40017 flyttet til intern registermap på plads 157 for læsning sammen med øvrige 40xxx registre.
            Modbus register 10010 (fællesfejl sumbox) opdateres med slave-kommunikationsfejl-status.

 16/12-2014:  ver 4.083
            Fejl i forb. med at modbuscomm. kunne afbryde master / slave comm. ( i 1 min. )  - udbedret.
            Spjældstilling fra spjæld- og trykstyringer begrænset til 1000.

 7/1-2015:  ver 4.084
            Dørkontaktsignaler overføres serielt til trykstyringerne (SN949/TKsum)

15/2-2015:  ver. 4.100
            Serielle styringer håndteres ( rs485 adresse 1..25).
            Summering af luftmængder fra serielle styringer (for indblæsning via A3) håndteres.
            Serielle kanaler i sumsetup register benævnes 10....

23/2-2015:  ver. 4.101
            Fejl i forb. med summering på A3 (i ikke mastermode) udbedret.

7/3-2015:  ver. 4.102
            Kommunikation med alarmpanel (SN955) tilføjet.
            Nye modes i reg. 29 (System.Setup.Reg.TrykRegEnable) :
                reg. 29 == 0:  ingen regulering
                reg. 29 == 1;  regulering med setpunktspring og dørkontakter.
                reg. 29 == 2:  regulering uden setpunktspring og dørkontakter.

 8/3-2015:  ver. 4.103
          Div. Modbusregistre opdateres.
            206: sum udsugning,
            210: sum indblæsning,
            202: tryk i rum
            211: alarm i rummet,
            212: Driftsignal (evt. tavs alarm).

 15/3-2015:  ver. 4.104
      Ny mode i register TavsAlarmAktiv (114):
        0 -> ingen tavs alarm funktion via DIN_X2_35 eller DIN_X2_34 (default)
        1 -> Tavs alarm funktion via DIN_X2_35.
        2 -> Tavs alarm funktion via DIN_X2_34.
                3 -> Tavs alarm styres via Modbus reg. 212 eller fra master / sumboks via. RS485.
                4 -> Tavs alarm styres via Modbus reg. 105.
            RumPir kan aktiveres ved skrivning til modbus reg. 303.
            Alarmlyd kan slukkes ved skrivning til modbusreg. 105.

22/3-2015:  ver. 4.105
            Fejl i forb. med at bagtryks- og lugealarm meldes selvom stinkskab ikke er i drift - udbedret.
            Bagtrykalarm medfører Flow = 0,0 ms på alarmpanel.
            Max alarm vises med lugepos = 100% på alarmdisplay.
            Comm.fejl indikeres i modbusreg. 304.

22/4-2015:  ver. 4.106
            Trykregulering: mulighed for valg af fortegn for TrykInput og TrykSetpunkt (for Modbus data og alarmpanel).
            Fortegn vælges via fortegn i System.Setup.Reg.Rum1TrykSetp (reg. 125).
            Reg 125:  <= +-1   -> setpunkt via analog input (fortegn som register 125)
                      >  +-1   -> register 125 er setpunkt.
            Fejl i forb. med at kommunikationsfejl kunne medføre forkerte sumdata til indblæsning - udbedret.

25/4-2015:  ver. 4.107
            Trykregulering:  reg. 127 korrigerer setpunktinput, klm. 14 (1000 -> x1,000)
                             reg. 128 korrigerer trykinput, klm. 13 (1000 -> x1,000)
            Uoverensstemmelse imellem punktsugindgangsnr og flowkanalnr (for visning på alarmpanel) udbedret.

3/5-2015:   ver. 4.108
            Modbusregistre: 'type' i alle kanaler initialiseres (= 0) før evt. opdatering.
            Datasøgning (i modbusregistre) for alarmpanel udføres kun i dataområdet for aktive styringer.

4/5-2015:   ver. 4.109
            Data (type m.v.) til alarmpanel begrænses for at undgå skrivninger forkerte steder i SN955 RAM.

7/8-2015:   ver. 4.110
            Testprogram tilpasset ver. 4.109 (ser. ch. 2 disables før test).
            sw. ver. vises øverst på skærmen.
            Fejl i forb. med at ændring af baudrate (reg.132) ikke slog igennem før efter en power up - udbedret.

7/8-2015:   ver. 4.111
            Fejl i forb. med at teksten 'ingen default setup' udskrives under normal power up - udbedret.
            Default setupdata skrives kun når alle 3 gennemløb af testprogrammet har været fejlfri.

13/9-2015:   ver. 4.112
            Korrektion af A3 offset via Modbus reg. 114.
                Korrektionsværdien er -1000..+1000 svarende til  -100,0..+100,0 % af tilladt korrektion.
                Min. korrigeret A3 bestemmes af register 149 (MBA3OffsetMin).
                Max. korrigeret A3 bestemmes af register 150 (MBA3OffsetMax).
            Reg, 206, 210 og 211 enables/ disables kun af MBreg. 212 når reg 114 (TavsAlarmAktiv) er forskellig fra 3.
            Hvis Ch 1 på serielt forbundne styringer og sumboks er trykstyring, medtages luftmængden ikke i sum af udsugning (MB reg. 210).

27/9-2015:   ver. 4.113
            Ved trykstyring (type 5 i reg 135..) overføres værdien i dataindex 5 (luftmængde) som 0 / luftmængde ukendt.
                Trykinput overføres i stedet via dataindex 7 (lågepos). Sw i evt. slave med trykstyring skal derfor udskiftes hvis sw i sumboks udskiftes.
            Hvis Ch 1 på serielt forbundne styringer og sumboks er trykstyring, medtages luftmængden (incl. offset) i sum af udsugning (MB reg. 210). Modsat tidligere ver. 4.112 !!
            'Rum1TrykSetp' (reg. 125): default ændret fra 100 til 0, således at tryksetpunkt hentes fra ain klm. 14.
            Hvis antal analoge indgange  ændres via reg. 1 og 'AoutSumStart' (reg. 90..93) er mindre end 10 (summering af analoge indgange),
            sættes 'AoutSumAntal' (reg. 84..87) = antal analoge indgange og 'AoutSumStart' sættes til 0.
            Nyt register (151) for invertering af RumPir (Din klm. X2/35) tilføjet. Default 0 -> ikke inverteret.

            Ændrede modes i reg. 29 (System.Setup.Reg.TrykRegEnable) :
                reg. 29 == 0:  ingen regulering
                reg. 29 == 1;  regulering med setpunktspring og alle dørkontakter.
                reg. 29 == 2;  regulering med setpunktspring og kun en dørkontakt (X2/32). X2/32 er udkoblet for offsetanvendelsen ( alle mode s).
                reg. 29 == 3:  regulering uden setpunktspring og dørkontakter.

            Afstillyd i en styring medfører afstillyd i alle styringer.

18/10-2015:   ver. 4.114
            Reg. 149 ny funktion: max negativ offset.
            Reg. 150 ny funktion: max positiv offset.

18/10-2015:   ver. 4.115
            Fejl i forb. med at offset blev begrænset af reg. 149 og 150, selv om MODBUS offset reg. 114 var 0 - udbedret.
            Modbus offset reg. 114 init. til 0 ved programopstart.

17/11-2015:   ver. 4.116
            Nyt MODBUS reg. 213: luftbalancefejl (ved trykstyring).
      Ny mode (5) i register TavsAlarmAktiv (114):
        0 -> ingen tavs alarm funktion via DIN_X2_35 eller DIN_X2_34 (default)
        1 -> Tavs alarm funktion via DIN_X2_35.
        2 -> Tavs alarm funktion via DIN_X2_34.
                3 -> Tavs alarm styres via Modbus reg. 212 eller fra master / sumboks via. RS485.
                4 -> Tavs alarm styres via Modbus reg. 105.
                5 -> Tavs alarm og sluk anlæg styres via Modbus reg. 212 eller fra master / sumboks via. RS485. Reg. 212 = 0 -> anlæg slukket.
            Reg, 206, 210 og 211 enables/ disables kun af MBreg. 212 når reg 114 (TavsAlarmAktiv) er forskellig fra 3 og 5.
            Modbus reg. 201 opdateres nu:
                0:  dør lukket
                1:  dør åben
            System.Setup.Reg.StartSerPanel (reg. 117) bestemmer nu både start flowkanal og start offset nr.

22/11-2015:   ver. 4.117
            Fejl i forb. med at stinkskab på slavestyring ikke kunde tændes igen i energimode (sendt fra sumboks) - udbedret.
            Fejl i forb. med at offset ikke var aktiv i energimode (sendt via modbus reg. 212) - udbedret.

8/12-2015:   ver. 4.118
            Fejl i forb. med at flowalarm fra ser. punktsug ikke vises i modbus reg. 211 (alarm i lab) udbedret.

12/5-2016:   ver. 4.119
             Nyt register (152) for bestemmelse af max lugeændring (indenfor 1 sek.) for udkobling af trykregulering.
             Nyt register (153) for bestemmelse af tryksetpunkt-offset ved lugeflytning > reg. 152.
             Ny anvendelse af TrykSpringEnable (reg. 31):
                0: trykspring udkoblet
                1: motor følger lugeindgang ved trykspring (oprindelig funktion)
                2: tryksetpunkt adderes (ved lugelukning) eller fratrækkes (ved lugeåbning) offset (register 153 værdi) ved trykspring.

14/6-2016:   ver. 4.120
             RS485 adresse > 25 medfører ikke længere at forskellige områder af hukommense (registre m.v.) overskrives pga. MODBUS reg. opdatering.
       Nye modes i AlarmRel ( reg. 59):
        1. Flowalarm deaktiverer alarmrelæ (default værdi).
        2. Ekstern alarm (DIN X1_31) deaktiverer alarmrelæ.
        3. Trykfejl, flowalarm og ekstern alarm deaktiverer alarmrelæ.
        4. Aktiveret offsetindgang aktiverer alarmrelæ.
 *   5. Trykfejl deaktiverer alarmrelæ.

        11. Flowalarm aktiverer alarmrelæ.
        12. Ekstern alarm (DIN X1_31) aktiverer alarmrelæ.
        13. Trykfejl, flowalarm og ekstern alarm aktiverer alarmrelæ.
        14. Aktiveret offsetindgang deaktiverer alarmrelæ.
 *	15. Trykfejl aktiverer alarmrelæ.

            Nye registre for styring af serielle punktsug tilføjet:
                Reg. 154..161: punktsug offsetscale 1..8  ( 0..100% ).
                Offsetstørrelse for punktsug nr. 9..49 er ens og bestemmes af reg. 161.
                Reg. 162.165: punktsug offset enable A1..A4 ( bit 1,2,4,8,16,32,64,128 ).
                Offset enable for punktsug nr. 9..47 bestemmes af bit 128.

            Max antal styringer (SN937 og SN950) sammenkoblet via RS485 ændret til 23 - incl. sumboks.
            Alarmstatus (0..1) for ser. punktsug 1..25 registreres i modbus registre 401..425.
            For psug paneler 26..50 opdateres kun fællesalarm.
            Modbus reg. 300 opdateres med kemiskab (mont. på sumboks) alarmstatus.
            Modbus reg. 301 opdateres med ser. psug alarmstatus (mastermode).
            Modbus reg. 302 opdateres med LAF-bænk (mont. på sumboks) fælles alarmstatus (DIN X2/34).
            Modbus reg. 214 opdateres med fælles alarm for stinkskabe (mastermode).
            Modbus reg. 215 opdateres med status af forceret drift-indgang (DIN X2/33)

25/6-2016:   ver. 4.121
            Modbusreg. 202, 203, 204, 205 opdateres med tryk og tryksetpunkt uanset trykregulering aktiv eller ikke aktiv.
            Reg. 126 (Rum1LuftSetp) styrer fortegn for MB reg. 203 og 205:
                >=0 : positiv værdi i modbus reg. 203 og 205.
                <0  : negativ værdi i modbus reg. 203 og 205.

2/8-2016:   ver. 4.122
            Fejl i forb. med at MB systemregistre blev læst (via modbusinterface) med et offset på +32 -  udbedret.
            Fejl i forb. med at dørkontakt 3 (X2/32) var aktiv, selv om TrykregEnable (reg. 29) var >= 3 (ingen dørkontakter aktive) - udbedret.
            Dørkontakt 3 (X2/32) anvendes i flowreg/trykreg når FlowRegEnable > 10.

5/8-2016:   ver. 4.123
            Fejl i forb. med at tryk ikke blev udlæst korrekt på alarmpanel ved dør åben i flowregulering (tryk mode)- udbedret.
            Fejl i forb. med at alarm ikke var aktiv ved dør åben i flowregulering (tryk mode)- udbedret.

6/10-2016:   ver. 4.124
            Ved ser. comm.fejl gemmes slaveadresse i MBreg. 305. Slettes via MB skrivning.
            Alarmpanel (sn955) returdata flyttet fra MB reg. Spare5[] til Dummy308[].
            Comm. fejl (max 5 stk.) registreres i MBreg. Spare5[] med hhv. comm cycle tæller og slaveadresse.
            Uart modtager tømmes helt ved RC-interrupt og ved timeout. OERR slettes ligeledes.

            Rumsugfunktion ??

13/10-2016:   ver. 4.125
            Modtageradresse i svar på telegram 'PcRcvMltCtl' ændret fra 128 til aktuel adresse på afsender af telegrammet.
31/10-2016:   ver. 4.126
            For test: DIO X2/37 (DOUT_BLITZ, DIO3-pin8) sættes kortvarigt ved comm. fejl.

6/11-2016:   ver. 4.127
            RS485 comm. (SN protokol)kun i 9 bit mode.
            Com1: kun SN protokol.
            UART modtager tømmes ikke ved timeout.

7/11-2016:   ver. 4.128
            For test: DIO X2/36 (DOUT_BLITZ2, DIO3-pin7, RE5) sættes, resettes i interrupt ( for tidsmåling)

8/11-2016:   ver. 4.129
            Aktivering af RE5 i interruptrutine ( for test) fjernet.
            Nye muligheder for flowregulering via register 24 (FlowRegEnable):
                    Register 24 = 0:	ingen regulering
                    Register 24 = 1:	regulering via flowføler 0 (skab).
                    Register 24 = 2:	regulering via flowføler 0 (skab), rampe begrænses til kun pos. rampe.
                    Register 24 = 11..20:	regulering via analog indgang 0..9.

13/11-2016:   ver. 4.130
            DIO X2/37 (DOUT_BLITZ, DIO3-pin8) sættes kortvarigt ved comm. fejl ( for test) - fjernet.
            Når MasterMode = 1 accepteres adresse 128 (PC_ADR) igen som modtageradresse.

26/11-2016:   ver. 4.131
            MBreg. 106 = 1 hvis stinkskab, punktsug ATS, kemiskab, lafbænk, ATS og ser. punktsug er aktiveret og enablet via reg. 135..142.
            MBreg. 106 opdateres i mastermode og standalone mode.
            Ny mode i reg. 41 (PSAlarmBuzzer):
                0: punktsugalarm aktiverer kun blitz.
                1: punktsugalarm aktiverer buzzer og relæ (hvis enablet via reg. 59, AlarmRel).
                2: punktsugalarm aktiverer kun relæ (hvis enablet via reg. 59, AlarmRel).
            MB reg. 100 opdateres nu med driftstatus for stinkskab på sumboks (hvis enablet via reg. 135..142).
            Hvis forceret drift ikke er aktiveret via din (X2/34), kan forceret drift aktiveres / deaktiveres via MBreg. 115.
            Ny rumsugfunktion (kun A2 er ok).
              Rumsugregistre:
                67, 83  (A1, A2)
                116: rumsugstørrelse i m3
                166: stinkskabsstørrelse i m3
                167: indblæsningsstørrelse i m3
              Rumsugmodes:
                0: ingen rumsug
                1: A1/2 lukker umiddelbart når stinkskab åbner (AINx styrer rumsug).
                2: A1/2 lukker først når A3 >= max (AINx styrer rumsug).
                11: som 1    (MB216 styrer rumsug).
                12: som 2    (MB216 styrer rumsug).

8/12-2016:   ver. 4.132
            Reg. 75 og 76 nye defaultværdier:  0, 1000.
            Reg 116, 167 nye defaultværdier: 2000, 2000.
            Rumsug på A1 tilføjet.
            Fejl i forb. med rumsug aktiveret og mere end 1 stinkskab (Ain > 2) - udbedret.
            NY mode i PirEnable (reg. 25):
                  0	// PIR ikke aktiv
                  1	// PIR aktiv - reducer luftmængde og deaktiver DIO_X2_36.
                  2	// PIR aktiv - reducer luftmængde, deaktiver DIO_X2_36 og sluk lys.
                  3	// PIR aktiv - reducer luftmængde og tænd/sluk skab, sluk lys.
 * 5	// PIR aktiv - reducer luftmængde og tænd/sluk skab, lys slukkes ikke.

                  11	// PIR aktiv - reducer luftmængde og deaktiver DIO_X2_36 + lyd.
                  12	// PIR aktiv - reducer luftmængde, deaktiver DIO_X2_36 og sluk lys + lyd.
                  13	// PIR aktiv - reducer luftmængde og tænd/sluk skab, sluk lys + lyd.
 * 15	// PIR aktiv - reducer luftmængde og tænd/sluk skab, lys slukkes ikke.

31/12-2016:   ver. 4.133
            Mulighed for brugerbestemt ID på alarmpanel ( f.eks. Stinkskab 17 ) via reg. 135..142.
            Mulighed for at springe over visning af en eller flere kaneler ved at angive type > 6 i reg. 135..142.
            Ændrede / nye modes i reg. 29 (System.Setup.Reg.TrykRegEnable) :
                reg. 29 == 0:   ingen regulering
                reg. 29 == 1;   regulering med setpunktspring og alle dørkontakter,
                                  fortegn for Tryk og Tryksetpunkt i MB-registre og alarmpanel - bestemmes af reg. 125 og 126.
                reg. 29 == 2;   regulering med setpunktspring og kun en dørkontakt (X2/32). X2/32 er udkoblet for offsetanvendelsen ( alle mode s).
                                  fortegn for Tryk og Tryksetpunkt i MB-registre og alarmpanel - bestemmes af reg. 125 og 126.
                reg. 29 == 3:   regulering uden setpunktspring og dørkontakter.
                                  fortegn for Tryk og Tryksetpunkt i MB-registre og alarmpanel - bestemmes af reg. 125 og 126.

                reg. 29 == 11;  regulering med setpunktspring og alle dørkontakter,
                                  fortegn for Tryk og Tryksetpunkt i MB-registre og alarmpanel - bestemmes DIN X2/30 (21 -> X2/31, 31-> X2/32..).
                reg. 29 == 12;  regulering med setpunktspring og kun en dørkontakt (X2/32). X2/32 er udkoblet for offsetanvendelsen ( alle mode s).
                                  fortegn for Tryk og Tryksetpunkt i MB-registre og alarmpanel - bestemmes af DIN X2/30 (22 -> X2/31, 32-> X2/32..).
                reg. 29 == 13:  regulering uden setpunktspring og dørkontakter.
                                  fortegn for Tryk og Tryksetpunkt i MB-registre og alarmpanel - bestemmes af DIN X2/30 (23 -> X2/31, 33-> X2/32..).

                Fejl i forb. med at MBreg 'Alarmtilstand' (SystemDetails[]) i sumboks ikke blev opdateret - udbedret.
                MBreg 215 (ForceretDrift) opdateres nu både med status af Din_X2_34 og med status af MB reg 115(ForceretDriftCts.
                Fejl i forb. med opdatering af MB reg 106 udbedret.

      Nye modes i reg. 35 (LysToggle):
        00:	Driftindgang toggler ikke / lysindgang toggler ikke
        01: Driftindgang toggler ikke / lysindgang toggler
        10:	Driftindgang toggler / lysindgang toggler ikke
        11: Driftindgang toggler / lysindgang toggler (default)
 *	12:	Driftindgang toggler / lysindgang toggler ikke + puls ved PIR timeout (for lys sluk).
                Reg. 168 bestemmer pulslængde i msek. ved reg. 35 mode 12.

            Fejl i forb. med manglende forsinkelse (60 sek.) af reduktion efter PIR timeout - udbedret.
            Fejl i styring af A3 (indblæsning) i forb. med valg af A1 rumsugsfunktion - udbedret.

            Nyt register 169 for valg af pause i MasterMode (comm. med slaver suspenderes). Tid indtastes i min.
              Pausetiden 0-stilles efter brug.

31/12-2016:   ver. 4.134
            Flowregulering (reg. 24 != 0):
                Reg. 24 <  11 (flowregulering): ballancefejl medfører alarm på skabet.
                Reg. 24 >= 11 (trykregulering): ballancefejl medfører ikke alarm på skabet.

            Trykregulering (reg. 29 != 0):
                Ballancefejl medfører ikke alarm på skabet.

2/2-2017:   ver. 4.135
            Fejl i forb. med at alarm for offsetindgange 6..9 (X1/34..37)altid var enablet - udbedret.
            Fejl i forb. visning af rumtryk på ch. 3 (reg. 137 = 5) og punktsug på alle øvrige kanaler udbedret.
                Punktsug 3..7 blev vist en kanal forskudt på SN955.

24/3-2017:   ver. 4.136
            Fejl i forb. med at aktiverede offset ikke kan få A3 til at overskride sin max indstilling (i rumsug mode) - udbedret.

            MBreg 306 (energidrift) tilføjet.
            Reg. 151 (RumPirInverteret) - ny modes:
                00:	rum PIR indgang ikke inverteret, MB PIR ikke inverteret.
                01:	rum PIR indgang      inverteret, MB PIR ikke inverteret.
                10:	rum PIR indgang ikke inverteret, MB PIR      inverteret.
                11:	rum PIR indgang      inverteret, MB PIR      inverteret.

26/3-2017:   ver. 4.137
            Fejl i forb. med håndtering af mode 1 og 2 i register 151 (RumPirInverteret) - udbedret.
            Energimodedelay (fra Energipanel eller reg. 120) nu altid min. 15 sek.

1/4-2017:   ver. 4.138 
            Ballancefejl (trykfejl) opdaterer nu også MBreg. 211.
            Ændring i lågessignal registreres kun når System.Setup.Reg.AinNbr > 0.
      Ny modes (3..13) i reg.44 (Driftrel):
        0: Alarmrelæ
        1: Rel 2  er driftrelæ  - drift -> relæ trukket
        2: Rel_X1 er driftrelæ  - drift -> relæ trukket
      *	3: Rel_X2 er driftrelæ  - drift -> relæ trukket
      * 11: Rel 2  er driftrelæ  - drift -> relæ ikke trukket
      * 12: Rel_X1 er driftrelæ  - drift -> relæ ikke trukket
      * 13: Rel_X2 er driftrelæ  - drift -> relæ ikke trukket
 
      Ny mode (6) i register TavsAlarmAktiv (114):
        0 -> ingen tavs alarm funktion via DIN_X2_35 eller DIN_X2_34 (default)
        1 -> Tavs alarm funktion via DIN_X2_35.
        2 -> Tavs alarm funktion via DIN_X2_34.
                3 -> Tavs alarm styres via Modbus reg. 212 eller fra master / sumboks via. RS485. Reg 212 = 0 -> tavs alarm
                4 -> Tavs alarm styres via Modbus reg. 105.
                5 -> Tavs alarm og sluk anlæg styres via Modbus reg. 212 eller fra master / sumboks via. RS485. Reg. 212 = 0 -> anlæg slukket.
                6 -> Tavs alarm og sluk anlæg styres via Modbus reg. 212 eller fra master / sumboks via. RS485. Reg. 212 = 1 -> anlæg slukket, Driftrelæ trykket.
                     Kun MBreg 212 håndterer driftrelæ.
            
            Nyt register: MBRel (reg. 171) for vag af modbusstyret register ( relækoder som i reg. 44)

17/4-2017:   ver. 4.139
            Fejl i forb. med at A1 og A2 ikke blev clampet til 0 (i rumsugmode) inden tillæg af offset - udbedret.
            Alarm Kemiskab (MB 300) og LAF fællesalarm (MB302) opdaterer nu også MB reg. 211.
            Punksugalarm (seriel) opdaterer nu også MB reg. 213 (luftbalancefejl).
            Fejl i for med at A1 rumsug ikke korrigeres korrekt i rumsugmode 1 og 11 - udbedret.
            I rumsugmode 13 og 14 styres rumsug af reg. 174, offsettes af register 175 og begrænses af register 173 (og 172).
            Nye registre tilføjet:
                172 (A1MinOut): min A1 output 0..1000 / 0..10,00V
                173 (A2MinOut): min A2 output 0..1000 / 0..10,00V
                174 (RumsugSignal): Rumsug styresignal 0..1000 / 0..10,00V
                175 (RumsugOgffset): Rumsug offset i energimode 0..1000 / 0..10,00V
 
24/4-2017:   ver. 4.140
            PIR reduktion af alarmgrænse håndterer nu kombineret alarmgrænse og offsetgrænse i reg. 5..12 (f. eks. 320).
            Flowalarmgrænse sænkes nu også i flowreg. mode (reg. 89 bestemmer reduktion i % af setpunkt).

28/6-2017:   ver. 4.141 
            Fejl i forb. med overførsel af 'Afstil alarm signal' imellem slave-styringer (937,950) og punktsug-alarmpaneler (947-2, 952) - udbedret.
            Skabet er tændt når lugepos. er over værdien i Setup.System.Reg.LugePosDrift (reg. 176). Når lugepos. er under værdien i registret, kan skabet slukkes på panelet.
      Nye modes i AlarmRel ( reg. 59):
        1. Flowalarm deaktiverer alarmrelæ (default værdi).
        2. Ekstern alarm (DIN X1_31) deaktiverer alarmrelæ.
        3. Trykfejl, flowalarm og ekstern alarm deaktiverer alarmrelæ.
        4. Aktiveret offsetindgang aktiverer alarmrelæ.
          5. Trykfejl deaktiverer alarmrelæ.
        6. Alle fejl i sumboks, slave-styringer og punktsugpaneler deaktiverer alarmrelæ (som indikeret i MBreg. 211 / alarm i lab).

        11. Flowalarm aktiverer alarmrelæ.
        12. Ekstern alarm (DIN X1_31) aktiverer alarmrelæ.
        13. Trykfejl, flowalarm og ekstern alarm aktiverer alarmrelæ.
        14. Aktiveret offsetindgang deaktiverer alarmrelæ.
        15. Trykfejl aktiverer alarmrelæ.
        16. Alle fejl i sumboks, slave-styringer og punktsugpaneler aktiverer alarmrelæ (som indikeret i MBreg. 211 / alarm i lab).
  
 1/9-2017:   ver. 4.142
            System.Setup.Reg.LugePosDrift (reg. 176):
                    lige tal:   Alarm LED lyser ved DRIFT OFF.
                    ulige tal:  Alarm LED slukket ved DRIFT OFF.
                    Default:  2001 (AlarmLed slukket ved drift off)
            
            MBreg. 211 / alarm i lab opdateres ikke mere af: 'låge max' (fejlkode 11) og panel MAX (fejlkode 13).
      Ændringer i mode 6 og 16 i AlarmRel ( reg. 59):
                Alle fejl i sumboks, slave-styringer og punktsugpaneler - undtagen låge max og panel MAX - (de)aktiverer alarmrelæ (som indikeret i MBreg. 211 / alarm i lab).
            Spjældstillinger, modtaget serielt fra spjældmotorstyringer, opdaterer MBreg 113, 207 og 209.

19/9-2017:   ver. 4.143
            Fejl i forb. med at flowalarm undertrykkes hvis energidrift aktiveres inden udløb af 15 sek. periode med undertrykkelse af flowalarm efter at energimode er ophørt - udbedret.
               Fejlen kan kun opstå hvis PIR-delay (reg. 88) er mindre end 15 sek.
 
            System.Setup.Reg.MAXdelay (reg. 101):
                    lige tal:   Alarm aktiv ved aktivering af panel indgang MAX (default 3600 sek.)
                    ulige tal:  Alarm ikke aktiv ved aktivering af panel indgang MAX.
            System.Setup.Reg.MAXdelay == 0 eller 1 -> ingen timeout.
     
9/10-2017:   ver. 4.144
            Register 'TrykFunk' (reg. 129) er offset for trykvisning via MODBUS reg. 202 (og alarmpanel). 
            Håndtering af ser. punktsugpaneler (type 8 i reg 135..142) tilføjet. 
                Vises i 955 som et almindeligt punktsug, men flowdata vises som 0 eller 100 % (ingen data fra paneler).
            Nye modes i reg. 57 (OffsetLysEnable):
                0: X1_34 er LYS input (panel),       X2_33 er ikke LAF fælles alarm input
                1: X1_34 er offsetindgang,           X2_33 er ikke LAF fælles alarm input
                2: X2_33 er LAF fælles alarm input,  X1_34 er LYS input (panel)
                3: X1_34 er offsetindgang,           X2_33 er LAF fælles alarm input.
 * 
 *          AK: 5:
 * 
 * 
            Nyt register 177 (AinNoTemp) for valg af analog indgang for temperatur: 1..10 / AIN_20..AIN_11 (0: ikke aktiv).
                Temperatur læses i MODBUS reg. 307: 0..1000
                Skalering af temp. via reg. 75 (min. input f. 0,00 V ) og 76 (max input f. 10,00 V).

14/11-2017:   ver. 4.145
            Fejl i forb. med at ser. energipanel ikke opdateres når rumsugmode er valgt via reg. 67 eller 83  - udbedret.
            Fejl i forb. med at A3 (indblæsning) går over max i rumsugmode 2 - udbedret.
 
20/11-2017:   ver. 4.146
            Testprogram ændret for at includere test af udgange for REL_X1 og REL_X2.

22/11-2017:   ver. 4.147
            Fejl i forb. med at Energipanel vises som punktsug i alarmpanel når 118 > 1 og 119 == 1, udbedret.
 
9/1-2018:   ver. 4.148          robot
      Ny modes i reg.44 (Driftrel): 
                relæ 2 (C1/C2) funktion       default: 1
                xx
                ||_____funktion
                |______1: inverteret relæfunktion
        01: Rel C1/C2 er driftrelæ - drift -> relæ trukket
        02: Rel C1/C2 er alarmrelæ - alarm -> relæ ikke trukket (alarmtype som reg. 59)
        03: Rel C1/C2 er offsetrelæ - offset -> relæ trukket
        04: Rel C1/C2 er PIRrelæ - PIR aktiveret -> relæ trukket
                05: Rel C1/C2 er høj hastighed - høj hastighed -> relæ trukket
                06: Rel C1/C2 er X2/30 offset - X2/30 aktiveret -> relæ trukket
                07: Rel C1/C2 er X1/31 bagtryksalarm - X1/31 aktiveret -> relæ trukket
                08: Rel C1/C2 er MB styret relæ - MB reg = 1 -> relæ trukket

        11: Rel C1/C2 er driftrelæ - drift -> relæ ikke trukket
        12: Rel C1/C2 er alarmrelæ - alarm -> relæ trukket (alarmtype som reg. 59)
        13: Rel C1/C2 er offsetrelæ - offset -> relæ ikke trukket
        14: Rel C1/C2 er PIRrelæ - PIR aktiveret -> relæ ikke trukket
                15: Rel C1/C2 er høj hastighed - høj hastighed -> relæ ikke trukket
                16: Rel C1/C2 er X2/30 offset - X2/30 aktiveret -> relæ ikke trukket
                17: Rel C1/C2 er X1/31 bagtryksalarm - X1/31 aktiveret -> relæ ikken trukket
                18: Rel C1/C2 er MB styret relæ - MB reg = 1 -> relæ ikke trukket

      Nyt register: X1RelMode ( reg. 178)
                Modes som register 44   default: 4, PIR relæ)

      Nyt register: X2RelMode ( reg. 179)
                Modes som register 44   default: 2, alarm relæ)

      Ændrede modes i AlarmRel (reg. 59): 
                Modes gælder relæ C1/C2, X1 og X2 i alarmmode    default: 1, flowalarm)
        1. Flowalarm deaktiverer alarmrelæ (default værdi).
        2. Ekstern alarm (DIN X1_31) deaktiverer alarmrelæ.
        3. Trykfejl, flowalarm og ekstern alarm deaktiverer alarmrelæ.
 *	4.  -   (tidligere aktiveret offsetindgang aktiverer alarmrelæ)
          5. Trykfejl deaktiverer alarmrelæ.
        6. Alle fejl i sumboks, slave-styringer og punktsugpaneler deaktiverer alarmrelæ (som indikeret i MBreg. 211 / alarm i lab).
 
        11. Flowalarm aktiverer alarmrelæ.
        12. Ekstern alarm (DIN X1_31) aktiverer alarmrelæ.
        13. Trykfejl, flowalarm og ekstern alarm aktiverer alarmrelæ.
 *	14. -  (tidligere aktiveret offsetindgang deaktiverer alarmrelæ)
        15. Trykfejl aktiverer alarmrelæ.
        16. Alle fejl i sumboks, slave-styringer og punktsugpaneler aktiverer alarmrelæ (som indikeret i MBreg. 211 / alarm i lab).
 
                NB! Mode 11..16 er overflødige (reg. 44, 178 og 179 kan anvendes).
 
17/1-2018:   ver. 4.149
            Fejl i forb. med at relæ C1/C2 blev aktiveret kortvarigt ved Modbus comm samtidig med 
            at relæfunktion (SetAnyRelOut) blev kaldt med relfunc = 0 - udbedret.
            Reg 171 (MBRel) anvendes ikke mere.  Modbus styring af relæ vælges som kode 8 i reg 44, 178 eller 179.

29/4-2018:   ver. 4.150
            Ved power-up sættes energimode delay til 10min (aktuelt hvis rumPir aldrig aktiveres).
            Ved flowfejl forsinkes evt. relæoutput og MODBUS/Alarmpanel også (som panel og lyd) som foreskrevet i register AlarmDelay ( reg. 4).
            Ved trykfejl (Trykregulering aktiv) forsinkes alarmrelæ og alarmpanel som foreskrevet i TrykAlarmDelay (reg. 180).
            Ved Alarmrel (reg. 59) = 6  og PSAlarmBuzzer (reg. 41) = 2 aktiveres alarmrelæ nu.
            Alarm på flowføler 5..8 er nu aktiv selv om offsetindgange ikke er enablet (via reg. 32, 33 og 57) og PanelEnable (reg 32) = 0.

18/6-2018:   ver. 4.151
            Nyt register 'FlowInputA1Min' (reg. 182) for 0-punktforskydning af flowinput til A1 (reg. 60 = flowinput nr).
            Værdien fratrækkes flowinput før overførsel til A1.
            Nyt register 'FlowInputA1Max' (reg. 183) for forstærkning af flowinput til A1 (reg. 60 = flowinput nr).
            Værdien 1000 medfører gain = 1. (2000 -> gain x2,  500-> gain x0,5).
 
6/8-2018:   ver. 4.152       
      Ny modes i reg.44 (Driftrel): 
                relæ 2 (C1/C2) funktion       default: 1
                xx
                ||_____funktion
                |______1: inverteret relæfunktion
        01: Rel C1/C2 er driftrelæ - drift -> relæ trukket
        02: Rel C1/C2 er alarmrelæ - alarm -> relæ ikke trukket (alarmtype som reg. 59)
        03: Rel C1/C2 er offsetrelæ - offset -> relæ trukket
        04: Rel C1/C2 er PIRrelæ - PIR aktiveret -> relæ trukket
                05: Rel C1/C2 er høj hastighed - høj hastighed -> relæ trukket
                06: Rel C1/C2 er X2/30 offset - X2/30 aktiveret -> relæ trukket
                07: Rel C1/C2 er X1/31 bagtryksalarm - X1/31 aktiveret -> relæ trukket
                08: Rel C1/C2 er MB styret relæ - MB reg = 1 -> relæ trukket
 *   09: Rel C1/C2 er energimoderelæ - energimode = 1 -> relæ trukket

        11: Rel C1/C2 er driftrelæ - drift -> relæ ikke trukket
        12: Rel C1/C2 er alarmrelæ - alarm -> relæ trukket (alarmtype som reg. 59)
        13: Rel C1/C2 er offsetrelæ - offset -> relæ ikke trukket
        14: Rel C1/C2 er PIRrelæ - PIR aktiveret -> relæ ikke trukket
                15: Rel C1/C2 er høj hastighed - høj hastighed -> relæ ikke trukket
                16: Rel C1/C2 er X2/30 offset - X2/30 aktiveret -> relæ ikke trukket
                17: Rel C1/C2 er X1/31 bagtryksalarm - X1/31 aktiveret -> relæ ikken trukket
                18: Rel C1/C2 er MB styret relæ - MB reg = 1 -> relæ ikke trukket
 *   19: Rel C1/C2 er energimoderelæ - energimode = 1 -> relæ ikke trukket


10/10-2018:   ver. 4.153
            Nyt register (reg. 184) for begrænsning af A3 output (indblæsning).

14/10-2018:   ver. 4.154
            MAX timeout ændret således at max funktion ikke afsluttes, så længe DIN_MAX (X1/32) er aktiveret.

15/10-2018:   ver. 4.155
            Nye registre for offset luftmængder (for visning i MBreg. 206):
                EnergiModeOffsetAir;    ( register # 185 ) Energimode offset luftmængde i m3.
                OffsetAirPrV;           ( register # 186 ) Offsetluftmængde pr. V (100cnt) i m3.                27/9-2021  ændret til 1000cnt !
                                        ( register # 186 ) anvendes ikke !

17/11-2018:   ver. 4.156
            Nye reistre:
                GasDetectType     ( register # 187 ) Gasdetektor 2, 1 gastype.
                    Gastyper: 1..4 / ilt, metan, hydrogen, kuldioxid.
                    kanal 1:  bit 1-8 ->  type 1..4 indtastes som 1..4
                    kanal 2:  bit 9-16 -> type 1..4 indtastes som 1x256=256, 2x256=512, 3x256=768, 4x256=1024
                    Værdien i reg. 187 er sum af kanal 1 og 2 data.

                GasDetectDin      ( register 188 )      anvendes endnu ikke

10/6-2019:   ver. 4.158
            (Ver 4.157 allerede anvendt til udbedring af X2/34 problem i udgave uden support for gassensorer )
            X2/34 bliver ikke mere (fejlagtigt) læst som forceret drift-indgang når X2/24 samtidig er udgang ( f.eks. for blitz 4 ).
            Nyt register Setup.System.Reg.FlowAlarmUdrift (reg. 189):
                0: Flowalarm kun aktiv når Drift = 1,
                1: Flowalarm altid aktiv.

23/8-2019:   ver. 4.159
            Nyt register 'Setup.System.Reg.SerPsug949Nbr' (reg. 188):
                Antal SN949 ON/OFF Psug (adresse 26..-> )
            Antal SN947 og SN952 Psug alarmer (incl. Energipanel) bestemmes af reg. 118. 
            Adresser ligger efter SN949 Psug.

25/8-2019:   ver. 4.160 
            Fejl i forb. med manglende kommunikation, hvis SN949 Psug er den eneste type slave der er tilsluttet (via reg. 188) - udbedret.

2/9-2019:   ver. 4.161
            Skalering af digitalt overførte setpunktsignaler til SN949 ændret (ens visning i 937 og 949 PC program).

8/9-2019:   ver. 4.162

6/1-2020:   ver. 4.163
            Der kan nu både skrives 0 og 1 i MBreg. 303 (PIR i rum).
            Timeout for MODBUS PIR opdatering er nu udkoblet når timerværdien MBRumPirDelay (reg. 170) er 0.
            Nyt register (reg. 181) indeholder værdien for analoge udgange 1-4 når MBdrift = 0 (reg. 212 = 1).
                Værdien 0 medfærer at analoge udgange ikke sænkes ved MBdrift = 0;
            Serielle punktsug lukkes ved MBdrift = 0;

14/4-2020:   ver. 4.164
            Ny anvendelse af reg. 132 (ModbusBaudrate):

             0: baudrate 9600       8 databit, lige paritet, 1 stopbit
             1: baudrate 19200      8 databit, lige paritet, 1 stopbit
             2: baudrate 38400      8 databit, lige paritet, 1 stopbit
             3: baudrate 57600      8 databit, lige paritet, 1 stopbit

             10: baudrate 9600      8 databit, ulige paritet, 1 stopbit
             11: baudrate 19200     8 databit, ulige paritet, 1 stopbit
             12: baudrate 38400     8 databit, ulige paritet, 1 stopbit
             13: baudrate 57600     8 databit, ulige paritet, 1 stopbit

            100: baudrate 9600      8 databit, ingen paritet, 2 stopbit  (SPACE PARITY)
            101: baudrate 19200     8 databit, ingen paritet, 2 stopbit  (SPACE PARITY)
            102: baudrate 38400     8 databit, ingen paritet, 2 stopbit  (SPACE PARITY)
            103: baudrate 57600     8 databit, ingen paritet, 2 stopbit  (SPACE PARITY)

            1000: baudrate 9600     8 databit, ingen paritet, 1 stopbit  (NO PARITY)
            1001: baudrate 19200    8 databit, ingen paritet, 1 stopbit  (NO PARITY)
            1002: baudrate 38400    8 databit, ingen paritet, 1 stopbit  (NO PARITY)
            1003: baudrate 57600    8 databit, ingen paritet, 1 stopbit  (NO PARITY)

26/4-2020:   ver. 4.165
            Ny anvendelse af reg. 188 (SerPsug949Nbr):
                0..50:       antal ON/OFF spjæld med SN949-4 motorstyring,type 0      ( on/off via offsetindgange X2/30..X2/37 )
                                                                                      ( offsetreg. 51..62 )
                101..150:    antal (1..50)ON/OFF spjæld med SN949-4 motorstyring,type 1     ( on/off serielt via SN952 on/ff signal til SN937)
                                                                                            ( offsetreg. 154..161 )
            Dørkontaktsignal (R1) sendes nu til punktsugpaneler (anvendes kun af type Sn949).

18/5-2020:  ver. 4.166
            Fejl i forb. med at Reg 212 = 0, medførte at Ain 0 ikke blev summeret (i alle sumbox modes / reg. 37 >= 2) - udbedret.

25/5-2020:  ver. 4.167
            Hvis samlet antal serielle punktsug (947, 949 og 952) overstiger 48, opdaterer de overskydende nu ikke  reg. PanelOffset[48].
            Nyt MODBUS reg. 311: RUMPIR signal (X2_35) uden forsinkelse, dog evt. inverterer som reg. 151 (viser om person er tilstede i lab.

5/9-2020:  ver. 4.168
            Nye registre (190 og 192) for skalering af temperatur input (AinX valg via reg. 177) for visning i MBreg 307.
            Erstatter reg. 75 og 76, der nu kun anvendes i forb. med rumsugsfunktion.
            NB!  RAM struktur ændret for at skaffe plads til flere setup-registre:
                Eksisterende setupdata (fra EEPROM) er ikke ok efter sw. opdatering.
                Der kan nu kun håndteres 20 stk. serielt forbundne SN937/SN950 (tidligere 24).

7/9-2020:  ver. 4.169
            Temperatur / luftmængde indgang (valgt via reg, 177) begrænses ikke mere til område 0..1023.

15/12-2020:  ver. 4.170
            Alarmsignal overføres fra punktsugmotor SN949-14 (RS484 styring, on/off mode)
            til punktsug-panel SN952.
                Sn949 antal punktsugmotorer (reg. 188): 10x (mode 1: on/off signal fra SN952 til SN949).
                SN952 setup for alarm i panel: reg. 18 = 'rs485' (signal 0/100 fra SN937).

28/2-2021:  ver. 4.172
            Hvis reg. 31 (System.Setup.Reg.TrykSpringEnable) == 0, begrænses setpunktsignal ikke mere til: 0..5V

15/2-2021:  ver. 4.200
            Antal serielle styringer (slaver) max antal ændret fra 24 til 10.

10/3-2021:  ver. 4.201
            Adr. check ved modtagelse af data fra slaver, max adresse ændret fra 110 til 200.
            Antal værdier der skal returneres fra motor (SN949) ændret fra 3 til 8. Kræver SN949 sw. ver >= ver 3.14).
            MBRumPirAktiveret initværdi:  MB rumpir inverteret -> 0.  MB rumpir ikke inverteret -> 1.
 
8/4-2021:  ver. 4.202
            Hvis MB rumpir er inverteret (reg. 151 == 02)  og MB rumpir delay (reg. 170 == 0):
                MBreg 303 (MBPIR) = 1 -> Energimode
                MBreg 303 (MBPIR) = 0 -> normal mode
            Dørkontaktsignal 1..4 (X2/30..33) overføres serielt til SN949. 
            Nye MBreg 310 (sum indblæsning) og 312 (sum udsugning).
            // Tændte SN952 aktiverer kun offset hvis de ikke samtidig indikerer flowalarm.
            MBreg 426 og 312: sum af udsugningsluft hentet fra spjældmotorer ( + beregnede offsetluftmængder).
            MBreg 427 og 310: sum af indblæsningsluft hentet fra spjældmotorer ( + beregnede offsetluftmængder).
            MBreg 428: setpunkt for 426.
            MBreg 429: setpunkt for 427.

14/4-2021:  ver. 4.203
            MB pir (303) = 0 -> 0
                         !=0 -> 1
            min og max spjældluft vises direkte som værdierne i reg. 52 og 53 (949 registre).
            MBreg310 kan korrigeres via reg. 213 (MBReg310Offset) og 214 (MBReg310Gain). Gain: 1000 = 1.000 x
            MBreg312 kan korrigeres via reg. 215 (MBReg312Offset) og 216 (MBReg312Gain). Gain: 1000 = 1.000 x

23/4-2021:  ver. 4.204
            Fejl i forb. med overførsel af flowalarm fra PS motor (SN949) til PS panel (SN952) udbedret.
            BACnet device id x 10000 (reg. 171) overføres til SN963 via BacNetVal[9] - midlertidig !
            BACnet baudrate (reg. 194) overføres til SN963 via BacNetVal[8] - midlertidig !
            Fejl i forb. med ændring af MB baudrate, uden efterfølgende power-up, udbedret.

27/4-2021:  ver. 4.205
            BACnet setup udviddet med 3 værdier: SN937 sw ver., BACnet baudrate og BACnet Device ID x 10000.
                Midlertidig overførsel af setup via BacNetVal[8 og 9] bibeholdt.
            Rækkefølge i BACnet object liste ændret til:
                A1 spjæld, A2 spjæld, A4 spjæld, TSS spjæld, PS spjæld, A3 spjæld, SSK, RVD.

5/7-2021:  ver. 4.206
            Reg121 (Stinkskabsandel) ændrer A3offset:  500 -> x 0,5 (måske overflødig ?).
            Punktsug og LAF bænke markeres i objektlisten (i MODBUS og BACnet modulet).
            Midlertidig overførsel af setup via BacNetVal[8 og 9] fjernet.
 
27/9-2021:  ver. 4.300
            Skalering af data til/fra Sn937Util ændret fra 0..100 til 0..1000   (incl. offset scale )

25/2-2022:  ver. 4.301
            MB313: CTS multistate register. Opdaterer MB212 (Tavs Alarm / drift) og MB303 (PIR).
                0:  register ikke i brug    (MB212 og 303 kan anvendes direkte).
                1:  STOP (MB212=0, MB303=1).
                2:  OPSTART (MB212=0, MB303=1).
                3:  DRIFT, PIR passiv   (MB212=1, MB303=0).
                4:  DRIFT, PIR aktiv    (MB212=1, MB303=1).
                5:  Utilsigtet ventilationssvigt    (MB212=1, MB303=1).

11/4-2022:  ver. 4.302
            Fejl i forb. med summering af luftmængde for offset uden SN949 motor - udbedret (div. med 100 i stedet for 1000).
            Ændret virkemåde for reg. TavsAlarmAktiv ( reg. 114):
                114 = 3:    TavsAlarm/Drift (MB 212) == 0 -> kun tavs alarm.
                114 = 5:    TavsAlarm/Drift (MB 212) == 0 -> tavs alarm og energimode (psug m.v. slukkes).
                114 = 6:    TavsAlarm/Drift (MB 212) == 1 -> tavs alarm og energimode (psug m.v. slukkes).
            Hvis stinkskab tændes eller slukkes når rummet er i energidrift - afbrydes energidrift i rummet.
            Hvis stinkskabsluge flyttes mere end +-10% når rummet er i energidrift - afbrydes energidrift i rummet.
            Hvis offsetindgang aktiveres når rummet er i energidrift - afbrydes energidrift i rummet.
            Fejl i forb. med at stinkskabes drift- og alarmstatus kopieres mellem stinksskabsstyringer - udbedret.
            Ny anvendelse af tidligere ubenyttet reg. 146 (AntalSerSpjldStyring):
                Enable / disable af individulle bacnet grupper (8 stk).
                    A1_BACNET_ENABLE    0x0001      // 1
                    A2_BACNET_ENABLE    0x0002      // 2
                    A4_BACNET_ENABLE    0x0004      // 4
                    TS_BACNET_ENABLE    0x0008      // 8
                    PS_BACNET_ENABLE    0x0010      // 16
                    A3_BACNET_ENABLE    0x0020      // 32
                    SSK_BACNET_ENABLE   0x0040      // 64
                    RVD_BACNET_ENABLE   0x0080      // 128   -> alle aktive: 255   (kun RVD: 128)
            Fejl i forb. med at offsetindgange nr. 10, 11, 12 og 13 (X1/30, X1/31, X1/32, X1/33) aktiverer offset 
                men den tilhørende motor startes ikke - udbedret.

18/4-2022:  ver. 4.303
            Fejl, der medførte lejlighedsvis timeout både v. læsning og skrivning i MODBUS systemet, udbedret.

27/4-2022:  ver. 4.304  
            Håndtering af seriel trykvisning implementeret.

 * Skal checkes/ændres:
 * Masteradresse bør ændres fra 128 til ?
 * Seriel setupadgang på udsugningsmotor på slave-937 (COM1 til COM2 ) ?? * 
 */


#include <htc.h>
//#include <pic18.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

#include "Def.h"
#include "LafData.h"


/*---------------------------------------
Configuration bits (PIC18F67K22):
-----------------------------------------*/
#define CONFIGVALUE1	0x0810	  		/* osc switchover disable, fail safe clk. mon. disable, int. osc. , SOSC = dig. i/o */
#define CONFIGVALUE2	0x1F06	  		/* WD postscale 1:128, BOR: 3,0V, PUT enable*/
#define CONFIGVALUE3	0x8100	  		/* MCLR enable, CCP2 -> RC1 */
#define CONFIGVALUE4	0xFF81	  		/* debug disable, ext. inst. disable, LVP disable, STVREN */
#define CONFIGVALUE5	0xFFFF	  		/* no code protect, no EEPROM protect */
#define CONFIGVALUE6	0xFFFF	  		/* no write protect */
#define CONFIGVALUE7	0xFFFF	  		/* no table read protect */

/*---------------------------------------
Configuration bits (PIC18F242):
-----------------------------------------*/
//#define CONFIGVALUE1	0x2200	  		/* HS osc */
//#define CONFIGVALUE2	0x0F06	  		/* watch dog 1:128 (min. xxxmsek, typ. xxxmsek), BOR: 4,2V */
//#define CONFIGVALUE3	0x0103	  		/* CCP2 -> RC1, microcontroller mode */
//#define CONFIGVALUE4	0x0081	  		/* STVREN */
//#define CONFIGVALUE5	0xFFFF	  		/* ikke protect BB, ikke code protect, EEPROM ikke code protect */
//#define CONFIGVALUE6	0xFFFF	  		/* no write protect */
//#define CONFIGVALUE7	0xFFFF	  		/* no table read protect */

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
#define SW_VER  4512 //  /* program version x.xxx Software version*/
#define EX_PROTOCOL_VER  1

#define TRUE    1
#define FALSE   0
#define AND	    &&
#define OR      ||
#define BITAND  &
#define BITOR   |
#define BITINVERT ~

/*------------------------------
Konstanter.
------------------------------*/
#define MAX_AOUT		0x03ff	/* PWM opløsning */

#define T2_CNT          1023    /* timer 2 count */
#define EEP_START       0       /* startadresse i EEPROM */

/* Flow og optosensor indgange:
---------------------------------------------------------------------------------*/
#define FLOW_LOCAL      0
#define FLOW_PS1        1
#define FLOW_PS2        2
#define FLOW_PS3        3

#define OPTOSENSOR      FLOW_PS3


/* Analoge indgange:
---------------------------------------------------------------------------------*/
#define AIN_MAXSUM      10          /* absolut max antal ain. for sum. */
#define ANTALIDX_GRP1   4           /* antal index sumgruppe 1 */
#define OFFSETIDX_GRP2  4           /* offset for første index i sumgruppe 2 */
#define AIN_START       AIN_20      /* input for 1. lågepotentiometer (10..1) */

#define AIN_TRYK1       AIN13       // kun info ! - TRYK1_IDX anvendes
#define AIN_SETP1       AIN14
#define AIN_TRYK2       AIN15
#define AIN_SETP2       AIN16

#define LAAGE_IDX       0           /* lagesignal idx. i indlæste ain-værdier */

#define TRYK1_IDX       7           /* signal idx. i indlæste ain-værdier */
#define SETP1_IDX       6           /* signal idx. i indlæste ain-værdier */
#define TRYK2_IDX       5           /* signal idx. i indlæste ain-værdier */
#define SETP2_IDX       4           /* signal idx. i indlæste ain-værdier */

/* Analoge udgange:
---------------------------------------------------------------------------------*/
#define AOUT_MOTOR      AO_A4
#define AOUT_VOL        AO_A3                   
#define AOUT_SETP       AO_A2
#define AOUT_CTS        AO_A1


#define REL_LYS         REL1       /* lys */
#define REL_DRIFT       REL2       /* drift (m. pause) */
#define REL_X1			REL3		/* relæ på X1 */
#define REL_X2			REL4		/* relæ på X2 */

#define REL1_LIGHTMODE  0 // relæ 1 som normalt lysrelæ
#define REL1_REL2MODE   1 // relæ 1 følger relæ 2
#define REL1_X1MODE     2 // relæ trækker med relæ X1 (#178)
#define REL1_X2MODE     3 // relæ trækker med relæ X2 (#179)


// AK Note:  Maske for Dig in and BUS info enabling or disabling control of relay RELFUNC_OFFSET

// DIO_X2 MASK
#define MASK_DIO_X2_30      0x0001
#define MASK_DIO_X2_31      0x0002
#define MASK_DIO_X2_32      0x0004
#define MASK_DIO_X2_33      0x0008
#define MASK_DIO_X2_34      0x0010
#define MASK_DIO_X2_35      0x0020
#define MASK_DIO_X2_36      0x0040
#define MASK_DIO_X2_37      0x0080
// DIO_X1 MAKS
#define MASK_DIO_X1_30      0x0100
#define MASK_DIO_X1_31      0x0200
#define MASK_DIO_X1_32      0x0400
#define MASK_DIO_X1_33      0x0800
#define MASK_DIO_X1_34      0x1000
#define MASK_DIO_X1_35      0x2000
#define MASK_DIO_X1_36      0x4000
#define MASK_DIO_X1_37      0x8000

// BUS MASK
#define MASK_BUS_MCD_00     0x0001
#define MASK_BUS_MCD_01     0x0002
#define MASK_BUS_MCD_02     0x0004
#define MASK_BUS_MCD_03     0x0008
#define MASK_BUS_MCD_04     0x0010
#define MASK_BUS_MCD_05     0x0020
#define MASK_BUS_MCD_06     0x0040
#define MASK_BUS_MCD_07     0x0080


unsigned char PS1On_MaskVar = 0,
  PS2On_MaskVar = 0,
  PS3On_MaskVar = 0,
  PS4On_MaskVar = 0;

unsigned char Bus_MaskVar = 0;



/* Digitale indgange:
----------------------------------------------------------------------*/
//X1
#define DIN_ALARM       DIO_X1_31       /* ekstern alarminput / offsetindgang  (register 32) */		// offset # 11
#define DIN_LYS         DIO_X1_34       /* lys on/off (toggle) */
#define DIN_AFSTIL      DIO_X1_35
#define DIN_MAX         DIO_X1_36
#define DIN_DRIFT       DIO_X1_37


//X2
#define DIN_TAVS_ALARM  DIO_X2_35
#define DOUT_BLITZ3     DIO_X2_35		/* blitz 3 (reg. 103 > 0) */
#define DIN_RUMPIR		  DIO_X2_35		/* tavs alarm ikke aktiv reg. 114 */


//-------------------------------------------------------------------------------------------------------------------
// NB! rækkefølgen og sammenhængen imellem define og klemmenr. må ikke ændres !!!
// AK TODO: bookmark
#define DIN_X2_DOORSW1    	DIO_X2_30       /* dørkontakt / offsetindgang (reg. 33) */							// offset # 1
#define DIN_X2_DOORSW2    	DIO_X2_31       /* dørkontakt / offsetindgang (reg. 33) */							// offset # 2
#define DIN_X2_DOORSW3    	DIO_X2_32       /* dørkontakt / offsetindgang (reg. 33) */							// offset # 3
#define DIN_X2_DOORSW4    	DIO_X2_33       /* dørkontakt / offsetindgang (reg. 33), LAF fælles alarm (reg 57)*/    // offset # 4



#define DOUT_PS1ON        DIO_X2_32       /* Punktsug 1 start (reg. 32 = 3,4) */	 							
#define DOUT_PS2ON        DIO_X2_33       /* Punktsug 2 start (reg. 32 = 3,4) */							

#define DINOUT_DOOROPEN   DIO_X2_34		/* dørkontaktudgang/offsetindgang (reg.33)/ext.buzzer (reg.69) */	// offset # 5
#define DOUT_BLITZ4       DIO_X2_34		/* blitz 4 (reg. 105 > 0) */
#define DIN_TAVS_ALARM2		DIO_X2_34		/* tavsalarm alternativ til DIO_X2_35 (via reg. 114)  */




//dt-002
#define DIN_X1_DOORSW1    DIO_X1_30
#define DIN_X1_DOORSW2    DIO_X1_31
#define DIN_X1_DOORSW3    DIO_X1_32
#define DIN_X1_DOORSW4    DIO_X1_33
//#define DIN_X1_DOORSW5
//#define DIN_X1_DOORSW6
//#define DIN_X1_DOORSW7
//#define DIN_X1_DOORSW8






#define DIN_LAF1        DIO_X1_34       /* Laf # 1 (alternativ v. inaktivt lysindgang, register 57) */		// offset # 6
#define DIN_LAF2        DIO_X1_35       /* Laf # 2 (alternativ v. inaktivt panel, register 32) */			// offset # 7
#define DIN_LAF3        DIO_X1_36       /* Laf # 3 (alternativ v. inaktivt panel, register 32) */			// offset # 8
#define DIN_LAF4        DIO_X1_37       /* Laf # 4 (alternativ v. inaktivt panel, register 32) */			// offset # 9

#define DOUT_PS3ON        DIO_X1_36       /* Punktsug 3 start (reg. 32 = 3,4) */	 							
#define DOUT_PS4ON        DIO_X1_37       /* Punktsug 4 start (reg. 32 = 3,4) */							

/* Digitale udgange:
--------------------------------------------------------------------------------------------------------------------*/
#define DINOUT_DRIFT      DIO_X1_33		/* paneludgang (LED)/offsetindgang (reg.32)/balance udg.(reg.70)*/	// offset # 13
#define DINOUT_MAX        DIO_X1_32		/* paneludgang (LED)/offsetindgang (reg.32)/PsugOk udg. (reg.71)*/	// offset # 12
#define DINOUT_ALARM      DIO_X1_30		/* paneludgang (LED)/offsetindgang (reg.32)  */						// offset # 10

#define DOUT_BLITZ        DIO_X2_37     
#define DOUT_TAVSBLITZ    DIO_X2_36
#define DOUT_BLITZ2       DIO_X2_36		/* blitz 2 (reg. 97 > 0) */


//-------------------------------------------------------------------------------------------------------------------

#define TIMER_RXTIMEOUT		0	/* timer for timeout ved modtagelse af RS485 data */
/* NB! spec. timer for int.rutine - skal være nummer 0 !!! */

#define TIMER_FLOWALARM 1       /* timer for flow-alarmdelay */
#define TIMER_AFSTIL    2       /* timer for afstil lyd */
#define TIMER_LYDPULS   3       /* timer for blink (alarm) */
#define TIMER_PIROFF    4       /* timer for disable PIR */
#define TIMER_PIR       5       /* timer for PIR - sensOR */
#define TIMER_ALARMDELAY  6       /* timer for  alarm-delay */
#define TIMER_FLOW      7       /* timer for flowmåling */
#define TIMER_UTIL      8       /* generel timer */
#define TIMER_SAMPLE    9       /* timer for styring af sample tid v. flowreg. */
#define TIMER_INPSAMPLE 10       /* timer for tid imellem check af ændring i input */
#define TIMER_REGDELAY  11      /* timer for trykregulator-indkoblings-forsinkelse */
#define TIMER_DOORDELAY     12      /* timer for trykregulator-udkoblings-forsinkelse - rum 1 */
#define TIMER_DOORDELAY2    13      /* timer for trykregulator-udkoblings-forsinkelse - rum 2 */
#define TIMER_PSALARMDELAY1 14      /* timer for PS #1 flowalarm-delay */
#define TIMER_PSALARMDELAY2 15      /* timer for PS #2 flowalarm-delay */
#define TIMER_PSALARMDELAY3 16      /* timer for PS #3 flowalarm-delay */
#define TIMER_PSALARMDELAY4 17      /* timer for PS #4 flowalarm-delay */
#define TIMER_PSALARMDELAY5 18      /* timer for PS #5 flowalarm-delay */
#define TIMER_INTERVAL  	19      /* timer for alarmintervaller ved l?geluk */
#define TIMER_MAXOFF	  	20      /* timer for MAX timeout */
#define TIMER_PS1TIMEOUT  	21      /* timer for PS #1 timeout */
#define TIMER_PS2TIMEOUT  	22      /* timer for PS #2 timeout */
#define TIMER_PS3TIMEOUT  	23      /* timer for PS #3 timeout */
#define TIMER_PS4TIMEOUT  	24      /* timer for PS #4 timeout */
#define TIMER_OFFSETSAMPLE	25		/* timer for offsetrampe */
#define TIMER_REDUKTIONOFF  26      /* timer for undertrykkelse af alarmlyd efter energimode afsluttet (PIR aktiveret) */
#define TIMER_REDUKTION		27      /* timer for forsinkelse af reduktion ved energimode  */
#define TIMER_COM		    28      /* timer for modtagelse af data fra slaver */
#define TIMER_PU_DELAY	    29      /* timer for forsinkelse af opdatering af punktsugpaneler */
#define TIMER_EM_DELAY	    30      /* timer for forsinkelse af energimode */
#define TIMER_AFSTILTIMEOUT	31		/* timer for timeout af afstil Lyd fra punktsugpaneler */
#define TIMER_A3_MBTIMEOUT	32		/* timer for timeout ved MODBUS A3 offset */
#define TIMER_LYSOFF_PULS	33		/* timer for lys sluk puls ved PIR timeout */
#define TIMER_MBRUMPIR      34      /* timer for timeout for MB rumpir aktivering */
#define TIMER_TRYKALARMDELAY  35       /* timer for  trykalarm-delay */
#define TIMER_MB_SETPUNKT_TIMEOUT 36  /* Timer for timeout ved MODBUS tryk setpunkt #204 */
#define TIMER_EEPROM_WRITE_DELAY 37 /* Timer for delay write to EEPROM if several vales are written at once */
#define TIMER_EEPROM_LOCK  38 /* Timer brugt i forbindelse med låsning af EEPROM skrivning */
#define TIMER_NO_USED 39 /* Number of timers, remember to increase value and + 1 */

#define RXTIMEOUT			500		/* timeout for modtagelse af telegram */
#define BYPASS_MODE     7       /* funktion: default setup */
#define AFSTIL_TID      5000    /* aktiveringstid for afstil lyd */
#define PIROFF_TID      7200000 /* tid for PIR disable - 2 timer */
#define LYD_PULS        400     /* tid for lyd puls og pause ved nORmal alarm */
#define DEFAULT_PIR_TID	600  	/* delay fra inaktiv PIR til lågeluk. 600 sek = 10 min. */
#define ALARM_DELAY     120000  /* flowalarm-delay */
#define ALARM_DELAY_RED 10000   /* flowalarm-delay - efter reduktion anulleret (PIR aktiveret) */
#define MAX_LYDDELAY    60      /* max alarmlyd-delay i sek. */
#define OFFSET_SAMPLETIME	100		/* tid mellem trin i offsetrampe */
#define MB_OFFSETTIMEOUT     300000   /* MODBUS A3 offset timeout i msek.: 5 min. */
#define MB_SETPUNKT_TIMEOUT  300000   /* MODBUS Setpunkt timeout i msek.: 5 min. */

#define LYD_PAUSE       80      /* tid for lyd pause ved låge luk alarm */
#define LYD_PULS_KORT   80      /* tid for lyd puls ved låge luk alarm */
#define INTERVAL_PULS   5000    /* alarmpulstid ved lågeluk signal */
#define INTERVAL_PAUSE  10000   /* alarmpulstid ved lågeluk signal */

#define AIO_FS          1023            /* full scale analoge signaler - intern */
#define AIO_FS10V       985             /* full scale analoge signaler for ca. 10V */
#define PCUTIL_FS       1000            /* full scale analoge data i SN937Util (PC sw) */
#define AIN_ALARM       AIO_FS * 1.1    /* lågealarm 10% af FS */
#define MIN_CTS         200     /* CTS signal ved motoralarm (ca. 4 mA) */
#define AOUT_REDUKTION  30              /* reduktion i AOUT ved inaktiv PIR - 30% */

#define OFFSET_SCALE	1000		// scaleringsfaktor - OffsetScale1..5 (reg. 51..55) divideres med 1000. 
#define OFFSET_SCALE_AIR 100		// scaleringsfaktor for luftmængde pr. V (reg. 186). 


/* RS485 kommunikation:
---------------------------------------------------------------------*/
#define MIN_RSADR       1       /* min. RS485 adresse */
#define MAX_RSADR       25      /* max. RS485 adresse */
#define DEF_RSADR       1       /* default RS485 adresse */
#define BROADCAST_ADR   255     /* alle svarer på adressen - ingen ack. */
#define TEST_ADR        254     /* alle svarer på adressen - normal ack. (punkt til punkt komm.) */
#define DOUT_TXEN		RB7     // Ch 1
#define IOMODE_TXEN		TRISB7
#define DOUT_TXEN_MB	RB6     // Ch 2 (på modul SN953)
#define IOMODE_TXEN_MB	TRISB6
#define MODE2_INP       RB6
#define MODE2_TRIS      TRISB6
#define MODE4_INP       RG2
#define MODE4_TRIS      TRISG2

#define PC_ADR          128     /* PC adresse - 0x80 */
#define PCCOM_STOP      0xaa    /* stop char - PC com. */

#define GATEWAY_OFFSET  201     // Offset der skal lægges til adressen, når stikskab er gateway til motorstyring

/* Timer 1 definitioner:
-------------------------------------------------------------------------------------*/
#define T1_CNT		    10000						/* timertick  10msek. (16MHz xtal, 1:4 prescale) */
#define T1_CNT_H	    (65535-T1_CNT) / 256		/* timer 1 periodetid - ca. 10msek. */
#define T1_CNT_L	    (65535-T1_CNT) % 256		/* timer 1 periodetid - ca. 10msek. */
#define TIMER_TICK	    10		                    /* timer 1 tid: ca. 10 msek. */

/* Timer 0 definitioner:
-------------------------------------------------------------------------------------*/
#define T0_CNT		    12000   					/* timertick  3msek. (16MHz xtal, 1:1 prescale) */
#define T0_CNT_H	    (65535-T1_CNT) / 256		/* timer 0 periodetid */
#define T0_CNT_L	    (65535-T1_CNT) % 256		/* timer 0 periodetid */
#define T0CON_INIT      0x88                        /* 16 bit, ingen prescale, startet */

/* Timer 3 og 5 definitioner:
-------------------------------------------------------------------------------------*/
#define MODBUS_TIMEOUT	249				// 256-249 -> 7 * 0,51msek: 3,5 msek
#define LVBUS_TIMEOUT	0				// 0 -> 256 * 0,51msek: 131msek
#define T3_CNT_H	    LVBUS_TIMEOUT
#define T3_CNT_L	    0

#define T5_CNT_H	    MODBUS_TIMEOUT
#define T5_CNT_L	    0


/* PC kommandoer:
--------------------------------------------------------------------*/
#define TX_ID           0x01    /* telegram: send identifikation */
#define TX_SETUP        0x02    /* telegram: send setupdata */
#define TX_MSGDATA      0x03    /* telegram: send måleværdier */
#define RX_ID           0x04    /* telegram: modtag identifikation */
#define RX_MSGDATA      0x06    /* telegram: modtag måleværdier */
#define RX_ACK          0x08    /* telegram: modtag ack */
#define TX_MSGDATA16	0x09	/* telegram: send måleværdi - 16 bit heltal */
#define RX_MSGDATA16	0x0a	/* telegram: modtag måleværdi - 16 bit heltal */

#define TX_SETPUNKT     0x11    /* telegram: send setpunkter */
#define RX_SETPUNKT     0x12    /* telegram: modtag setpunkter */
#define TX_MINAOUT      0x13    /* telegram: send min. analoge outputværdier */
#define RX_MINAOUT      0x14    /* telegram: modtag min. analoge outputværdier */
#define TX_MAXAOUT      0x15    /* telegram: send max. analoge outputværdier */
#define RX_MAXAOUT      0x16    /* telegram: modtag max. analoge outputværdier */

#define TX_IREG         0x21    /* telegram: send register (16 bit heltal) */
#define RX_IREG         0x22    /* telegram: modtag register (16 bit heltal) */
#define TX_CREG         0x23    /* telegram: send register (8 bit unsigned char) */
#define RX_CREG         0x24    /* telegram: modtag register (8 bit unsigned char) */
#define TX_IREGM        0x25    /* telegram: send antal registre (16 bit heltal) */
#define RX_IREGM        0x26    /* telegram: modtag antal registre (16 bit heltal) */
#define TX_CREGM        0x27    /* telegram: send antal registre (8 bit unsigned char) */
#define RX_CREGM        0x28    /* telegram: modtag antal registre (8 bit unsigned char) */
#define RX_ADR          0x29    /* telegram: modtag RS485 adresse */


#define TX_MSGDATA_EXT      0x30    /* telegram: send alle måleværdier */
#define RX_MSGDATA_EXT      0x31    /* telegram: modtag alle måleværdier */
#define RX_SET_MIN_AIN      0x32    /* telegram: indlæs min analoge inggange */
#define RX_SET_MAX_AIN      0x33    /* telegram: indlæs max analoge inggange */
#define RX_SET_MIN_FLOW0    0x34    /* telegram: set flowoffset - kanal 1 */
#define RX_SET_MIN_FLOW1    0x35    /* telegram: set flowoffset - kanal 2 */
#define RX_SET_MIN_FLOW2    0x36    /* telegram: set flowoffset - kanal 3 */
#define RX_SET_MIN_FLOW3    0x37    /* telegram: set flowoffset - kanal 4 */
#define TX_MINFLOW          0x38    /* telegram: send flowoffset */
#define RX_MINFLOW          0x39    /* telegram: modtag flowoffset */
#define TX_MAXFLOW          0x3a    /* telegram: send flowgain */
#define RX_MAXFLOW          0x3b    /* telegram: modtag flowgain */
#define RX_SETAIN           0x3c    /* telegram: set ain x min eller max */
#define RX_SET_MIN_FLOW4    0x3d    /* telegram: set flowoffset - kanal 5 */
#define RX_SET_MIN_FLOW5    0x3e    /* telegram: set flowoffset - kanal 6 */
#define RX_SET_MIN_FLOW6    0x3f    /* telegram: set flowoffset - kanal 7 */
#define RX_SET_MIN_FLOW7    0x40    /* telegram: set flowoffset - kanal 8 */

#define RX_CTLRW 		0x58	/* telegram: modtag styresignal (+ send outputdata) */
#define RX_CTLRET 		0x59	/* telegram: modtag outputdata (svar på modtag styresignal) */

#define TX_MSGDATA_SERVICE      0x60    /* telegram: send alle serviceværdier */
#define RX_MSGDATA_SERVICE      0x61    /* telegram: modtag alle serviceværdier */
#define TX_REQ_UNLOCK       0x62    /* telegram: send unlock request */
#define RX_UNLOCK       0x63    /* telegram: svar på unlock */
#define TX_REQ_ISLOCKED     0x64    /* telegram: send request locked status */
#define RX_LOCKED_STATUS     0x65    /* telegram: svar på request locked status */



/* Setup.AccessLevel skal være 0 for aktivering af
   kalib. funktioner (kommando 0x81..) via RS485.
-------------------------------------------------------------*/
#define RX_CALTEMP      0x81    /* telegram: modtag temperaturkalibreringsværdi */
#define RX_CALCO2MIN    0x82    /* telegram: modtag CO2-min. kalibreringsværdi */
#define RX_CALCO2MAX    0x83    /* telegram: modtag CO2-max. kalibreringsværdi */
#define RX_CO2COR       0x84    /* telegram: modtag CO2   kORrektionsværdi */
#define RX_SETUP        0x85    /* telegram: modtag setupdata */

#define MIN_CMD         TX_ID       /* min commAND */
#define MAX_CMD         RX_SETUP    /* max commAND */
#define CAL_START       RX_CALTEMP  /* start kalibreringskomm. */


/* Adgangsbegr?nsning:
----------------------------------------------------------------------------*/
#define MAX_ACCESSLEVEL     2

#define ACL_FULL            0       /* fuld adgang til alle data og funktioner */
#define ACL_LIMIT           1       /* begr?nset setupadgang via RS485 */


/* Regulering (flow):
----------------------------------------------------------------------------*/
#define MAX_RAMPE       AIO_FS              /* rampebegrænsning (+/-) */
#define MIN_RAMPETID    10                  /* min. rampetid i msek */
#define MAX_RAMPETID    30000               /* max. rampetid i msek */
//#define FLOW_KOR        0                   /* Lågepos. flowkorrektion i %(+): +0% (udkoblet) */
//#define FKF             (float)FLOW_KOR / ((float)AIO_FS*100)    /* flowkorr. faktor */
#define INPUT_WIN       AIO_FS / 4        	/* max ændring af input for reg.indkobling - 25 % af FS */
#define INPUT_SAMPLETID 1000                /* tid for check af ændring i indgangssignal */
#define MIN_OUT_UDSUG   37                  /* min. output for udsugning - ca. 0,49 V  (NB! reg. 26 anvendes) */
#define PIR_REDUKTION   100                 /* reduktion af flowsetpunkt ved manglende PIR-signal - 10,0% */


/* Regulering (tryk):
----------------------------------------------------------------------------*/
#define AOUT1_OFFSET    512     /* offset for styresignal på aout 1 */
#define AOUT1_SAFE      51      /* sikkerhedszone styresignal / setpunkt - 10% */

/* Alarmrelæ funktioner:
------------------------------------------------------------------------------*/
#define ALARMREL_FLOW	1		/* flowalarm deaktiverer alarmrelæ */
#define ALARMREL_EXT	2		/* ekstern alarm deaktiverer alarmrelæ */
#define ALARMREL_ALL	3		/* trykfejl, flowalarm og ekstern alarm deaktiverer alarmrelæ */

#define ALARMREL_OFFSET	4		/* offsetindgange aktiverer alarmrelæ (alarmer aktiverer ikke relæ) */
#define ALARMREL_TRYK	5		/* trykfejl deaktiverer alarmrelæ */
#define ALARMREL_GLOBAL	6		/* alle fejl (som MBreg 211 / alarm i lab) deaktiverer alarmrelæ */

#define ALARMREL_FLOW_INV	11		/* flowalarm aktiverer alarmrelæ - inverteret funktion (NO) */
#define ALARMREL_EXT_INV	12		/* ekstern alarm aktiverer alarmrelæ - inverteret funktion (NO)  */
#define ALARMREL_ALL_INV	13		/* trykfejl, flowalarm og ekstern alarm aktiverer alarmrelæ - inverteret funktion */

#define ALARMREL_OFFSET_INV	14		/* offsetindgange aktiverer alarmrelæ - inverteret funktion (alarmer aktiverer ikke relæ) */
#define ALARMREL_TRYK_INV 	15		/* trykfejl aktiverer alarmrelæ  - inverteret funktion (NO) */
#define ALARMREL_GLOBAL_INV	16		/* alle fejl (som MBreg 211 / alarm i lab) aktiverer alarmrelæ */


/* Relæfunktioner
 -----------------------------------------------------------------------------*/
#define RELFUNC_DRIFT       1       // driftrelæ
#define RELFUNC_ALARM       2       // alarmrelæ
#define RELFUNC_OFFSET      3       // offsetrelæ
#define RELFUNC_PIR         4       // PIR relæ
#define RELFUNC_HSPEED      5       // high speed relæ
#define RELFUNC_MODBUS      5       // Set from MOD bus
#define RELFUNC_X2_30OFFSET 6       // X2/30 offsetrelæ
#define RELFUNC_X1_31ALARM  7       // X1/31 alarmrelæ
#define RELFUNC_MBREL       8       // MODBUS styret relæ
#define RELFUNC_ENERGI      9       // energimode relæ

#define RELFUNC_INVERT      +10


/* Driftelæ ( og MB relæ) funktioner:    anvendes ikke mere !!!
------------------------------------------------------------------------------*/
#define DRIFT_NOREL		0		/* relæ 2 er alarmrelæ  */
#define DRIFT_REL2		1		/* relæ 2 er driftrelæ  */
#define DRIFT_RELX1		2		/* relæ X1 er driftrelæ (relæ på X1 modul) */
#define DRIFT_RELX2		3		/* relæ X2 er driftrelæ (relæ på X2 modul) */

#define DRIFT_NREL2		11		/* relæ 2 er driftrelæ  */
#define DRIFT_NRELX1	12		/* relæ X1 er driftrelæ (relæ på X1 modul) */
#define DRIFT_NRELX2	13		/* relæ X2 er driftrelæ (relæ på X2 modul) */

#define DRMODE_INVERT   10      // offset for inverteret relæfunktion

/* Blitzmodes:
--------------------------------------------------------------------------------*/
#define BM_OFF		0			/* blitzudgang = 0 ved alarm */
#define BM_ON		1			/* blitzudgang = 1 ved alarm */
#define BM_BLINK	2			/* blitzudgang = blink ved alarm */

/*  Drift og lys toggle-modes:
----------------------------------------------------------------------------------*/
#define DRIFT_NT_LYS_NT		0	// drift toggler ikke	, lys toggler ikke
#define DRIFT_NT_LYS_T		1	// drift toggler ikke	, lys toggler
#define DRIFT_T_LYS_NT		10	// drift toggler 		, lys toggler ikke
#define DRIFT_T_LYS_T		11	// drift toggler		, lys toggler
#define DRIFT_T_LYS_NT_LP	12	// drift toggler 		, lys toggler ikke,  puls på lys ved PIR timeout


/*  Offsetindgange (bitpos.) i offset enable registre (77..80):
---------------------------------------------------------------------------------------*/
#define OFFSET1_BIT		0x0001	// offsetindgang # 1	X2/30	decimalværdi	1
#define OFFSET2_BIT		0x0002	// offsetindgang # 2	X2/31	decimalværdi	2
#define OFFSET3_BIT		0x0004	// offsetindgang # 3	X2/32	decimalværdi	4
#define OFFSET4_BIT		0x0008	// offsetindgang # 4	X2/33	decimalværdi	8
#define OFFSET5_BIT		0x0010	// offsetindgang # 5	X2/34	decimalværdi	16
#define OFFSET6_BIT		0x0020	// offsetindgang # 6	X1/34	decimalværdi	32
#define OFFSET7_BIT		0x0040	// offsetindgang # 7	X1/35	decimalværdi	64
#define OFFSET8_BIT		0x0080	// offsetindgang # 8	X1/36	decimalværdi	128
#define OFFSET9_BIT		0x0100	// offsetindgang # 9	X1/37	decimalværdi	256
#define OFFSET10_BIT	0x0200	// offsetindgang # 10	X1/30	decimalværdi	512
#define OFFSET11_BIT	0x0400	// offsetindgang # 11	X1/31	decimalværdi	1024
#define OFFSET12_BIT	0x0800	// offsetindgang # 12	X1/32	decimalværdi	2048
#define OFFSET13_BIT	0x1000	// offsetindgang # 13	X1/33	decimalværdi	4096
#define OFFSET14_BIT	0x2000	// offsetindgang # 14	X2/35	decimalværdi	8192   // RUMPIR
#define OFFSET15_BIT	0x4000	// offsetindgang # 15	     	decimalværdi	16384


/* PIR funktioner (register 25):
-----------------------------------------------------------------------------------------*/
#define PIR_OFF				0	// PIR ikke aktiv
#define PIR_REDUCER			1	// PIR aktiv - reducer luftmængde.
#define PIR_RED_LYS			2	// PIR aktiv - reducer luftmængde og sluk lys.
#define PIR_RED_LYSONOFF	3	// PIR aktiv - reducer luftmængde og tænd/sluk skab, sluk lys.
#define PIR_RED_ONOFF   	5	// PIR aktiv - reducer luftmængde og tænd/sluk skab.

#define PIR_REDUCER_LYD			11	// PIR aktiv - reducer luftmængde + lyd.
#define PIR_RED_LYS_LYD			12	// PIR aktiv - reducer luftmængde og sluk lys + lyd.
#define PIR_RED_LYSONOFF_LYD	13	// PIR aktiv - reducer luftmængde og tænd/sluk skab, sluk lys + lyd.
#define PIR_RED_ONOFF_LYD       15	// PIR aktiv - reducer luftmængde og tænd/sluk skab.

#define PIR_RED_LYDMASK			0x0007	// maske for filtrering af lyd ( > 7 )

#define MAX_PANELOFFSET	48/*50*/


/* Trykstyringsfunktioner:
------------------------------------------------------------------------------------*/
#define TRYKFUNK_OFF	0		// trykreg. off
#define TRYKFUNK_ON		1		// trykreg. on

/* Stinkskab fejlkode:
-------------------------------------------------------*/
#define SSKFC_OK		0
#define SSKFC_FLOW		11
#define SSKFC_LUGE		12
#define SSKFC_MOTOR		13
#define SSKFC_MAX		14

/* Gasdetektor fejlkode:
-------------------------------------------------------*/
#define GDFC_OK         0
#define GDFC_WARNING	10
#define GDFC_ALARM      11


/* Rumsugmodes  A1 (reg. 67) og A2  (reg. 83) :         ( info only !!! )
--------------------------------------------------------------------------------------------------*/
#define RSMODE_OFF              0
#define RSMODE_IBLHOLD_AIN      1   // rumsug lukker når stinkskab åbner  (Ain styrer rumsug)
#define RSMODE_IBINCR_AIN       2   // rumsug lukker når stinkskab åbner og indblæsning er max åbent (Ain styrer rumsug)

#define RSMODE_IBLHOLD_MB       11   // rumsug lukker når stinkskab åbner  (MB216 styrer rumsug)
#define RSMODE_IBINCR_MB        12   // rumsug lukker når stinkskab åbner og indblæsning er max åbent (MB216 styrer rumsug)

/* Rum PIR modes: (info only !)
----------------------------------------------------------------------------------------*/
#define RPMODE_MBNI_PINI       0 (00)  // MB PIR ikke inverteret, PIR-indgang ikke inverteret
#define RPMODE_MBNI_PII        1 (01)  // MB PIR ikke inverteret, PIR-indgang inverteret
#define RPMODE_MBI_PINI        2 (10)  // MB PIR inverteret, PIR-indgang ikke inverteret
#define RPMODE_MBI_PII         3 (10)  // MB PIR inverteret, PIR-indgang inverteret

#define MBPIR_MASK             0x02     // MB PIR mode bit
#define PI_MASK                0x01     // PIR indgang bit


/* Master / slave kommunikation:
------------------------------------------------------------------------------------*/
// Styresignaler fra PC / master:
#define	PC_AFSTILLYD_MASK	0x01	// for SN947
#define PC_ENERGYMODE_MASK	0x02	// for SN947
#define	PC_TAVSALARM_MASK	0x04	// for SN947
#define	PC_ONDISABLE_MASK	0x08	// for SN947, SN952

#define PC_DOOROPEN_MASK	0xF0	// for SN949
//#define PC_TRYKREG_MASK		0x20	// for SN949
#define ENERGY_MODE		10000	/* punktsug paneldisplay viser OFF */

// signaler fra slaver til master:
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
#define VENTILA1_START        100
#define VENTILA1_END          109
#define VENTILA2_START        110
#define VENTILA2_END          119
#define VENTILA3_START        120
#define VENTILA3_END          129
#define VENTILA4_START        130
#define VENTILA4_END          139


#define TYPE_MASK     0x00ff        // bits for ch-type i register 135...  (type 0..255)
#define ID_MASK       0xff00        // bits for  ID i register 135.. (ID 0..255 - f.eks. stinkskab 3)  - anvendes endnu ikke !!

/* Modbus comm. modes
 --------------------------------------------------------*/
#define MBPARITY_EVEN      0
#define MBPARITY_ODD       1
#define MBPARITY_SPACE     2
#define MBPARITY_NONE      3

/* BACnet setup:
-----------------------------------------------------------*/
#define MAX_OBJ_GROUP    8

/* Multistate signalværdier
 -------------------------------------------------------------*/
#define MULTISTATE_OFF              0
#define MULTISTATE_STOP             1
#define MULTISTATE_OPSTART          2
#define MULTISTATE_DRIFT_PIRPASSIV  3
#define MULTISTATE_DRIFT_PIRAKTIV   4
#define MULTISTATE_UTS_VENTSVIGT    5

// Define for EEPROM skrivebeskyttelse
#define EEPROM_OPEN_TIMEOUT  5*60000l
#define EEPROM_UNLOCK_TIMEOUT   5000

/*--------------------------------------------------------
Eksterne variable:
---------------------------------------------------------*/
extern ComBufType ComBuf[2];
extern SetupType Setup;
extern SystemSetupType System;
extern signed char TxIdx;
extern char TxRdy;
extern char TxLng;
extern unsigned char RxIdx;
extern char RxRdy;
extern char RxErr;
extern char RxOn;
extern char TxOn;
extern MBHoldingRegsType MBHoldingRegs;

//extern ComBufType MBComBuf;
extern signed char MBTxIdx;
extern char MBTxRdy;
extern char MBTxLng;
extern unsigned char MBRxIdx;
extern char MBRxRdy;
extern char MBRxErr;
extern char MBRxOn;
extern char MBTxOn;


/*-----------------------------
Globale variable.
-----------------------------*/

unsigned char u8DinDoor_1 = 0;
unsigned char u8DinDoor_2 = 0;
unsigned char u8DinDoor_3 = 0;
unsigned char u8DinDoor_4 = 0;

char Alarm = 0;
char SerStyringAlarm = 0;
char SerStyringAlarmStatus = 0;
char LokalAlarmStatus = 0;
char StyringAfstilLyd = 0;
char StyringAfstilLydStatus = 0;
unsigned char StinkskabFejlkode = 0; // 0: OK
unsigned char TrykFejl = 0;
int TrykSetpunkt = 0;
int TrykInput = 0;
int TrykSetpunkt2 = 0;
int TrykInput2 = 0;
char AlarmLyd = TRUE, AfstilLyd = 0;
char Drift = 1;
char SerStyringDrift = 0;
char SerStyringDriftStatus = 0;
char LokalDriftStatus = 0;
char LokalLugePos = 0;
char OffsetDinAdj = 0;

int Aout0, Aout1, Aout2, Aout3;
int Aout3UScale;
int Aout2UScale;
int Aout2Air;
int LaagePos;
char LeadingZeroBlank = 1;
int Ain[10];
//int AinSum;
int Flow[8];
char PirAktiveret = 0;
char PirState;
char PSAlarmEnable[15];
char PSAlarm[9];
int OffsetA1, OffsetA2, OffsetA3, OffsetA4;
float RampeA1, RampeA2, RampeA3, RampeA4;
int RampeA3Air;
float OffsetSamplePart;
float OffsetSamplePartLuk;
char FlowOffset[9];
char Text[48];
unsigned char SlaveDataModtaget = 0;
unsigned char SlaveDataSendt = 0;
unsigned char ComError = 0;
int SlaveReturData[8];
char RumPIRAktiveret = 0;
char OffsetPIRAktiveret = 0;
char PersonILab = 0;
char AwaitSlvData[2] = 0, 0;
char SetupPcOnline = 0;
int EnergiModeDelayMin = -1; // tid i min. ( -1 -> tid ikke modtaget fra energipanel)
long EnergiModeDelay = 0;
//char ModbusMode = 0;
//char ModbusModeDetekt = 0;
//char TrykRegOn = 0;
char PanelFlowalarm = 0;
char PanelFlowalarmStatus = 0;
char PanelAlarmRel = 0;
//unsigned char BrgH = 1;		// default 9600 bps.
//unsigned char BrgL = 160;
char EcoMode = 0;
char PCSetupMode = 1;
float MBA3Gain;
float MBA4Gain;
char MasterMode = 0;
unsigned char DoorClosed;
char SlaveCh;
unsigned char AlarmTilstand = 0x00;
char TavsAlarm = 0;
int MBOffsetRegA3[15];
unsigned int MBAoSum = 0;
char BagtrykAlarm;
int LocalA3; // nødvendig som global var. for at kunne kompilere program
int OffsetA3Temp;
char MBEnergiMode = 0;
char MBEnergiModeDetekt = 0;
char SlaveMode = 0;
char SlaveEnergiModeDetekt = 0;
char LugeFlytPos = 1;
unsigned int CommCycleNo = 0;
char ComErrorIdx = 0;
char DriftGlobal = 0;
char DriftGlobalStatus = 0;
char DriftLokal = 0;

int PanelDriftVar = 0;
int StinkskabDriftVar = 0;
int MBDriftMaskVar;

char DriftLokalStinkskab = 0;
int RumSugForA3 = 0;
int StinkSkabForA3 = 0;
int A3Overskud = 0;
div_t TrykRegEnableMode;
signed char MBRumPirAktiveret = 0;
char MBTavsAlarmLab = 0;
//char DriftRelDriftState = 1;    // driftrelæ ON i tilstand 'drift'
//char DriftRelMode = 0;
signed char SerPsugIdx = 0;
signed char SerPsugDataEnd = 1;
//char RelFunc[16];  // relæ tilknyttet de valgte refunktioner
char MBDrift = 1;
unsigned char MBParity = MBPARITY_EVEN;
div_t MBBaudrate = 0; // Danotek 4
div_t SerPsug949Nbr;
char PSMotorFlowAlarm[MAX_MBPSUGALARM]; // 25 stk.
char OutType = 0;
//int SPLuftUds = 0;
//int SPLuftIbl = 0;
int PsugNoMotorAir = 0;
char SetupPcOnlineCom2 = 0;
int TrykSetpunktTrykvisning = 0;
int AntalLafMotor;
int Antal_MBCombiTypeAl_KS; // Antal Kemiskabe
int Antal_MBCombiTypeAl_SB; // Antal Sugebokse
int Antal_MBCombiTypeAl_AN; // Antal andre sugedimser

char Rel24V_block = 0; // this is for making sure that LysToggle can click without getting over rolled by other function 

char bTrykSetpunktReceivedFromModBus = FALSE;

int TrykLab_SidsteSerielVaerdi = 0;
// Variabler for EEPROM delay skrivning og låsning
char bRequestEEpromWrite = FALSE;
char bEEpromLocked = TRUE;
int u16EEpromCheckSum;

//Test variables under development

#define ObjNbrPrSP  10      // antal objecter pr. spjæld
#define ObjNbrPrSSK 10      // antal objecter pr. stinkskab
#define Ibl    0            // indblæsningsspjæld nr. 0..99 
#define Uds  100            // udsugningsspjæld nr. 101..199

typedef struct
{
  int StartIdx;
  int ObjectNbr;
} UnitStatusType;
UnitStatusType UnitStatus[MAX_OBJ_GROUP]; //8 grupper

//enum UnitIdx {A1SPStatus, A2SPStatus, A3SPStatus, A4SPStatus, TSSPStatus, PSStatus, SSKStatus, RVDStatus};

enum UnitIdx
{
  A1SPStatus, A2SPStatus, A4SPStatus, TSSPStatus, PSStatus, A3SPStatus, SSKStatus, RVDStatus
};

enum SPIdx
{
  A4Udsugning, TSUdsugning, A3Indblaesning, A1Rumsug, A2Rumsug, Punktsug, LAF, Ukendt
}; // NB skal være samme rækkefølge som i BACnet modul SN963
const char IUCode[] = {Uds, Uds, Uds, Uds, Uds, Ibl,};
const char SPType[] = {A1Rumsug, A2Rumsug, A4Udsugning, TSUdsugning, Punktsug, A3Indblaesning,};

//int BacnetToModbusWriteRegNo = 0;
//int BacnetToModbusWriteRegVal = 0;

//int TestReg1 = 0;
//int TestReg2 = 0;
//int TestReg3 = 0;

//IdType Id = {
//	  			937,	// softwaretype
//	  			1,		// softwarevariant
//	  			SW_VER,	// software version
//	  			937,	// hardware
//	  			1,		// ser. no
//	  			0,		// option 1
//	  			0,		// option 2
//	  		 };

struct
{
  int/*signed char*/ LaagePos;
  int/*signed char*/ Aout0Part;
  int/*signed char*/ Aout1APart;
  int/*signed char*/ Aout1BPart;
  int/*signed char*/ Aout2Part;
  int/*signed char*/ Aout3Part;
} MsgNewData; /* korrigerede måledata modtaget fra PC */


//SetupType Setup;


/* Setupdata:
    NB!	var 'Setup' skal være init. 
    Ikke plads i segment for ikke init. var.
-----------------------------------------------------*/
const SetupType SetupDefault ={
  0, 1023, 1.0, // analoge indgange
  0, 1023, 1.0,
  0, 1023, 1.0,
  0, 1023, 1.0,
  0, 1023, 1.0,
  0, 1023, 1.0,
  0, 1023, 1.0,
  0, 1023, 1.0,
  0, 1023, 1.0,
  0, 1023, 1.0,

  1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, 1024, // enkelte låges max

  10.0, // ain temp - scale

  0, 10230, 1.1, /* A1 sumbox scale */
  0, 10230, 1.1, /* A2 sumbox scale */
  0, 10230, 1.1, /* A3 sumbox scale */
  0, 10230, 1.1, /* A4 sumbox scale */

  345, 0, // flowindgange
  345, 0,
  345, 0,
  345, 0,
  345, 0, // flowindgange
  345, 0,
  345, 0,
  500, 0,

  0, T2_CNT, 0.96, // Aout 0 	- A1
  0, T2_CNT, 0.96, // Aout 1A 	- A2
  0, T2_CNT, 0.96, // Aout 1B	- A2
  100, 500, 0.38, // Aout 2	- A3
  30, 200, 0.38, // Aout 3	- A4

  10.0, // ain temp - scale for MBreg 307
  ACL_FULL, // fuld adgang til setupdata via RS485


  //SW_VER,                // software version

};

const SystemSetupType SystemDefault ={
  {
    DEF_RSADR, // Register # 0:  RS485 adresse
    1, // antal analoge indgange
    1, // antal flowindgange
    50, // Offset for A3
    0, // alarmdelay - 0 sek.
    320, 320, 320, 320, 320, 320, 320, 320, // offset og flowalarmgrænse 1,2,3,4,5,6,7,8 -  i %
    500, 500, 500, 500, 500, 500, 500, 500, // flow autooffsetsetpunkt
    1000, // flowrampetid - 1000 msek
    540, // flowreguleringsetpunkt - ca 50% 
    30, // flowneutralzone - ca. 4% 
    0, // flowregulering - ikke aktiv 
    PIR_OFF, // #25 PIR ikke aktiveret 
    3, // flowreg. rampedel - 3cnt = 30 mV 
    5, // trykreg. indkoblingsfors. i sek. 
    5, // trykreg. udkoblingsfors. i sek. 
    0, // trykreg. ikke aktiv 
    1, // trykreg. spring retning = pos. 
    0, // trykreg. spring (lågesignal) ikke aktiv 
    1, // Betjeningspanel - aktivt 
    0, // Din X2_33 = dørkontakt 
    0, // #34  min output for udsugning (A4) - 500mV 
    11, // lys indgang toggler lysrelæ, driftindgang toggler
    0, // DIO X2 - ikke aktiv 
    0, // Ain skaleres ikke enkeltvis - sumbox
    0, // A1 alarmniveau - 0 
    0, // Flowmodul - 8 ch. version 
    0, // Flowalarm ikke til blitzudgang 
    0, // PSalarm ikke til buzzer og relæ
    0, // PS alarmdelay - 0 sek.
    0, // Alarmsignal (ekstern alarm) på A1 - reg. 43
    1, // #44  Rel 2 er driftrelæ ( ikke alarmrelæ )
    0, // ikke overførsel af offset fra A1 til A2
    13, // 13 positive offset indgange
    0, // Offset for A1
    0, // Offset for A2
    0, // Offset for A4
    1, // Aout A4 off = min
    OFFSET_SCALE, // Offset scale 1	
    OFFSET_SCALE, // Offset scale 2	
    OFFSET_SCALE, // Offset scale 3	
    OFFSET_SCALE, // Offset scale 4	
    OFFSET_SCALE, // Offset scale 5	
    1, // Drift = on efter power-up	
    0, // Lys-funktion aktiv (ikke offset)
    0, // ikke inverteret PIR funktion (SN941 mode)	
    1, // #59 Alarmrel: flowalarm
    0, // Ingen flowsignaler til A1
    OFFSET_SCALE, // Offset scale 6	
    OFFSET_SCALE, // Offset scale 7	
    0, // Ingen flowinput aktiverer offset.
    0, // offset for indblæsning (A3) ved drift = off 
    0, // Sumalarm ikke til buzzer og relæ
    OFFSET_SCALE, // Offset scale 8	
    0, // #67  A1 er ikke rumsug	
    0, // #68  X2/32 (dørkontaktindgang 3) er ikke Dout enable
    0, // #69  ingen ekstern buzzer på X2/34 (DOUT_DOOROPEN)
    0, // #70  ingen ballance-signal på X1/33 (DOUT_DRIFT)
    0, // #71  ingen PsugOK-signal på X1/32  (DOUT_MAX)
    100, // #72  balancesetpunkt - 100 % -> ingen alarm
    0, // #73  enkelte låges max - ikke aktiv.
    SW_VER, // #74  software version.
    0, // #75  min. ain/temp. for rumsug
    1000, // #76  max. ain/temp. for rumsug
    0x7fff, // #77  offset enable for A1
    0x7fff, // #78  offset enable for A2
    0x7fff, // #79  offset enable for A3
    0x7fff, // #80  offset enable for A4
    1000, // #81  Max rampe ved flowreg. - 10V			    
    0, // #82  Setpunktkorrektion ved flowreg - 0,0%.			    
    0, // #83  A2 er ikke rumsug	
    1, 1, 1, 1, // #84..87  A1,A2,A3,A4 - antal analoge indgange for sum (1..9).
    DEFAULT_PIR_TID, // #88  PIR delay i sek.
    AOUT_REDUKTION, // #89  PIR reduktion 30%
    0, 0, 0, 0, // #90..93  A1,A2,A3,A4 - første analoge indgang for sum (0..9).
    1, // #94  Blitzlampe 1 - 1. flowføler
    8, // #95  Blitzlampe 1 - antal flowføler
    1, // #96  Blitzlampe 2 - 1. flowføler
    0, // #97  Blitzlampe 2 - antal flowføler
    BM_ON, // #98  Blitzudgang 1 mode: aktiv -> on
    BM_ON, // #99  Blitzudgang 2 mode: aktiv -> on
    0, // #100 Høj hastighed setpunkt: 0% -> funktion via REL_X1 udkoblet
    3600, // #101 MAX timeout i sek: 1 time
    1, // #102 Blitzlampe 3 - 1. flowføler
    0, // #103 Blitzlampe 3 - antal flowføler
    1, // #104 Blitzlampe 4 - 1. flowføler
    0, // #105 Blitzlampe 4 - antal flowføler
    BM_ON, // #106 Blitzudgang 3 mode: aktiv -> on
    BM_ON, // #107 Blitzudgang 4 mode: aktiv -> on
    0, // #108 CtsMode: 0 -> punktsug slukket når CTS signal går på 0
    0, // #109 PS1timeout i min.: 0 -> ingen timeout
    0, // #110 PS2timeout i min.: 0 -> ingen timeout
    0, // #111 PS3timeout i min.: 0 -> ingen timeout
    0, // #112 PS4timeout i min.: 0 -> ingen timeout
    0, // #113 PSToggle mode: 0 -> ikke toggle
    0, // #114 TavsAlarmAktiv: 0 -> ikke aktiv (DIN_TAVS_ALARM eller DIN_TAVS_ALARM2)
    0, // #115 Offset rampetid åben i sek.
    2000, // #116 Rumsug scale: 2000 m3/h
    0, // #117 1. serielle panel anvender føler nr. 0 (stinksskabsføler er nr. 0)
    0, // #118 Antal ser. paneler: 0 (punktsug og energipanel)
    0, // #119 ingen seriel energipanel	
    180, // #120 energimodedelay: 180 min = 3 timer 
    1000, // #121 stinkskabandel: 10,00 V
    1000, // #122 energipanelmax: 10,00 V
    1000, // #123 Modbus A3 scale: 1000 -> 1000m3
    1000, // #124 Modbus A4 scale: 1000 -> 1000m3
    0, // #125 Rum1 tryksetpunkt: hentes fra ain klm. 14
    0, // #126 Rum1 luftsetpunkt: 0
    1000, // #127 Rum2 tryksetpunkt: 10,0 PA  (NB! nu korrektion for trykreg. setpunkt)
    1000, // #128 Rum2 luftsetpunkt: 600	(NB! nu korrektion for trykreg. tryk)
    0, // #129 Tryk funktion: 0 -> MODBUS kontrol	
    1, // #130 ser. panel software >= ver. 10.20	
    OFFSET_SCALE, // #131 Offset scale 14 (RUM PIR)	
    0, // #132 MODBUS baudrate: 0 -> 9600
    200, // #133 Modbus A3 offset: 200 -> 200m3
    200, // #134 Modbus A4 offset: 200 -> 200m3
    0, 0, 0, 0, 0, 0, 0, 0, // #135..142 Navn(idx) for 955 display (0: tom, 1: stinkskab, 2: punktsug)
    0, // #143 Antal serielle styringer (937, 950)
    0, // #144 Antal serielle trykstyringer (949 m. trykregulering).
    1, // #145 RS485 adresse - MODBUS, Ch 1 eller ch 2:  1.
    0xffff, // #146 Antal serielle ventilstyringer (949 m. spjældstyring). alle BACnet grupper aktive
    0, // #147 Antal serielle trykvisninger (947/952 . trykvisning).
    0, // #148 Antal serielle alarmpaneler (955).
    0, // #149 min abs. grænse for A3 offset (for MB korrektion)
    1000, // #150 max abs. grænse for A3 offset (for MB korrektion)
    0, // #151 Rum PIR  invertering: ikke inverteret.
    250, // #152 max lugeflyt for udkobling af trykreg.
    250, // #153 offset (spring) ved lugeflytning.
    OFFSET_SCALE, // #154 Psug1 offsetscale.
    OFFSET_SCALE, // #155 Psug2 offsetscale.
    OFFSET_SCALE, // #156 Psug3 offsetscale.
    OFFSET_SCALE, // #157 Psug4 offsetscale.
    OFFSET_SCALE, // #158 Psug5 offsetscale.
    OFFSET_SCALE, // #159 Psug6 offsetscale.
    OFFSET_SCALE, // #160 Psug7 offsetscale.
    OFFSET_SCALE, // #161 Psug8 offsetscale.
    0x7fff, // #162 Psug offset enable for A1
    0x7fff, // #163 Psug offset enable for A2
    0x7fff, // #164 Psug offset enable for A3
    0x7fff, // #165 Psug offset enable for A4
    1000, // #166 StinkSkabScale i m3
    2000, // #167 IndblæsningsScale i m3
    500, // #168 lys sluk pulslængde: 500msek.
    0, // #169 Mastermode pause: 0 -> ingen pause.
    5, // #170 MODBUS RumPir timeout: 5 sek.
    74, // #171 MODBUS relæ: ikke aktiv                 NB test only   !!!!!!!!!!!!!!!!!!!!!
    0, // #172 A1 min: 0V
    0, // #173 A2 min: 0V
    1000, // #174 Rumsug styresignal: 10,00V
    0, // #175 Rumsug offset: 0V
    2001, // #176 Lugepos. grænse for drift on, ulige tal -> alarm led tændes ikke ved drift off.
    0, // #177 Analog indgang for temperatur: 1..10 (0: ikke aktiv).
    4, // #178 Relæ X1 funktion: PIR relæ
    2, // #179 Relæ X2 funktion: alarm relæ
    0, // #180 Trykalarmforsinkelse: 0 sek.
    0, // #181 Aout min. ved MODBUS drift = 0
    0, // #182 Flow input til A1 - min
    1000, // #183 Flow input til A1 - max
    0, // #184 A3 max output (indblæsning) 0 -> ingen begrænsning
    150, // #185 Energimode offset luftmængde i m3.
    500, // #186 Offsetluftmængde pr. V (1000cnt) i m3.
    0, // #187 Gasdetektor 2 og 1 gastype: ch2 0,  ch1 0                      
    0, // #188 Serielle PsugAlarmer er ikke SN949                    
    0, // #189 Flowalarm ikke aktiv ved Drift = 0.
    0, // #190 min. ain/temp.input for MB307
    1000, // #191 max. ain/temp.input for MB307

    937, // register # 192   // BACnet device ID ( object instance)
    128, // register # 193   // BACnet RS485 adresse (MAC adresse)
    2, // register # 194   // BACnet baudrate: 38400
    0, // register # 195   // Antal spjæld på A1 ( adr. 100..109 )   SPX
    0, // register # 196   // Antal spjæld på A2 ( adr. 110..119 )
    0, // register # 197   // Antal spjæld på A3 ( adr. 120..127 )  128 reserveret til master
    0, // register # 198   // Antal spjæld på A4 ( adr. 130..139 )  
    0, // register # 199   // Antal trykstyrede spjæld ( adr. 90..94, 95..99 )
    0, // register # 200   // Antal stinkskabe.     ??????????????????????????????  SSK                        
    7, // register # 201   // Antal 'rum værdier' (enkeltværdier).    RVD
    312, // register # 202..211   // BACnet object 1..10 data (MODBUS Reg.)
    310,
    211,
    306,
    303,
    212,
    216,
    202,
    307,
    203,
    0, // register 212   // Mastemode på COM2 (i stedet for modbus): ikke aktiv
    0, // # 213
    1000, // # 214    1,000 x
    0, // # 215
    1000, // # 216    1,000 x
    0xFFFF, // # reg 217 // X1 og X2 digital input signal masking for setting relay( RELFUNC_OFFSET )   // AK: note 
    0xFFFF, // # reg 218 // Bus data masking for setting relay( RELFUNC_OFFSET )                        // AK: note 
    0, // #219 Offset rampetid luk i sek.
    0xFFFF,    // 220 mask register til Drift  
    0,
    0xFFFF,    // 222 mask register til SSK drift
    0           // 223 relæ følge tilstand
  },
  0, // dummy         
};




/*-----------------------------
Eksterne funktioner.
-----------------------------*/

void TrigWatchDog(void);


/*--------------------------------------------------------------------------
 Paritetsgenerator: lige paritet
 --------------------------------------------------------------------------*/
const unsigned char ParityBit[256] = {
  //  0x00 0x01 0x02 0x03 0x04 0x05 0x06 0x07 0x08 0x09 0x0a 0x0b 0x0c 0x0d 0x0e 0x0f   0x10  0x11  0x12  0x13  0x14  0x15  0x16  0x17  0x18  0x19  0x1a  0x1b  0x1c  0x1d  0x1e  0x1f
  0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1,

  //  0x20 0x21 0x22 0x23 0x24 0x25 0x26 0x27 0x28 0x29 0x2a 0x2b 0x2c 0x2d 0x2e 0x2f   0x30  0x31  0x32  0x33  0x34  0x35  0x36  0x37  0x38  0x39  0x3a  0x3b  0x3c  0x3d  0x3e  0x3f
  1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0,

  //  0x40 0x41 0x42 0x43 0x44 0x45 0x46 0x47 0x48 0x49 0x4a 0x4b 0x4c 0x4d 0x4e 0x4f   0x50  0x51  0x52  0x53  0x54  0x55  0x56  0x57  0x58  0x59  0x5a  0x5b  0x5c  0x5d  0x5e  0x5f
  1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0,

  //  0x60 0x61 0x62  0x63 0x64 0x65 0x66 0x67 0x68 0x69 0x6a 0x6b 0x6c 0x6d 0x6e 0x6f   0x70  0x71  0x72  0x73  0x74  0x75  0x76  0x77  0x78  0x79  0x7a  0x7b  0x7c  0x7d  0x7e  0x7f
  0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1,

  //  0x80 0x81 0x82 0x83 0x84 0x85 0x86 0x87 0x88 0x89 0x8a 0x8b 0x8c 0x8d 0x8e 0x8f    0x90  0x91  0x92  0x93  0x94  0x95  0x96  0x97  0x98  0x99  0x9a  0x9b  0x9c  0x9d  0x9e  0x9f
  1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0,

  //  0xa0 0xa1 0xa2  0xa3 0xa4 0xa5 0xa6 0xa7 0xa8 0xa9 0xaa 0xab 0xac 0xad 0xae 0xaf   0xb0  0xb1  0xb2  0xb3  0xb4  0xb5  0xb6  0xb7  0xb8  0xb9  0xba  0xbb  0xbc  0xbd  0xbe  0xbf
  0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1,

  //  0xc0 0xc1 0xc2  0xc3 0xc4 0xc5 0xc6 0xc7 0xc8 0xac 0xca 0xcb 0xcc 0xcd 0xce 0xcf   0xd0  0xd1  0xd2  0xd3  0xd4  0xd5  0xd6  0xd7  0xd8  0xd9  0xda  0xdb  0xdc  0xdd  0xde  0xdf
  0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1,

  //  0xe0 0xde 0xe2 0xe3 0xe4 0xe5 0xe6 0xe7 0xe8 0xe9 0xea 0xeb 0xec 0xed 0xee 0xef    0xf0  0xf1  0xf2  0xf3  0xf4  0xf5  0xf6  0xf7  0xf8  0xf9  0xfa  0xfb  0xfc  0xfd  0xfe  0xff
  1, 0, 0, 1, 0, 1, 1, 0, 0, 1, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 1, 0, 1, 1, 0

};



/*---------------------------------------------------------------------------------
Interruptrutine.

Anvendelse af timere:
  Timer 0:  (-int. ) 				flowmodul 3 msek. intervaller

  Timer 1:  (+int.  10 msek)    	generelle timere.
  Timer 2:  (-int. 250 usek)    	anvendes ikke.
	
  Timer 3:  (+int. 0,5..131msek.) 	ser. comm. timeout.
                    kun H-byte varieres (L-byte sættes = 0)
  Timer 5:  (+int. 0,5..131msek.) 	ser. comm. timeout. (MODBUS only ! )
                    kun H-byte varieres (L-byte sættes = 0)

Uart.
  PC kommunikation.
----------------------------------------------------------------------------------*/
#define MAX_TIMER   TIMER_NO_USED
// long Timer[MAX_TIMER] = { 0L }; /* generelle timere  */
long Timer[MAX_TIMER] = {0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L, 0L}; /* generelle timere  */
unsigned char RxData;
unsigned char RxParity;
unsigned char MBRxData;
unsigned char MBRxParity;
unsigned char RSData;

#define FREQ_CNT1   20   /* blinkperiode 20 * 10msek: 200msek */
#define FREQ_CNT2   10   /* blinkperiode 10 * 10msek: 100msek */

//char LedFrq1=0, LedFrq2=0;
//signed char LedFrq1Cnt=0, LedFrq2Cnt=0;
//char Led1=0;    		/* LED comm. reg. */
//unsigned char T3CountH = LVBUS_TIMEOUT;

void interrupt TimerInt(void)
{
  if(TX1IF AND TxOn)
  { // Uart1 transmitter int.
    if(TxIdx < TxLng)
    {
      if(TxIdx == 0)
        TX9D1 = 1; /* adresse -> bit 9 = 1 */
      else
        TX9D1 = 0; /* data -> bit 9 = 0 */
      TXREG1 = ComBuf[0].IntCom[TxIdx++]; /* load data */
    }
    else
    {
      TxRdy = 1;
      TX1IE = 0; /* disable Tx int. */
      TxOn = 0;
    }
  }

  if(TX2IF AND MBTxOn)
  { // Uart2 transmitter int. (MODBUS og Com2 Master)
    if(MBTxIdx < MBTxLng)
    {
      if(System.Setup.Reg.Com2Master)
      { // COM2 master
        if(MBTxIdx == 0)
          TX9D2 = 1; /* adresse -> bit 9 = 1 */
        else
          TX9D2 = 0; /* data -> bit 9 = 0 */
        TXREG2 = ComBuf[1].IntCom[MBTxIdx++]; /* load data */
      }
      else
      { // MODBUS
        RSData = ComBuf[1].IntCom[MBTxIdx++]; /* data */
        if(MBParity > MBPARITY_ODD)
          TX9D2 = 1;
        else
          TX9D2 = ParityBit[RSData] ^ MBParity;
        TXREG2 = RSData;
      }
    }
    else
    {
      MBTxRdy = 1;
      TX2IE = 0; /* disable Tx int. */
      MBTxOn = 0;
    }
  }


  if(RC1IF AND RxOn)
  { // Uart1 receiver int.
    while (RC1IF)
    { // just in case - tøm FIFO
      RxParity = RX9D1;
      RxData = RCREG1;
      RxErr = 0;
      if(FERR1 OR OERR1) RxErr = 1;
      TMR3H = LVBUS_TIMEOUT; /* reload timer: først Hbyte -> Lbyte (16 bit mode)  131msek timeout */
      TMR3L = T3_CNT_L;

      if(RxParity AND !RxErr)
      { /* bit 9 = 1 -> adresse */
        if(!ADDEN1)
        {
          ADDEN1 = 1; /* afvent ny adresse hvis adr. bit fejlagtigt er sat samtidig med at ADDEN = 0 !! */
          RxIdx = 0;
        }
        else if((RxData == System.Setup.Reg.Rs485Adr) OR(RxData == (System.Setup.Reg.Rs485Adr + 200)) OR(RxData == TEST_ADR) OR((RxData == PC_ADR) AND MasterMode) /* OR (RxData == BROADCAST_ADR)*/)
        {
          ComBuf[0].IntCom[0] = RxData;
          RxIdx = 1;
          ADDEN1 = 0; /* adresse ok -> enable int. for data */
        }
      }
      else
      { /* bit 9 = 0 -> data */
        if((RxIdx < (MAX_COMBUF - 1)) AND(RxIdx > 0) AND !RxErr)
        {
          ComBuf[0].IntCom[RxIdx++] = RxData;
          if(RxIdx >= (signed char) sizeof (PcHdrType)) /* header er indlæst */
          {
            if(RxIdx >= ComBuf[0].PcHeader.Lng)
            {
              RxRdy = 1; /* hele telegrammet er indlæst */
              ADDEN1 = 1; /* modtag kun adresse */
            }
          }
        }
        else
        {
          RxErr = 1;
          RxIdx = 0;
          ADDEN1 = 1; /* defekt telegram - afvent ny adresse */
        }

      }

      if(RxRdy OR RxErr)
      {
        RC1IE = 0; /* disable rx int. */
        RxOn = 0;
      }
      if(RxErr OR OERR1)
      {
        CREN1 = 0;
        CREN1 = 1; /* clear OERR-bit */
      }
    }
  }

  if(RC2IF AND MBRxOn)
  { // Uart2  receiver int. ( MODBUS og Com2 master)
    if(System.Setup.Reg.Com2Master)
    {
      while (RC2IF)
      { // just in case - tøm FIFO
        MBRxParity = RX9D2;
        MBRxData = RCREG2;
        MBRxErr = 0;
        if(FERR2 OR OERR2) MBRxErr = 1;
        TMR5H = LVBUS_TIMEOUT; /* reload timer: først Hbyte -> Lbyte (16 bit mode)  131msek timeout */
        TMR5L = T3_CNT_L;
        TMR5IF = 0;

        if(MBRxParity AND !MBRxErr)
        { /* bit 9 = 1 -> adresse */
          if(!ADDEN2)
          {
            ADDEN2 = 1; /* afvent ny adresse hvis adr. bit fejlagtigt er sat samtidig med at ADDEN = 0 !! */
            MBRxIdx = 0;
          }
          else if((MBRxData == System.Setup.Reg.Rs485Adr) OR(MBRxData == TEST_ADR) OR((MBRxData == PC_ADR) AND System.Setup.Reg.Com2Master))
          {
            ComBuf[1].IntCom[0] = MBRxData;
            MBRxIdx = 1;
            ADDEN2 = 0; /* adresse ok -> enable int. for data */
          }
        }
        else
        { /* bit 9 = 0 -> data */
          if((MBRxIdx < (MAX_COMBUF - 1)) AND(MBRxIdx > 0) AND !MBRxErr)
          {
            ComBuf[1].IntCom[MBRxIdx++] = MBRxData;
            if(MBRxIdx >= (signed char) sizeof (PcHdrType)) /* header er indlæst */
            {
              if(MBRxIdx >= ComBuf[1].PcHeader.Lng)
              {
                MBRxRdy = 1; /* hele telegrammet er indlæst */
                ADDEN2 = 1; /* modtag kun adresse */
              }
            }
          }
          else
          {
            MBRxErr = 1;
            MBRxIdx = 0;
            ADDEN2 = 1; /* defekt telegram - afvent ny adresse */
          }

        }

        if(MBRxRdy OR MBRxErr)
        {
          RC2IE = 0; /* disable rx int. */
          MBRxOn = 0;
        }
        if(MBRxErr OR OERR2)
        {
          CREN2 = 0;
          CREN2 = 1; /* clear OERR-bit */
        }
      }
    }
    else
    { // MODBUS
      MBRxParity = RX9D2;
      MBRxData = RCREG2;
      MBRxErr = 0;
      /*if (FERR OR OERR )  RxErr = 1;*/
      TMR5H = MODBUS_TIMEOUT; // 4 msek. timeout, reload timer: først Hbyte -> Lbyte (16 bit mode)
      TMR5L = T5_CNT_L;
      TMR5IF = 0;

      if((MBRxIdx < (MAX_COMBUF - 1)) /*AND (RxIdx >= 0)*/ AND !MBRxErr)
      {
        if(MBParity <= MBPARITY_ODD)
        {
          if((MBParity ^ ParityBit[MBRxData]) == MBRxParity)
            ComBuf[1].IntCom[MBRxIdx++] = MBRxData;
        }
        else ComBuf[1].IntCom[MBRxIdx++] = MBRxData;

        if(MBRxIdx >= 8)
        {
          if(MBRxIdx == 8)
          {
            if(((ComBuf[1].MBReadRegs.FuncCode == 3) OR(ComBuf[1].MBReadRegs.FuncCode == 6)) AND(ComBuf[1].MBReadRegs.DstAdr == System.Setup.Reg.RS485AdrMB))
              MBRxRdy = 1; /* hele telegrammet (func 3 eller 6) er indlæst og adressen er ok */
          }
          else if(MBRxIdx >= (ComBuf[1].MBWriteMltRegs.ByteCnt + 9))
          {
            if((ComBuf[1].MBWriteMltRegs.FuncCode == 16) AND(ComBuf[1].MBWriteMltRegs.DstAdr == System.Setup.Reg.RS485AdrMB))
              MBRxRdy = 1; /* hele telegrammet (func 16) er indlæst og adressen er ok */
          }
        }
      }
      else
      {
        MBRxErr = 1;
        MBRxRdy = 1;
      }


      if(MBRxRdy OR MBRxErr)
      {
        RC2IE = 0; /* disable rx int. */
        MBRxOn = 0;
      }
      if(MBRxErr)
      {
        CREN2 = 0;
        CREN2 = 1; /* clear OERR-bit */
      }
    } // end MODBUS
  }

  if(TMR3IF)
  { // Timer 3 timeout
    TMR3IF = 0;
    TMR3H = LVBUS_TIMEOUT; /* reload timer: først Hbyte -> Lbyte (16 bit mode)*/
    TMR3L = T3_CNT_L;
    RxIdx = 0; /* genstart datamodtagelse */
    //RxData = RCREG1;  // tøm modtager FIFO
    //RxData = RCREG1;
    ADDEN1 = 1;
  }

  if(TMR5IF)
  { // Timer 5 timeout
    TMR5IF = 0;
    TMR5H = T5_CNT_H; /* reload timer: først Hbyte -> Lbyte (16 bit mode)*/
    TMR5L = T5_CNT_L;
    MBRxIdx = 0; /* genstart datamodtagelse */
    //MBRxData = RCREG2;  // tøm modtager FIFO
    //MBRxData = RCREG2;
  }

  if(TMR1IF)
  { // Timer 1 timeout
    TMR1IF = 0;
    TMR1ON = 0;
    TMR1H = T1_CNT_H; /* reload timer */
    TMR1L = T1_CNT_L;
    TMR1ON = 1;

    //if (Timer[0] > 0)
    //	Timer[0]--;
    //if (Timer[0] == 0)
    //	RxIdx = 0;	/* genstart datamodtagelse */

    if(Timer[1] > 0)
      Timer[1]--;
    if(Timer[2] > 0)
      Timer[2]--;
    if(Timer[3] > 0)
      Timer[3]--;
    if(Timer[4] > 0)
      Timer[4]--;
    if(Timer[5] > 0)
      Timer[5]--;
    if(Timer[6] > 0)
      Timer[6]--;
    if(Timer[7] > 0)
      Timer[7]--;
    if(Timer[8] > 0)
      Timer[8]--;
    if(Timer[9] > 0)
      Timer[9]--;
    if(Timer[10] > 0)
      Timer[10]--;
    if(Timer[11] > 0)
      Timer[11]--;
    if(Timer[12] > 0)
      Timer[12]--;
    if(Timer[13] > 0)
      Timer[13]--;
    if(Timer[14] > 0)
      Timer[14]--;
    if(Timer[15] > 0)
      Timer[15]--;
    if(Timer[16] > 0)
      Timer[16]--;
    if(Timer[17] > 0)
      Timer[17]--;
    if(Timer[18] > 0)
      Timer[18]--;
    if(Timer[19] > 0)
      Timer[19]--;
    if(Timer[20] > 0)
      Timer[20]--;
    if(Timer[21] > 0)
      Timer[21]--;
    if(Timer[22] > 0)
      Timer[22]--;
    if(Timer[23] > 0)
      Timer[23]--;
    if(Timer[24] > 0)
      Timer[24]--;
    if(Timer[25] > 0)
      Timer[25]--;
    if(Timer[26] > 0)
      Timer[26]--;
    if(Timer[27] > 0)
      Timer[27]--;
    if(Timer[28] > 0)
      Timer[28]--;
    if(Timer[29] > 0)
      Timer[29]--;
    if(Timer[30] > 0)
      Timer[30]--;
    if(Timer[31] > 0)
      Timer[31]--;
    if(Timer[32] > 0)
      Timer[32]--;
    if(Timer[33] > 0)
      Timer[33]--;
    if(Timer[34] > 0)
      Timer[34]--;
    if(Timer[35] > 0)
      Timer[35]--;
    if(Timer[36] > 0)
      Timer[36]--;
    if(Timer[37] > 0)
      Timer[37]--;
    if(Timer[38] > 0)
      Timer[38]--;
  }

}



/********************************************
Funktioner mv. for generelle timere:
 *********************************************/

/*---------------------------------------------
Init. af timer.
(Timer tick = 10 msek. -> 
 max tid: 596 timer !! )

No:   timer nr.
Tid:  tid i msek.
----------------------------------------------*/
void InitTimer(char No, long Tid);

void InitTimer(char No, long Tid)
{
  Timer[No] = Tid / TIMER_TICK;
}

/*------------------------------------------
Check af timerudløb.

No:   timer.
-------------------------------------------*/
char Timeout(char No)
{
  return (Timer[No] == 0) ? TRUE : FALSE;
}


/***********************************************
Slut funktioner for generelle timere.
 ***********************************************/

/*-------------------------------------------
Trig watchdog timer:
--------------------------------------------*/
void TrigWatchDog(void)
{
#asm
  CLRWDT;
#endasm
}




/*-----------------------------------------------------------
Konvertering og læsning af A/D resultat fra valgt kanal.

Kanal 0..10 / AN 0..AN 11 (AN 3 springes over).

retur:   Data fra valgt kanal.
-----------------------------------------------------------*/
#define ADCON0_INIT		0x01	/* A/D conv. on */
#define ADCON1_INIT		0x10	/* 10 stk. ain, Vref+ = Ain3, Vref- = Agnd */
#define ADCON2_INIT		0xA6	/* right just., Fosc/64 , ack.time 8 TAD */
//#define TRISA_INIT		0xEF	/* indgange, undtagen BUZZDREV - RA4 */
#define MAX_AINKANAL    10      /* sidste ain kanal nr. */

#define AIN_FLOW		0

int GetAin(unsigned char Kanal, char Setup)
{
  unsigned char AdMux;
  int Delay;
  int Data;

  //TRISA = TRISA_INIT;
  if(Setup)
  {
    ADCON1 = ADCON1_INIT;
    ADCON2 = ADCON2_INIT;
    if(Kanal > MAX_AINKANAL)
      Kanal = MAX_AINKANAL;
    if(Kanal >= 3)
      Kanal++; /* spring over AIN3 (Vref+) */
    AdMux = Kanal << 2;
    ADCON0 = (ADCON0_INIT | AdMux);
    ADIE = 0;
  }
  for (Delay = 0; Delay < 1000; Delay++)
    TrigWatchDog();
  //ADIE = 0;	/* acq. time, min 40 usek. (er ca. 1 msek.) */
  GO_nDONE = 1; /* start A/D conv. */
  while (GO_nDONE); /* afvent A/D conv. afsluttet */
  Data = ADRESH; /* læs resultat */
  Data = Data << 8;
  Data += ADRESL;
  Data = Data >> 2; // 12 bit ændres til 10 bit
  return Data;
}

/*-------------------------------------------------------
Init Analog outp. (PWM):
-------------------------------------------------------*/
void InitAout(void)
{
  TMR2IE = 0; // disable Timer 2 int. 
  T2CON = 0x00; // post- og prescale = 1:1, timer 2 OFF 
  PR2 = 0xff; // PWM frekv. (4MHZ xtal) 3,9KHz 
  CCP1CON = 0x0C; // PWM mode off (CCP1)  
  CCP2CON = 0x0C; // PWM mode (CCP2)  
  CCP3CON = 0x0C; // PWM mode (CCP3)  
  CCP4CON = 0x0C; // PWM mode (CCP4)  
  CCP5CON = 0x0C; // PWM mode (CCP5)  
  TRISC2 = 0; // CCP1-pin = output  
  TRISC1 = 0; // CCP2-pin = output  
  TRISG0 = 0; // CCP3-pin = output  
  TRISG3 = 0; // CCP4-pin = output  
  TRISG4 = 0; // CCP5-pin = output  
  TMR2ON = 1; // start timer 2  
}

/*-------------------------------------------------------
Set Analog outp. (PWM).
Ch0 : CCP2 / Aout # 1.
Ch1 : CCP1 / Aout # 2.
Ch2 : CCP3 / Aout # 3.
Ch3 : CCP4 / Aout # 4.
Ch4 : CCP5 / Aout # 5 (flowmodul, offset)
-------------------------------------------------------*/
void SetAout(int Val, char Ch)
{
  char Msb;
  char Lsb;

  //Val = MAX_AOUT - Val;
  if(Val < 0)
    Val = 0;
  if(Val > MAX_AOUT)
    Val = MAX_AOUT;
  Lsb = (char) (Val & 0x0003);
  Lsb = (Lsb << 4) & 0x30;
  Val = Val >> 2;
  Msb = (char) (Val & 0x00ff);

  TMR2IF = 0;
  while (!TMR2IF); // sync. load
  switch (Ch)
  {
    case 0:
      CCPR1L = Msb;
      CCP1CON &= 0xcf;
      CCP1CON |= Lsb;
      break;
    case 1:
      CCPR2L = Msb;
      CCP2CON &= 0xcf;
      CCP2CON |= Lsb;
      break;
    case 2:
      CCPR3L = Msb;
      CCP3CON &= 0xcf;
      CCP3CON |= Lsb;
      break;
    case 3:
      CCPR4L = Msb;
      CCP4CON &= 0xcf;
      CCP4CON |= Lsb;
      break;
    case 4:
      CCPR5L = Msb;
      CCP5CON &= 0xcf;
      CCP5CON |= Lsb;
      break;
    default:;
  }

}


/*------------------------------------------------------------------
Tænd / sluk lysdiode på bundprint (D2):
--------------------------------------------------------------------*/

#define LED_OFF     0   // LED slukket
#define LED_ON      1   // LED med konstant lys

void SetLed(char On)
{
  RA6 = On;
}



/*************************************************
Start flowmåle-funktioner.
 *************************************************/
/*---------------------------------------------------------------------
 Skriv i SPI-register (8 bit):
-----------------------------------------------------------------------*/
#define AIN_CS		RB5
#define IO1_CS		RB3
#define IO2_CS		RB2
#define FLOW_CS		RB4

unsigned char SPIWriteReg(unsigned char Data)
{
  unsigned char Dummy; // do not remove

  SSP1CON1 = 0x02; // clock: fosc / 64, SPI disable
  CKE1 = 1;
  SSPEN1 = 1; // SPI enable
  //	SPIReg = 0;
  TRISB4 = 0;
  TRISC5 = 0;
  TRISC3 = 0;
  RB4 = 0;
  Dummy = SSP1BUF; // clear bit BF
  SSP1BUF = Data; // data for register
  while (!BF1); // afvent BF (buffer full)      
  //	SPIReg = 1;
  RB4 = 1;

  return SSP1BUF; // returner optosensor status
}


/*-------------------------------------------------------
Set Analog outp. for flowmodul - OFFSET:
-------------------------------------------------------*/
#define AOUT_FLOW	4	// PWM-kanal for flowmodul 

void SetFlowOffset(int Val)
{
  SetAout(Val, AOUT_FLOW);
}




/*-------------------------------------------------------
Set gain og kanal på flowmodul:
-------------------------------------------------------*/
#define MAX_GAIN	8
#define HEAT_ON     0x20    /* følerspændingsfors. ON */
#define CH_BIT2		0x40	/* kanal bit 3 */


const int GainTab[MAX_GAIN] = {0x07, // gain trin	0 - min.
  0x06, // 				1
  0x05, //				2
  0x04, //				3
  0x03, //				4
  0x02, //				5
  0x01, //				6
  0x00 //				7 - max.
};

unsigned char SetFlowGain(char Ch, char Gain)
{
  unsigned char FlowReg;
  unsigned char OptoStat = 0;

  if(Gain >= MAX_GAIN)
    Gain = MAX_GAIN - 1;
  FlowReg = Ch;
  if(Ch >= 4)
    FlowReg |= CH_BIT2;
  FlowReg |= GainTab[Gain] << 2;
  FlowReg |= HEAT_ON; // aktiver følerspændingsfors.
  OptoStat = SPIWriteReg(FlowReg);

  return OptoStat;
}


/*-----------------------------------------------------------------
Set flowkanal:
-----------------------------------------------------------------*/
#define MAX_FLOWCH  4       // antal flowkanaler - 4 ch. modul
#define MAX_FLOWCH8 8       // antal flowkanaler - 8 ch. modul

char FlowReady = 0;

unsigned char SetFlow(char Ch, char Gain, int Offset)
{
  unsigned char OptoStat = 0;

  OptoStat = SetFlowGain(Ch, Gain);
  SetFlowOffset(Offset);
  if(Ch == 0)
    InitTimer(TIMER_FLOW, 800);
  else InitTimer(TIMER_FLOW, 500);
  FlowReady = 0;

  return OptoStat;
}

/*-----------------------------------------------------------------
Læs flow fra 1 kanal:
-----------------------------------------------------------------*/
char GetFlow(char Ch, int *Flow, char Delay)
{
  static int FlowBuf[MAX_FLOWCH8];
  int Flow1, Flow2;

  if(Timeout(TIMER_FLOW))
  {
    Flow1 = GetAin(AIN_FLOW, 1);
    if(Delay)
    {
      T0CON = 0x00; // stop timer 0
      TMR0L = T0_CNT_L;
      TMR0H = T0_CNT_H;
      T0CON = 0x88; // start 3msek. delay
      TMR0IF = 0;
      while (!TMR0IF);
    }
    Flow2 = GetAin(AIN_FLOW, 0);
    if(Flow1 > Flow2)
      FlowBuf[Ch] = Flow1;
    else FlowBuf[Ch] = Flow2;
    //FlowBuf[Ch] = (Flow1 > Flow2)? Flow1:Flow2;
    *Flow = FlowBuf[Ch];
    FlowReady = 1;
  }

  return FlowReady;
}



/*----------------------------------------------------------------
Auto-opsætning af offset for 1 ch. flow input.
-----------------------------------------------------------------*/
//#define FLOW_MIN            600
#define FLOW_FIN            150     // grænse for skift til lav hastighed
#define FLOW_OK             5
#define OFFSET_DELAY_KORT   10
#define OFFSET_DELAY_LANG   100

void SetFlowOffsetAuto(char Ch)
{
  int Offset = 400;
  int Flow;
  int OffsetDelay;
  char Ok = FALSE;

  SetFlow(Ch, Setup.FlowScale[Ch].Gain, Setup.FlowScale[Ch].Offset); // init. flowkanal

  OffsetDelay = OFFSET_DELAY_KORT;

  do
  {
    SetFlowOffset(Offset);

    InitTimer(TIMER_UTIL, OffsetDelay);
    while (!Timeout(TIMER_UTIL))
      TrigWatchDog();
    GetFlow(Ch, &Flow, 0);
    if(Flow < System.Setup.Reg.FlowAuto[Ch])
      Offset -= 1;
    else Offset += 1;
    if(Flow > (System.Setup.Reg.FlowAuto[Ch] - FLOW_FIN))
      if(Flow < (System.Setup.Reg.FlowAuto[Ch] + FLOW_FIN))
        OffsetDelay = OFFSET_DELAY_LANG;
    if(Flow > (System.Setup.Reg.FlowAuto[Ch] - FLOW_OK))
      if(Flow < (System.Setup.Reg.FlowAuto[Ch] + FLOW_OK))
        Ok = TRUE;

  }
  while (Ok == FALSE);

  Setup.FlowScale[Ch].Offset = Offset;
}



/*************************************************
Slut flowmåle-funktioner.
 *************************************************/

/*--------------------------------------------------------------------------------
Skriver 'Number' databutes i EEPROM - startende fra 'Adr'.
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
  LastGie = GIE;

  for (Idx = 0; Idx < Number; Idx++)
  {
    TrigWatchDog();
    //eeprom_write(Adr + Idx, *str);

    while (WR);
    GIE = 0;
    EEADRH = (Adr + Idx) >> 8;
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
    GIE = LastGie;

    str++;
  }
  WREN = 0;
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
  unsigned char LastGie;

  /* læs databytes :
  ----------------------------------*/
  EEIE = 0;
  LastGie = GIE;
  GIE = 0;
  for (ByteCount = 0; ByteCount < AntalBytes; ByteCount++)
  {
    TrigWatchDog();
    //*DataAddr = eeprom_read((unsigned int)(EepAddr+ByteCount));

    EEADRH = (EepAddr + ByteCount) >> 8;
    EEADR = EepAddr + ByteCount;
    EEPGD = 0;
    CFGS = 0;
    RD = 1;
    *DataAddr = EEDATA; // delay
    *DataAddr = EEDATA;

    DataAddr++;
  }
  GIE = LastGie;
}

/*------------------------------------------------------------
Default setupdata.
-------------------------------------------------------------*/
void DefaultSetup(void)
{
  memcpy(&Setup, &SetupDefault, sizeof (SetupType)); // alle setupdata = defaultværdier
  memcpy(&System, &SystemDefault, sizeof (SystemSetupType)); // alle registre = defaultværdier
}



/*-------------------------------------------------------
Check m.v. af setupdata
--------------------------------------------------------*/
#define A1_BACNET_ENABLE    0x0001      // 1
#define A2_BACNET_ENABLE    0x0002      // 2
#define A4_BACNET_ENABLE    0x0004      // 4
#define TS_BACNET_ENABLE    0x0008      // 8
#define PS_BACNET_ENABLE    0x0010      // 16
#define A3_BACNET_ENABLE    0x0020      // 32
#define SSK_BACNET_ENABLE   0x0040      // 64
#define RVD_BACNET_ENABLE   0x0080      // 128   alle aktive: 255

char InitSetup(void)
{
  char AoIdx;
  int Idx;
  int AntalSP;
  int AntalObject;
  int AntalLaf;
  int AntalSSK;
  int AntalRVD;


  if(System.Setup.Reg.AinNbr > AIN_MAXSUM)
    System.Setup.Reg.AinNbr = AIN_MAXSUM;
  if(System.Setup.Reg.AinNbr < 0)
    System.Setup.Reg.AinNbr = 0;

  for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
  {
    //if (System.Setup.Reg.AoutSumAntal[AoIdx] > System.Setup.Reg.AinNbr)
    //    System.Setup.Reg.AoutSumAntal[AoIdx] = System.Setup.Reg.AinNbr;
    //if (System.Setup.Reg.AoutSumAntal[AoIdx] + System.Setup.Reg.AoutSumStart[AoIdx] > System.Setup.Reg.AinNbr)
    //    System.Setup.Reg.AoutSumStart[AoIdx] = 0;
  }


  if(System.Setup.Reg.FlowRampeTid > MAX_RAMPETID)
    System.Setup.Reg.FlowRampeTid = MAX_RAMPETID;
  if(System.Setup.Reg.FlowRampeTid < MIN_RAMPETID)
    System.Setup.Reg.FlowRampeTid = MIN_RAMPETID;

  Setup.AinTempScale.Gain = (float) AIO_FS / (System.Setup.Reg.MaxAinRumsug - System.Setup.Reg.MinAinRumsug);
  Setup.AinTempScaleGainMB = (float) AIO_FS / (System.Setup.Reg.MaxAinTempMB - System.Setup.Reg.MinAinTempMB);

  if(System.Setup.Reg.OffsetRampetid <= 0)
    OffsetSamplePart = 1.0;
  else
    OffsetSamplePart = (float) OFFSET_SAMPLETIME / ((float) System.Setup.Reg.OffsetRampetid * 1000);

  if(System.Setup.Reg.OffsetRampetidLuk <= 0)
    OffsetSamplePartLuk = 1.0;
  else
    OffsetSamplePartLuk = (float) OFFSET_SAMPLETIME / ((float) System.Setup.Reg.OffsetRampetidLuk * 1000);



  MBA3Gain = (((float) System.Setup.Reg.MBA3Scale - System.Setup.Reg.MBA3Offset) / ((float) Setup.MaxAout2 - Setup.MinAout2));
  MBA3Gain /= 1.023;
  MBA4Gain = (((float) System.Setup.Reg.MBA4Scale - System.Setup.Reg.MBA4Offset) / ((float) Setup.MaxAout3 - Setup.MinAout3));
  MBA4Gain /= 1.023;

  TrykRegEnableMode = div(System.Setup.Reg.TrykRegEnable, 10);
  // Mode (m/u dørkontakter m.v. :  TrykRegEnableMode.rem;
  // Digital indgang for sign control:   TrykRegEnableMode.quot;
  //if (System.Setup.Reg.DriftRel < 10)
  //  {
  //    DriftRelMode = System.Setup.Reg.DriftRel;
  //    DriftRelDriftState = 1;   // driftrelæ trukket i 'drift'
  //  }
  //else 
  //  { 
  //    DriftRelMode = System.Setup.Reg.DriftRel - 10;    
  //    DriftRelDriftState = 0;   // driftrelæ ikke trukket i 'drift'
  //  }
  // MODBUS modes:
  if(System.Setup.Reg.ModbusBaudrate >= 1000)
  { // reg. 132 = 1000..1003
    MBParity = MBPARITY_NONE;
    //MBBaudrate = (signed char)(System.Setup.Reg.ModbusBaudrate-1000);   // Danotek 4
  }
  else if(System.Setup.Reg.ModbusBaudrate >= 100)
  { // reg. 132 = 100..103
    MBParity = MBPARITY_SPACE;
    //MBBaudrate = (signed char)(System.Setup.Reg.ModbusBaudrate-100);    // Danotek 4
  }
  else if(System.Setup.Reg.ModbusBaudrate >= 10)
  { // reg. 132 = 10..13
    MBParity = MBPARITY_ODD;
    //MBBaudrate = (signed char)(System.Setup.Reg.ModbusBaudrate-10);  // Danotek 4
  }
  else
  { // reg. 132 = 0..3
    MBParity = MBPARITY_EVEN;
    //MBBaudrate = (signed char)(System.Setup.Reg.ModbusBaudrate);    // Danotek 4
  }

  MBBaudrate = div(System.Setup.Reg.ModbusBaudrate, 10); // Danotek 4

  // Antal SN949 on/off motorer
  SerPsug949Nbr = div(System.Setup.Reg.SerPsug949Nbr, 100);
  // SerPsug949Nbr.quot:    0 ->  mode 0   949 psug (alle 949 psug))
  //                        1 ->  mode 1   949 psug (alle 949 psug))
  //                     >= 2 ->  X-1 mode 0, resterende 949 mode 1
  // SerPsug949Nbr.rem:  antal 949 psug (mode 0 og 1)
  AntalLaf = 0; // hvis mode 1 -> ingen LAF
  if(SerPsug949Nbr.quot == 0)
    AntalLaf = SerPsug949Nbr.rem; // kun mode 0
  else if(SerPsug949Nbr.quot >= 2)
    AntalLaf = SerPsug949Nbr.quot - 1; //  antal mode 0 (LAF) i mode 2
  AntalLafMotor = AntalLaf;

  // Indextabel for dataopsamling for MODBUS-> BACnet.
  //--------------------------------------------------------------------------------------
  AntalSP = 0;
  AntalSSK = 0;
  AntalRVD = 0;
  AntalObject = 0;
  Idx = 0;

  UnitStatus[A1SPStatus].StartIdx = AntalObject;
  UnitStatus[A1SPStatus].ObjectNbr = ((System.Setup.Reg.AntalSerSpjldStyring BITAND A1_BACNET_ENABLE) ? System.Setup.Reg.A1AntalSP : 0) * ObjNbrPrSP; // 10 objecter pr. spjæld
  //AntalSP += System.Setup.Reg.A1AntalSP;
  AntalSP += (System.Setup.Reg.AntalSerSpjldStyring BITAND A1_BACNET_ENABLE) ? System.Setup.Reg.A1AntalSP : 0;
  AntalObject += UnitStatus[A1SPStatus].ObjectNbr;
  while (Idx < AntalSP)
  {
    MBHoldingRegs.HoldingRegs.MBReg500[Idx * ObjNbrPrSP] = IUCode[A1SPStatus] + Idx + 1;
    MBHoldingRegs.HoldingRegs.MBReg500[(Idx * ObjNbrPrSP) + 1] = SPType[A1SPStatus];
    Idx++;
  }

  UnitStatus[A2SPStatus].StartIdx = AntalObject;
  UnitStatus[A2SPStatus].ObjectNbr = ((System.Setup.Reg.AntalSerSpjldStyring BITAND A2_BACNET_ENABLE) ? System.Setup.Reg.A2AntalSP : 0) * ObjNbrPrSP;
  //AntalSP += System.Setup.Reg.A2AntalSP;
  AntalSP += (System.Setup.Reg.AntalSerSpjldStyring BITAND A2_BACNET_ENABLE) ? System.Setup.Reg.A2AntalSP : 0;
  AntalObject += UnitStatus[A2SPStatus].ObjectNbr;
  while (Idx < AntalSP)
  {
    MBHoldingRegs.HoldingRegs.MBReg500[Idx * ObjNbrPrSP] = IUCode[A2SPStatus] + Idx + 1;
    MBHoldingRegs.HoldingRegs.MBReg500[(Idx * ObjNbrPrSP) + 1] = SPType[A2SPStatus];
    Idx++;
  }

  //UnitStatus[A3SPStatus].StartIdx = AntalObject;
  //UnitStatus[A3SPStatus].ObjectNbr = System.Setup.Reg.A3AntalSP*ObjNbrPrSP;
  //AntalSP += System.Setup.Reg.A3AntalSP;
  //AntalSP += (System.Setup.Reg.AntalSerSpjldStyring BITAND A3_BACNET_ENABLE)? System.Setup.Reg.A3AntalSP:0;
  //AntalObject += UnitStatus[A3SPStatus].ObjectNbr;
  //while ( Idx < AntalSP )
  //{
  //    MBHoldingRegs.HoldingRegs.MBReg500[Idx*ObjNbrPrSP] = IUCode[A3SPStatus]+Idx+1;
  //    MBHoldingRegs.HoldingRegs.MBReg500[(Idx*ObjNbrPrSP)+1] = SPType[A3SPStatus];
  //    Idx++;
  //}

  UnitStatus[A4SPStatus].StartIdx = AntalObject;
  UnitStatus[A4SPStatus].ObjectNbr = ((System.Setup.Reg.AntalSerSpjldStyring BITAND A4_BACNET_ENABLE) ? System.Setup.Reg.A4AntalSP : 0) * ObjNbrPrSP;
  //AntalSP += System.Setup.Reg.A4AntalSP;
  AntalSP += (System.Setup.Reg.AntalSerSpjldStyring BITAND A4_BACNET_ENABLE) ? System.Setup.Reg.A4AntalSP : 0;
  AntalObject += UnitStatus[A4SPStatus].ObjectNbr;
  while (Idx < AntalSP)
  {
    MBHoldingRegs.HoldingRegs.MBReg500[Idx * ObjNbrPrSP] = IUCode[A4SPStatus] + Idx + 1;
    MBHoldingRegs.HoldingRegs.MBReg500[(Idx * ObjNbrPrSP) + 1] = SPType[A4SPStatus];
    Idx++;
  }

  UnitStatus[TSSPStatus].StartIdx = AntalObject;
  UnitStatus[TSSPStatus].ObjectNbr = ((System.Setup.Reg.AntalSerSpjldStyring BITAND TS_BACNET_ENABLE) ? System.Setup.Reg.TSAntalSP : 0) * ObjNbrPrSP;
  //AntalSP += System.Setup.Reg.TSAntalSP;
  AntalSP += (System.Setup.Reg.AntalSerSpjldStyring BITAND TS_BACNET_ENABLE) ? System.Setup.Reg.TSAntalSP : 0;
  AntalObject += UnitStatus[TSSPStatus].ObjectNbr;
  while (Idx < AntalSP)
  {
    MBHoldingRegs.HoldingRegs.MBReg500[Idx * ObjNbrPrSP] = IUCode[TSSPStatus] + Idx + 1;
    MBHoldingRegs.HoldingRegs.MBReg500[(Idx * ObjNbrPrSP) + 1] = SPType[TSSPStatus];
    Idx++;
  }

  UnitStatus[PSStatus].StartIdx = AntalObject;
  UnitStatus[PSStatus].ObjectNbr = ((System.Setup.Reg.AntalSerSpjldStyring BITAND PS_BACNET_ENABLE) ? SerPsug949Nbr.rem : 0) * ObjNbrPrSP;
  //AntalSP += SerPsug949Nbr.rem;
  AntalSP += (System.Setup.Reg.AntalSerSpjldStyring BITAND PS_BACNET_ENABLE) ? SerPsug949Nbr.rem : 0;
  AntalObject += UnitStatus[PSStatus].ObjectNbr;
  while (Idx < AntalSP)
  {
    MBHoldingRegs.HoldingRegs.MBReg500[Idx * ObjNbrPrSP] = IUCode[PSStatus] + Idx + 1;
    if(AntalLaf > 0)
    {
      MBHoldingRegs.HoldingRegs.MBReg500[(Idx * ObjNbrPrSP) + 1] = LAF; // LAF baenk
      AntalLaf--;
    }
    else
      MBHoldingRegs.HoldingRegs.MBReg500[(Idx * ObjNbrPrSP) + 1] = SPType[PSStatus]; // punktsug
    Idx++;
  }

  //UnitStatus[A3SPStatus].StartIdx = AntalObject;
  //UnitStatus[A3SPStatus].ObjectNbr = System.Setup.Reg.A3AntalSP*ObjNbrPrSP;
  //AntalSP += System.Setup.Reg.A3AntalSP;
  //AntalSP += (System.Setup.Reg.AntalSerSpjldStyring BITAND A3_BACNET_ENABLE)? System.Setup.Reg.A3AntalSP:0;
  //for ( Idx = 0; Idx < System.Setup.Reg.A3AntalSP; Idx++ )
  //{
  //    MBHoldingRegs.HoldingRegs.MBReg500[(Idx*ObjNbrPrSP)+AntalObject] = IUCode[A3SPStatus]+Idx+1;
  //    MBHoldingRegs.HoldingRegs.MBReg500[(Idx*ObjNbrPrSP)+1+AntalObject] = SPType[A3SPStatus];
  //    //Idx++;
  //}
  //AntalObject += UnitStatus[A3SPStatus].ObjectNbr;

  UnitStatus[A3SPStatus].StartIdx = AntalObject;
  UnitStatus[A3SPStatus].ObjectNbr = ((System.Setup.Reg.AntalSerSpjldStyring BITAND A3_BACNET_ENABLE) ? System.Setup.Reg.A3AntalSP : 0) * ObjNbrPrSP;
  //AntalSP += System.Setup.Reg.A3AntalSP;
  AntalSP += (System.Setup.Reg.AntalSerSpjldStyring BITAND A3_BACNET_ENABLE) ? System.Setup.Reg.A3AntalSP : 0;
  AntalObject += UnitStatus[A3SPStatus].ObjectNbr;
  while (Idx < AntalSP)
  {
    MBHoldingRegs.HoldingRegs.MBReg500[Idx * ObjNbrPrSP] = IUCode[A3SPStatus] + Idx + 1;
    MBHoldingRegs.HoldingRegs.MBReg500[(Idx * ObjNbrPrSP) + 1] = SPType[A3SPStatus];
    Idx++;
  }

  UnitStatus[SSKStatus].StartIdx = AntalObject;
  UnitStatus[SSKStatus].ObjectNbr = ((System.Setup.Reg.AntalSerSpjldStyring BITAND SSK_BACNET_ENABLE) ? System.Setup.Reg.SSKAntal : 0) * ObjNbrPrSSK; // 10 objecter pr. stinkskab
  AntalSSK += (System.Setup.Reg.AntalSerSpjldStyring BITAND SSK_BACNET_ENABLE) ? System.Setup.Reg.SSKAntal : 0;
  for (Idx = 0; Idx < AntalSSK; Idx++)
  {
    MBHoldingRegs.HoldingRegs.MBReg500[(Idx * ObjNbrPrSSK) + AntalObject] = Idx + 1;
    MBHoldingRegs.HoldingRegs.MBReg500[(Idx * ObjNbrPrSSK) + 1 + AntalObject] = 0; // ukendt skabstype
    //Idx++;
  }
  AntalObject += UnitStatus[SSKStatus].ObjectNbr;

  UnitStatus[RVDStatus].StartIdx = /*START_RVDPOS*/AntalObject;
  UnitStatus[RVDStatus].ObjectNbr = (System.Setup.Reg.AntalSerSpjldStyring BITAND RVD_BACNET_ENABLE) ? System.Setup.Reg.RVDAntal : 0;
  AntalRVD += (System.Setup.Reg.AntalSerSpjldStyring BITAND RVD_BACNET_ENABLE) ? System.Setup.Reg.RVDAntal : 0;
  AntalObject += UnitStatus[RVDStatus].ObjectNbr;

  Antal_MBCombiTypeAl_KS = System.Setup.Reg.MBCombiTypeAlCnt % 10; // Antal Kemiskabe
  Antal_MBCombiTypeAl_SB = ( System.Setup.Reg.MBCombiTypeAlCnt / 10 ) % 10; // Antal Sugebokse
  Antal_MBCombiTypeAl_AN = System.Setup.Reg.MBCombiTypeAlCnt / 100; // Antal andre sugedimser
  
  // Setupdata til datastrukturen 'BACnetSetup' i modul SN963 overføres via Modbussystemet.
  //------------------------------------------------------------------------------------------
  MBHoldingRegs.HoldingRegs.BacNetSetup[0] = System.Setup.Reg.RS485AdrBACnet;
  MBHoldingRegs.HoldingRegs.BacNetSetup[1] = System.Setup.Reg.BacNetDeviceID;
  MBHoldingRegs.HoldingRegs.BacNetSetup[2] = AntalSP;
  MBHoldingRegs.HoldingRegs.BacNetSetup[3] = AntalSSK;
  MBHoldingRegs.HoldingRegs.BacNetSetup[4] = AntalRVD;
  for (Idx = 0; Idx < 10; Idx++)
  { // MBreg. for BACner RVDx
    MBHoldingRegs.HoldingRegs.BacNetSetup[5 + Idx] = System.Setup.Reg.BacNetVal[Idx];
  }

  // Midlertidig for test !!!!!!!!!!!!!!!!!!!!!!!!!!!!
  //----------------------------------------------------------------------------------------------
  //MBHoldingRegs.HoldingRegs.BacNetSetup[14] = System.Setup.Reg.MBRel;            // #171  Bacnet Device ID x 10000
  //MBHoldingRegs.HoldingRegs.BacNetSetup[13] = System.Setup.Reg.BACnetBaudrate;   // #194 BACnet baudrate

  MBHoldingRegs.HoldingRegs.BacNetSetup[15] = SW_VER; // MBreg. 775
  MBHoldingRegs.HoldingRegs.BacNetSetup[16] = System.Setup.Reg.BACnetBaudrate; // #194 BACnet baudrate
  MBHoldingRegs.HoldingRegs.BacNetSetup[17] = System.Setup.Reg.MBRel; // #171  Bacnet Device ID x 10000


  if((System.Setup.Reg.AntalSerPanel) OR(System.Setup.Reg.AntalSerStyring) OR(System.Setup.Reg.AntalSerTrykStyring) OR(System.Setup.Reg.AntalSerSpjldStyring) OR
    (System.Setup.Reg.AntalSerTrykVisning) OR(System.Setup.Reg.AntalSerAlarmPanel) OR(System.Setup.Reg.SerPsug949Nbr) OR AntalSP)
    MasterMode = 1;
  else MasterMode = 0;

  return 1;
}

/*-------------------------------------------------------
Skriver setupdata til EEPROM.
Data hentes i 'Setup'.
--------------------------------------------------------*/
void WriteSetup(void)
{
  EepPutString((unsigned char *) &Setup, (unsigned int) sizeof Setup, EEP_START);
  EepPutString((unsigned char *) &System, (unsigned int) sizeof System, EEP_START + sizeof (Setup));
}

/*-------------------------------------------------------
Henter setupdata i EEPROM.
Data leveres i 'Setup'.
Hvis signaturdel af data ikke er ok, returneres FALSE -
ellers returneres TRUE.
--------------------------------------------------------*/
char ReadSetup(void)
{
  EepRd((char *) &Setup, EEP_START, sizeof (Setup));
  EepRd((char *) &System, EEP_START + sizeof (Setup), sizeof (System));

  /*if (Setup.Signature == EEP_SIGNATURE)*/
  if(TRUE)
    return TRUE;
  else return FALSE;
}



/***********************************************
Start funktioner PC - kommunikation.
 ***********************************************/

/*---------------------------------------------
 Udregn Cs for Pc comm.
----------------------------------------------*/
PcCsType PcCalcCs(PcLngType Lng, char Ch)
{
  int Idx;
  PcCsType Cs = 0;

  for (Idx = 0; Idx < (Lng - sizeof (PcTrlType)); Idx++)
    Cs -= ComBuf[Ch].IntCom[Idx];
  Cs -= ComBuf[Ch].IntCom[Lng - 1];
  return Cs;
}

/*---------------------------------------------
 Kontrol af Cs i Pc comm. 
----------------------------------------------*/
/*unsigned char PcCheckCs(PcLngType Lng, char Ch)
{
  int Idx;
  unsigned char Cs = 0;

  for (Idx = 0; Idx < Lng; Idx++)
    Cs += ComBuf[Ch].IntCom[Idx];
  return Cs;
}*/

/*------------------------------------------------------------
 Load header- og trailerinformation for Pc comm. (kun Ch 1)
-------------------------------------------------------------*/
void LoadHeader(unsigned char Cmd, PcLngType Lng, unsigned char Adr, char Ch)
{
  ComBuf[Ch].PcHeader.DstAdr = Adr; /* modtageradresse (PC) */
  ComBuf[Ch].PcHeader.SrcAdr = System.Setup.Reg.Rs485Adr; /* afsenderadresse (egen adr.) */
  ComBuf[Ch].PcHeader.Cmd = Cmd; /* telegram nr. */
  ComBuf[Ch].PcHeader.Lng = Lng; /* længde */
  ComBuf[Ch].IntCom[Lng - 1] = PCCOM_STOP; /* STOP */
  ComBuf[Ch].IntCom[Lng - 2] = PcCalcCs(Lng, Ch); /* CS */
}

/*------------------------------------------------------------
 Load header- og trailerinformation for Pc comm. (kun Ch 1)
-------------------------------------------------------------*/
void LoadLVHeader( unsigned char Cmd, PcLngType Lng, unsigned char Adr, char Ch )
  {
    ComBuf[Ch].PcHeader.DstAdr = Adr;   			/* modtageradresse (PC) */
	ComBuf[Ch].PcHeader.SrcAdr = System.Setup.Reg.Rs485Adr + 200;    /* afsenderadresse (egen adr.) + 200 for motorstyring */
	ComBuf[Ch].PcHeader.Cmd = Cmd;                  /* telegram nr. */
	ComBuf[Ch].PcHeader.Lng = Lng;                  /* længde */
	ComBuf[Ch].IntCom[Lng - 1] = PCCOM_STOP;        /* STOP */
	ComBuf[Ch].IntCom[Lng - 2] = PcCalcCs(Lng, Ch);     /* CS */
  }

/*------------------------------------------------------
 Start datatransmit. til PC eller MODBUS master.
 16MHz xtal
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
  1, 160, // 9600	
  0, 207, // 19200
  0, 103, // 38400
  0, 68 // 57600
};

// Set baudrate - kun på ch 2:
void SetBaudRate(void);

void SetBaudRate(void)
{
  //if ( (System.Setup.Reg.ModbusBaudrate < 0) OR (System.Setup.Reg.ModbusBaudrate > MAX_BAUDRATE) )
  //	System.Setup.Reg.ModbusBaudrate = BAUD_RATE9600;
  if((MBBaudrate.rem < 0) OR(MBBaudrate.rem > MAX_BAUDRATE)) // Danotek 4
    MBBaudrate.rem = BAUD_RATE9600; // Danotek 4
  SPBRGH2 = BaudRate[MBBaudrate.rem].SpbrgH; // Danotek 4
  SPBRG2 = BaudRate[MBBaudrate.rem].SpbrgL; // Danotek 4
}

void PcStartTx(PcLngType Lng, char Tx9Bit, char Ch)
{
  if(Ch == 0)
  {
    RC1IE = 0; /* disable Rx int. */
    RxOn = 0;
    IOMODE_TXEN = 0; /* output */
    DOUT_TXEN = 1; /* enable RS485 transmitter */
    TxRdy = 0;
    TxLng = Lng;
    TxIdx = 0;
    BRGH1 = 1;
    BRG161 = 1;
    SPBRGH1 = BaudRate[BAUD_RATE9600].SpbrgH;
    SPBRG1 = BaudRate[BAUD_RATE9600].SpbrgL;
    //SetBaudRate();  // baudrate altid 9600 på ch1
    SYNC1 = 0;
    SPEN1 = 1;
    TX91 = Tx9Bit; /* 8 eller 9 bit data */
    TX9D1 = 1; /* bit9 = 1 -> adr. */
    TXEN1 = 1; /* enable trannsmitter + set TXIF */
    TxOn = 1;
    TX1IE = 1; /* enable Tx int. */
  }
  else
  { // Ch == 1 -> Com 2
    RC2IE = 0; /* disable Rx int. */
    MBRxOn = 0;
    IOMODE_TXEN_MB = 0; /* output */
    DOUT_TXEN_MB = 1; /* enable RS485 transmitter */
    MBTxRdy = 0;
    MBTxLng = Lng;
    MBTxIdx = 0;
    BRGH2 = 1;
    BRG162 = 1;
    SPBRGH2 = BaudRate[BAUD_RATE9600].SpbrgH;
    SPBRG2 = BaudRate[BAUD_RATE9600].SpbrgL;
    //SetBaudRate();  // baudrate altid 9600 på Com2
    SYNC2 = 0;
    SPEN2 = 1;
    TX92 = Tx9Bit; /* 8 eller 9 bit data */
    TX9D2 = 1; /* bit9 = 1 -> adr. */
    TXEN2 = 1; /* enable trannsmitter + set TXIF */
    MBTxOn = 1;
    TX2IE = 1; /* enable Tx int. */
  }
}

void MBStartTx(PcLngType Lng, char Tx9Bit)
{
  RC2IE = 0; /* disable Rx int. */
  MBRxOn = 0;
  IOMODE_TXEN_MB = 0; /* output */
  DOUT_TXEN_MB = 1; /* enable RS485 transmitter */
  MBTxRdy = 0;
  MBTxLng = Lng;
  MBTxIdx = 0;
  BRGH2 = 1;
  BRG162 = 1;
  SetBaudRate(); // baudrate på ch 2
  SYNC2 = 0;
  SPEN2 = 1;
  if(MBParity == MBPARITY_NONE)
    TX92 = 0; // 8 bir data (ingen paritet, 1 stopbit: ialt 10 bit)
  else TX92 = 1; // 9 bit data ( for paritetsbit: ialt 11 bit )
  //TX92 = Tx9Bit;	/* 8 eller 9 bit data */
  TX9D2 = 1; /* bit9 = 1 -> stopbit */
  TXEN2 = 1; /* enable trannsmitter + set TXIF */
  MBTxOn = 1;
  TX2IE = 1; /* enable Tx int. */
}

/*------------------------------------------------------
 Start datatmodtagelse fra PC eller slave:
 16MHz xtal
-------------------------------------------------------*/
void PcStartRx(char Ch)
{
  if(Ch == 0)
  {
    TX1IE = 0; /* disable Tx int. */
    TxOn = 0;
    IOMODE_TXEN = 0; /* output */
    DOUT_TXEN = 0; /* disable RS485 transmitter */
    RC1IE = 0; /* disable Rx int. */
    RxRdy = 0;
    RxErr = 0;
    RxIdx = 0;
    BRGH1 = 1;
    BRG161 = 1;
    SPBRGH1 = BaudRate[BAUD_RATE9600].SpbrgH;
    SPBRG1 = BaudRate[BAUD_RATE9600].SpbrgL;
    //SetBaudRate();  // baudrate altid 9600 på ch1
    SYNC1 = 0;
    RX91 = 1; /* 9 databit */
    ADDEN1 = 1; /* adressedetect */
    //RX91 = 0;			/* 8 databit */
    //ADDEN1 = 0;			/* ingen adressedetect */
    SPEN1 = 1;
    CREN1 = 0;
    CREN1 = 1; /* clear OERR og start Rx */
    RxData = RCREG1; /* tøm modtager */
    RxData = RCREG1; /* tøm modtager */
    TMR3H = LVBUS_TIMEOUT; /* 131msek timeout  reload timer: først Hbyte -> Lbyte (16 bit mode) */
    TMR3L = T3_CNT_L;
    RxOn = 1;
    RC1IE = 1; /* enable Rx int. */
  }
  else
  { // Ch = 1 ->  Com 2
    TX2IE = 0; /* disable Tx int. */
    MBTxOn = 0;
    IOMODE_TXEN_MB = 0; /* output */
    DOUT_TXEN_MB = 0; /* disable RS485 transmitter */
    RC2IE = 0; /* disable Rx int. */
    MBRxRdy = 0;
    MBRxErr = 0;
    MBRxIdx = 0;
    BRGH2 = 1;
    BRG162 = 1;
    SPBRGH2 = BaudRate[BAUD_RATE9600].SpbrgH;
    SPBRG2 = BaudRate[BAUD_RATE9600].SpbrgL;
    //SetBaudRate();  // baudrate altid 9600 på Com 2
    SYNC2 = 0;
    RX92 = 1; /* 9 databit */
    ADDEN2 = 1; /* adressedetect */
    SPEN2 = 1;
    CREN2 = 0;
    CREN2 = 1; /* clear OERR og start Rx */
    MBRxData = RCREG2; /* tøm modtager */
    MBRxData = RCREG2; /* tøm modtager */
    TMR5H = LVBUS_TIMEOUT; // 4 msek. timeout, reload timer: først Hbyte -> Lbyte (16 bit mode)
    TMR5L = T3_CNT_L;
    MBRxOn = 1;
    RC2IE = 1; /* enable Rx int. */
  }
}

void MBStartRx(void)
{
  TX2IE = 0; /* disable Tx int. */
  MBTxOn = 0;
  IOMODE_TXEN_MB = 0; /* output */
  DOUT_TXEN_MB = 0; /* disable RS485 transmitter */
  RC2IE = 0; /* disable Rx int. */
  MBRxRdy = 0;
  MBRxErr = 0;
  MBRxIdx = 0;
  BRGH2 = 1;
  BRG162 = 1;
  SetBaudRate(); // baudrate
  SYNC2 = 0;
  //RX91 = 1;			/* 9 databit */
  //ADDEN1 = 1;			/* adressedetect */
  if(MBParity == MBPARITY_NONE)
    RX92 = 0; // 8 bir data (ingen paritet, 1 stopbit: ialt 10 bit)
  else RX92 = 1; // 9
  ADDEN2 = 0; /* ingen adressedetect */
  SPEN2 = 1;
  CREN2 = 0;
  CREN2 = 1; /* clear OERR og start Rx */
  MBRxData = RCREG2; /* tøm modtager */
  MBRxData = RCREG2; /* tøm modtager */
  TMR5H = MODBUS_TIMEOUT; // 4 msek. timeout, reload timer: først Hbyte -> Lbyte (16 bit mode)
  TMR5L = T5_CNT_L;
  MBRxOn = 1;
  RC2IE = 1; /* enable Rx int. */
}

/*------------------------------------------------------
 Stop datatmodtagelse.
-------------------------------------------------------*/
/*void PcStopRx(void)
{
  TX1IE = 0; // disable Tx int.
  RC1IE = 0; // disable Rx int.
  TxOn = 0;
  RxOn = 0;
  IOMODE_TXEN = 0; // output
  DOUT_TXEN = 0; // disable RS485 transmitter
}*/


/*---------------------------------------------
Send ID til PC: ( kun Ch 1)
-----------------------------------------------*/
/*
char PcTxID(unsigned char Adr)
  {
  PcLngType Lng;
  char Ok = 0;

  if (TxRdy)
    {
    TrigWatchDog();
    ComBuf[0].PcRcvId.Id.SwType = Id.SwType;
    ComBuf[0].PcRcvId.Id.SwVariant = Id.SwVariant;
    ComBuf[0].PcRcvId.Id.SwVersion = Id.SwVersion;
    ComBuf[0].PcRcvId.Id.Hardware = Id.Hardware;
    ComBuf[0].PcRcvId.Id.SerNo = Id.SerNo;
    ComBuf[0].PcRcvId.Id.Option1 = Id.Option1;
    ComBuf[0].PcRcvId.Id.Option2 = Id.Option2;

    Lng = sizeof(PcRcvIdType);
        LoadHeader(RX_ID, Lng, Adr, 0);
        PcStartTx(Lng, TRUE, 0);
    Ok = 1;
    }
  return Ok;
  }
 */


/*---------------------------------------------
Send alle måleværdier til PC:
-----------------------------------------------*/
#define PIR_STATEBIT	0x0001

char PcTxMsgDataExt(unsigned char Adr, char Ch)
{
  PcLngType Lng;
  char Ok = 0;
  char Idx;

  if(TxRdy)
  {
    TrigWatchDog();

    for (Idx = LAAGE_IDX + 1; Idx < 10; Idx++)
    {
      ComBuf[Ch].PcRcvMsgDataExt.MsgData.Ain[Idx] = (int) ((float) Ain[Idx] * PCUTIL_FS / AIO_FS + 0.5);
    }
    ComBuf[Ch].PcRcvMsgDataExt.MsgData.Ain[LAAGE_IDX] = (int) ((float) LaagePos * PCUTIL_FS / AIO_FS + 0.5);
    ComBuf[Ch].PcRcvMsgDataExt.MsgData.Aout[0] = (int) ((float) Aout0 * PCUTIL_FS / AIO_FS10V + 0.5);
    ComBuf[Ch].PcRcvMsgDataExt.MsgData.Aout[1] = (int) ((float) Aout1 * PCUTIL_FS / AIO_FS10V + 0.5);
    ComBuf[Ch].PcRcvMsgDataExt.MsgData.Aout[2] = (int) ((float) Aout2 * PCUTIL_FS / AIO_FS10V + 0.5);
    ComBuf[Ch].PcRcvMsgDataExt.MsgData.Aout[3] = (int) ((float) Aout3 * PCUTIL_FS / AIO_FS10V + 0.5);

    for (Idx = 0; Idx < 8; Idx++)
      ComBuf[Ch].PcRcvMsgDataExt.MsgData.Flow[Idx] = (int) ((float) Flow[Idx] * PCUTIL_FS / AIO_FS + 0.5);

    ComBuf[Ch].PcRcvMsgDataExt.MsgData.Setup[0] = System.Setup.Reg.AinNbr;
    ComBuf[Ch].PcRcvMsgDataExt.MsgData.Setup[1] = System.Setup.Reg.FlowNbr;

    if(PirState)
      ComBuf[Ch].PcRcvMsgDataExt.MsgData.DIO[0] = PIR_STATEBIT;
    else 
      ComBuf[Ch].PcRcvMsgDataExt.MsgData.DIO[0] = 0;

    Lng = sizeof (PcRcvMsgDataExtType);
    LoadHeader(RX_MSGDATA_EXT, Lng, Adr, Ch);
    PcStartTx(Lng, TRUE, Ch);
    Ok = 1;
  }
  return Ok;
}

/*---------------------------------------------
Send alle serviceværdier til PC:
-----------------------------------------------*/
char PcTxMsgDataService(unsigned char Adr, char Ch)
{
  PcLngType Lng;
  char Ok = 0;
  char Idx;

  if(TxRdy)
  {
    TrigWatchDog();

    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.ProtocolVer  = EX_PROTOCOL_VER;
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.X12  = PORTE;
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.X12 |= PORTD<<8;
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.Relay = ( RB0 << 3 ) + ( RB1 << 2 ) + ( RA7 << 1 ) + RC0;
    for (Idx = 0; Idx < 10; Idx++)
    {
      ComBuf[ Ch ].PcRcvMsgDataService.MsgData.SSKinput[ Idx ] = MBHoldingRegs.HoldingRegs.SystemDetails[(Idx * 32) + 5]; // kanal 1, luftmængde
    }
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.EnergiPanOutputValue = Aout2UScale / 10;
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.TrykvisPanInputValue = MBHoldingRegs.HoldingRegs.TrykLab;
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.Setpunkt = TrykSetpunktTrykvisning;
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.door = DoorClosed;
    
//    Der er noget galt med dette flag
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.LydAfstilStatus = AfstilLyd;
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.MBRumsugSignal = MBHoldingRegs.HoldingRegs.RumsugSignal;
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.MBBitData =  ( ( MBHoldingRegs.HoldingRegs.DriftGlobal != 0 ) << 5 ) + // MB106
                                                          ( ( MBHoldingRegs.HoldingRegs.AlarmLab != 0 ) << 4 ) + // MB211
                                                          ( ( MBHoldingRegs.HoldingRegs.EnergiDriftLab != 0 ) << 3 ) + // MB306
                                                          ( ( MBHoldingRegs.HoldingRegs.RumPirSignal != 0 ) << 2 ) + // MB311
                                                          ( ( MBHoldingRegs.HoldingRegs.PirLab != 0 ) << 1 ) + // MB #303
                                                          ( MBHoldingRegs.HoldingRegs.TavsAlarmLab != 0 );           // MB #212
    
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.MB206 = MBHoldingRegs.HoldingRegs.LuftIndblLab;
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.MB310 = MBHoldingRegs.HoldingRegs.SPLuftIndblLab;
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.MB312 = MBHoldingRegs.HoldingRegs.SPLuftUdsugLab;
    
    ComBuf[ Ch ].PcRcvMsgDataService.MsgData.X2X1IOmode = ( TRISD << 8 ) + TRISE; // Port input or output

    Lng = sizeof (PcRcvMsgDataServiceType);
    LoadHeader(RX_MSGDATA_SERVICE, Lng, Adr, Ch);
    PcStartTx(Lng, TRUE, Ch);
    Ok = 1;
  }
  return Ok;
}

/*---------------------------------------------
Send min aoutdata til PC:
-----------------------------------------------*/
char PcTxMinAoutData(unsigned char Adr)
{
  PcLngType Lng;
  char Ok = 0;

  if(TxRdy)
  {
    TrigWatchDog();
    ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[0] = (int) ((float) Setup.MinAout0 * PCUTIL_FS / AIO_FS10V + 0.5);
    ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[1] = (int) ((float) Setup.MinAout1A * PCUTIL_FS / AIO_FS10V + 0.5);
    ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[2] = (int) ((float) Setup.MinAout2 * PCUTIL_FS / AIO_FS10V + 0.5);
    ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[3] = (int) ((float) Setup.MinAout3 * PCUTIL_FS / AIO_FS10V + 0.5);

    ComBuf[0].PcRcvMsgDataExt.MsgData.Ain[1] = (int) ((float) Setup.MinAout1B * PCUTIL_FS / AIO_FS10V + 0.5); // (gen)anvendes for ikke udvidde datastruktur

    Lng = sizeof (PcRcvMsgDataExtType);
    LoadHeader(RX_MINAOUT, Lng, Adr, 0);
    PcStartTx(Lng, TRUE, 0);
    Ok = 1;
  }
  return Ok;
}

char u16ReqCnt = 0;
  
/*---------------------------------------------
Send request to unlock:
-----------------------------------------------*/
char PcTxReqUnlock(unsigned char Adr)
{
  PcLngType Lng;
  char Ok = 0;

//  static char u16ReqCnt = 0;
  
  if(TxRdy)
  {
    TrigWatchDog();
    
    if ( Timeout( TIMER_EEPROM_LOCK ) )
    {
      u16ReqCnt = 0;
      u16EEpromCheckSum = 0;
    }
    
    if ( bEEpromLocked == TRUE )
    {
      InitTimer( TIMER_EEPROM_LOCK, EEPROM_UNLOCK_TIMEOUT );
    }
    else
    {
      u16ReqCnt = 0;
    }
    
    if ( u16ReqCnt == 5 )
    {
      u16ReqCnt = 0;
    }

    ComBuf[0].PcRcvMsgData16.MsgData = 55 + u16ReqCnt;

/*    if ( u16ReqCnt == 0 )
    {
      ComBuf[0].PcRcvMsgData16.MsgData &= 0x7FFF; // Clear MSB
      ComBuf[0].PcRcvMsgData16.MsgData |= bEEpromLocked << 15; // Set locked status i first request
    }
*/
    if ( ( u16ReqCnt == 0 ) OR ( u16ReqCnt == 1 ) OR ( u16ReqCnt == 3 ) )
    {
      u16EEpromCheckSum ^= ComBuf[0].PcRcvMsgData16.MsgData;
    }

    u16ReqCnt++;
   
    Lng = sizeof( PcRcvMsgData16Type );
    LoadHeader(RX_UNLOCK, Lng, Adr, 0);
    PcStartTx(Lng, TRUE, 0);
    Ok = 1;
  }
  return Ok;
}

// Forward fordi funktionen bruges her
char PcTxAck(unsigned char Status, unsigned char Adr);

/*---------------------------------------------
Send request for locked status:

 * -----------------------------------------------*/
char PcTxReqLockedStatus( int Data, unsigned char Adr )
{
  PcLngType Lng;
  char Ok = 0;

  if(TxRdy)
  {
    TrigWatchDog();

    if ( !Timeout( TIMER_EEPROM_LOCK ) AND ( u16ReqCnt == 5 ) AND ( /*Data == 0x2255 */u16EEpromCheckSum == Data ) )
    {
      PcTxAck( TRUE, PC_ADR );
      bEEpromLocked = FALSE;      
      InitTimer( TIMER_EEPROM_LOCK, EEPROM_OPEN_TIMEOUT );
    }
    else
    {
      PcTxAck( FALSE, PC_ADR );
    }
  
    Ok = 1;
  }
  return Ok;
}

/*---------------------------------------------
Send max aoutdata til PC:
-----------------------------------------------*/
char PcTxMaxAoutData(unsigned char Adr)
{
  PcLngType Lng;
  char Ok = 0;

  if(TxRdy)
  {
    TrigWatchDog();
    ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[0] = (int) ((float) Setup.MaxAout0/**PCUTIL_FS/AIO_FS10V+0.5*/);
    ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[1] = (int) ((float) Setup.MaxAout1A * PCUTIL_FS / AIO_FS10V + 0.5);
    ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[2] = (int) ((float) Setup.MaxAout2 * PCUTIL_FS / AIO_FS10V + 0.5);
    ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[3] = (int) ((float) Setup.MaxAout3 * PCUTIL_FS / AIO_FS10V + 0.5);

    ComBuf[0].PcRcvMsgDataExt.MsgData.Ain[1] = (int) ((float) Setup.MaxAout1B * PCUTIL_FS / AIO_FS10V + 0.5); // (gen)anvendes for ikke udvidde datastruktur

    Lng = sizeof (PcRcvMsgDataExtType);
    LoadHeader(RX_MAXAOUT, Lng, Adr, 0);
    PcStartTx(Lng, TRUE, 0);
    Ok = 1;
  }
  return Ok;
}

/*---------------------------------------------
Send 16 bit register til PC:
-----------------------------------------------*/
char PcTxIReg(int No, unsigned char Adr)
{
  PcLngType Lng;
  char Ok = 0;

  if(TxRdy)
  {
    ComBuf[0].PcRcvIReg.RegNo = No;
    if(No == 74) // sw. version - kan ikke ændres !
      ComBuf[0].PcRcvIReg.RegData = SW_VER;
    else
      ComBuf[0].PcRcvIReg.RegData = System.Setup.RegTab[No];

    Lng = sizeof (PcRcvIRegType);
    LoadHeader(RX_IREG, Lng, Adr, 0);
    PcStartTx(Lng, TRUE, 0);
    Ok = 1;
  }
  return Ok;
}

/*---------------------------------------------
Send flowoffset til PC:
-----------------------------------------------*/
char PcTxMinFlow(unsigned char Adr)
{
  PcLngType Lng;
  char Ok = 0;
  char Idx;

  if(TxRdy)
  {
    TrigWatchDog();
    for (Idx = 0; Idx < 8; Idx++)
      ComBuf[0].PcRcvMsgDataExt.MsgData.Flow[Idx] = Setup.FlowScale[Idx].Offset;

    Lng = sizeof (PcRcvMsgDataExtType);
    LoadHeader(RX_MINFLOW, Lng, Adr, 0);

    PcStartTx(Lng, TRUE, 0);
    Ok = 1;
  }
  return Ok;
}

/*---------------------------------------------
Send flowgain til PC:
-----------------------------------------------*/
char PcTxMaxFlow(unsigned char Adr)
{
  PcLngType Lng;
  char Ok = 0;
  char Idx;

  if(TxRdy)
  {
    TrigWatchDog();
    for (Idx = 0; Idx < 8; Idx++)
      ComBuf[0].PcRcvMsgDataExt.MsgData.Flow[Idx] = Setup.FlowScale[Idx].Gain;

    Lng = sizeof (PcRcvMsgDataExtType);
    LoadHeader(RX_MAXFLOW, Lng, Adr, 0);

    PcStartTx(Lng, TRUE, 0);
    Ok = 1;
  }
  return Ok;
}

/*---------------------------------------------
Send komplet setup til PC:
-----------------------------------------------*/
char PcTxSetup(unsigned char Adr)
{
  PcLngType Lng;
  char Ok = 0;

  if(TxRdy)
  {
    TrigWatchDog();
    ComBuf[0].PcRcvSetup.Setup = Setup;

    Lng = sizeof (PcRcvSetupType);
    LoadHeader(RX_SETUP, Lng, Adr, 0);
    PcStartTx(Lng, TRUE, 0);
    Ok = 1;
  }
  return Ok;
}


/*---------------------------------------------
Slave modtag styresignal, returner outputdata:
OutType = 0:  Ack returneres (ingen data).
OutType = 3:  3 stk 16 bit data returneres.
Outtype = 8:  8 datasæt returneres.
-----------------------------------------------*/
// Styresignaler fra PC / master:
#define	PC_AFSTILLYD_MASK	0x01	// for SN947 / 937 / 950
#define PC_ENERGYMODE_MASK	0x02	// for SN947 / 937 / 950
#define	PC_TAVSALARM_MASK	0x04	// for SN947 / 937 / 950
#define	PC_ONDISABLE_MASK	0x08	// for SN947, SN952

#define PC_DOOROPEN_MASK	0xF0	// for SN949
//#define PC_TRYKREG_MASK		0x20	// for SN949
#define ENERGY_MODE		10000	/* punktsug paneldisplay viser OFF */

// signaler fra slaver til master:
#define OFFSET_MASK         0x02	// fra SN947 (punktsug startet -> offset)
#define NYSETUP_MASK        0x04	// fra SN947
#define AFSTIL_MASK         0x08	// fra SN947
#define ALARMLYD_MASK		0x10	// fra SN947
#define FLOWALARM_MASK		0x20	// fra SN947
#define MOTORALARM_MASK		0x40	// fra SN949

#define DELAY_MASK		0xf0	/* info only */

#define DRIFTMODE_OFF		0
#define DRIFTMODE_ON		1
#define DRIFTMODE_ECO		2

enum DataIdx
{
  IDX_DRIFTMODE, IDX_FLOW, IDX_AIR, IDX_MOTORPOS, IDX_LUGEPOS
};

char PcRxCtlRW(int CtlData, unsigned char OutType, unsigned char CtlBits, unsigned char Adr)
{
  PcLngType Lng;
  char Status = 0x01;
  char Ok = 0;
  char PCAfstilLyd = 0;
  char PCTavsAlarm = 0;
  char PCEnergyMode = 0;
  char Ch;
  char DataEnd = 0;
  char Ch0StinkSkab = 0;
  char TrykKanal = 0;
  unsigned char LocalAlarmTilstand = 0x00;

  LocalAlarmTilstand = 0x00;
  PCAfstilLyd = CtlBits BITAND PC_AFSTILLYD_MASK;
  PCTavsAlarm = CtlBits BITAND PC_TAVSALARM_MASK;
  PCEnergyMode = CtlBits BITAND PC_ENERGYMODE_MASK;
  //PCMsgData = 1;

  if(TxRdy AND(OutType == 3)) // type 3 anvendes ikke af 937 slaver !!
  {
    if(AfstilLyd) // lyd afstillet
      Status |= AFSTIL_MASK;
    if(!AlarmLyd) // lyd afstillet permanent
      Status |= ALARMLYD_MASK;

    ComBuf[0].PcRcvCtlRet.OutData[0] = (int) Status;
    ComBuf[0].PcRcvCtlRet.OutData[1] = 0;
    ComBuf[0].PcRcvCtlRet.OutData[2] = 0;

    Lng = sizeof (PcRcvCtlRetType);
    LoadHeader(RX_CTLRET, Lng, Adr, 0);
    PcStartTx(Lng, TRUE, 0);
    Ok = 1;
  }
  else if(TxRdy AND(OutType == 8))
  {
    if(AfstilLyd) // lyd afstillet
      LocalAlarmTilstand |= AFSTIL_MASK;
    if(!AlarmLyd) // lyd afstillet permanent
      LocalAlarmTilstand |= ALARMLYD_MASK;

    for (Ch = 0; Ch < 8; Ch++)
    {
      ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Type = System.Setup.Reg.Dspl955Name[Ch];
      ComBuf[0].PcRcvCtlRetL.UnitData[Ch].AlarmTilstand = LocalAlarmTilstand; // alarmtilstand er fælles for alle 8 kanaler.
      switch (System.Setup.Reg.Dspl955Name[Ch] BITAND TYPE_MASK)
      {
        case 0: // tom -> afslut for sløjfe
          DataEnd = 1;
          break;
        case 1: // stinkskab
          if(Ch == 0)
            Ch0StinkSkab = 1;

          ComBuf[0].PcRcvCtlRetL.UnitData[Ch].FejlKode = StinkskabFejlkode;
          if(EcoMode)
            ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_DRIFTMODE] = DRIFTMODE_ECO;
          else
            ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_DRIFTMODE] = Drift;
          ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_FLOW] = ((long) Flow[0]*1000) / 1023; // stinkskab anvender altid 1. flowinput
          //ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_AIR] = Aout2UScale;/*MBHoldingRegs.HoldingRegs.LuftIndblaesning;*/  // aktuel luftmængde  Danotek 3
          ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_AIR] = Aout2; /*MBHoldingRegs.HoldingRegs.LuftIndblaesning;*/ // aktuel luftmængde  Danotek 3
          ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_MOTORPOS] = SlaveReturData[4]; // spjældstilling
          ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_LUGEPOS] = MBHoldingRegs.HoldingRegs.LaagePos;

          // Udsugningsspjæld-motordata på Ch 3      NB ikke endelig løsning !!!!
          //--------------------------------------------------------------------------------
          ComBuf[0].PcRcvCtlRetL.UnitData[3].FejlKode = SlaveReturData[6]; // alarmstatus
          ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[0] = (SlaveReturData[0])/* * ((float)Setup.MinAout3/100)*/; // min luft
          ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[1] = (SlaveReturData[1])/* * ((float)Setup.MaxAout3/100)*/; // max luft  (0..10V -> m3/V)   
          ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[2] = SlaveReturData[3]; // setpunkt luftmængde
          ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[3] = SlaveReturData[5]; // differenstryk
          ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[4] = SlaveReturData[2]; // aktuel luftmængde 
          break;
        case 2: // punktsug 
        case 3: // kemiskab  - skal altid være tændt
        case 4: // LAF  - ingen alarmtilstand
        case 6: // ATS
          if(PSAlarm[Ch - Ch0StinkSkab] AND((System.Setup.Reg.Dspl955Name[Ch] BITAND TYPE_MASK) != 4))
            ComBuf[0].PcRcvCtlRetL.UnitData[Ch].FejlKode = SSKFC_FLOW;
          else
            ComBuf[0].PcRcvCtlRetL.UnitData[Ch].FejlKode = 0;
          ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_DRIFTMODE] = PSAlarmEnable[Ch - Ch0StinkSkab];
          if(ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_DRIFTMODE] != DRIFTMODE_OFF)
            ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_FLOW] = ((long) Flow[Ch - TrykKanal]*1000) / 1023;
          else
            ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_FLOW] = 0;
          if(Ch == 0)
            ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_AIR] = MBHoldingRegs.HoldingRegs.LuftIndblaesning;
          else
            ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_AIR] = MBOffsetRegA3[Ch];

          break;
        case 5: // trykstyring
          if(TrykFejl)
            ComBuf[0].PcRcvCtlRetL.UnitData[Ch].FejlKode = SSKFC_FLOW;
          else
            ComBuf[0].PcRcvCtlRetL.UnitData[Ch].FejlKode = 0;

          ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_DRIFTMODE] = (System.Setup.Reg.TrykRegEnable == 0) ? 0 : 1;
          ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_FLOW] = TrykSetpunkt;
          ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_AIR] = 0; // luftmængde kendes ikke !
          ComBuf[0].PcRcvCtlRetL.UnitData[Ch].Data[IDX_LUGEPOS] = TrykInput;

          if(System.Setup.Reg.TrykRegEnable == 3)
            Ch0StinkSkab += 1; // ingen dørkontaktern -> korrektion for evt. efterfølgende punktsug (m.v.) kanaler.                  

          TrykKanal = 1;
          break;
        default:;
      }
      if(DataEnd)
        break;
    }
    Lng = sizeof (PcRcvCtlRetLType);
    LoadHeader(RX_CTLRET, Lng, Adr, 0);
    PcStartTx(Lng, TRUE, 0);
    Ok = 1;
  }
  if(!AfstilLyd)
    AfstilLyd = PCAfstilLyd;
  //if (AlarmLyd)
  //    AlarmLyd = !PCAfstilLyd;
  if( ( System.Setup.Reg.TavsAlarmAktiv == 3 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 5 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 6 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 7 ) )
    TavsAlarm = PCTavsAlarm;
  if( ( ( System.Setup.Reg.TavsAlarmAktiv == 5 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 6 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 7 ) ) AND PCEnergyMode )
  {
    if(!SlaveEnergiModeDetekt)
    {
      SlaveEnergiModeDetekt = 1;
      Drift = 0;
    }
  }
  else SlaveEnergiModeDetekt = 0;
  SlaveMode = 1;
  return Ok;
}

/*---------------------------------------------
Modtag min aoutdata fra PC:
-----------------------------------------------*/
char PcRxMinAoutData(void)
{

  MsgNewData.Aout0Part = (int/*unsigned char*/) ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[0];
  MsgNewData.Aout1APart = (int/*unsigned char*/) ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[1];
  MsgNewData.Aout2Part = (int/*unsigned char*/) ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[2];
  MsgNewData.Aout3Part = (int/*unsigned char*/) ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[3];

  MsgNewData.Aout1BPart = (int/*unsigned char*/) ComBuf[0].PcRcvMsgDataExt.MsgData.Ain[1]; // (gen)anvendes for ikke udvidde datastruktur

  TrigWatchDog();

  if(MsgNewData.Aout0Part != NO_DATA)
  {
    Setup.MinAout0 = (int) ((float) MsgNewData.Aout0Part /** AIO_FS10V / PCUTIL_FS + 0.5*/); /* aout i count */
    Setup.GainAout0 = (float) (Setup.MaxAout0 - Setup.MinAout0) / PCUTIL_FS/*AIO_FS10V*/;
  }
  if(MsgNewData.Aout1APart != NO_DATA)
  {
    Setup.MinAout1A = (int) ((float) MsgNewData.Aout1APart * AIO_FS10V / PCUTIL_FS + 0.5); /* aout i count */
    Setup.GainAout1A = (float) (Setup.MaxAout1A - Setup.MinAout1A) / AIO_FS10V;
  }
  if(MsgNewData.Aout1BPart != NO_DATA)
  {
    Setup.MinAout1B = (int) ((float) MsgNewData.Aout1BPart * AIO_FS10V / PCUTIL_FS + 0.5); /* aout i count */
    Setup.GainAout1B = (float) (Setup.MaxAout1B - Setup.MinAout1B) / AIO_FS10V;
  }
  if(MsgNewData.Aout2Part != NO_DATA)
  {
    Setup.MinAout2 = (int) ((float) MsgNewData.Aout2Part * AIO_FS10V / PCUTIL_FS + 0.5); /* aout i count */
    Setup.GainAout2 = (float) (Setup.MaxAout2 - Setup.MinAout2) / AIO_FS10V;
  }
  if(MsgNewData.Aout3Part != NO_DATA)
  {
    Setup.MinAout3 = (int) ((float) MsgNewData.Aout3Part * AIO_FS10V / PCUTIL_FS + 0.5); /* aout i count */
    Setup.GainAout3 = (float) (Setup.MaxAout3 - Setup.MinAout3) / AIO_FS10V;
  }

  return 1;
}

/*---------------------------------------------
Modtag max aoutdata fra PC:
-----------------------------------------------*/
char PcRxMaxAoutData(void)
{

  MsgNewData.LaagePos = (int/*unsigned char*/) ComBuf[0].PcRcvMsgDataExt.MsgData.Ain[0];
  MsgNewData.Aout0Part = (int/*unsigned char*/) ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[0];
  MsgNewData.Aout1APart = (int/*unsigned char*/) ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[1];
  MsgNewData.Aout2Part = (int/*unsigned char*/) ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[2];
  MsgNewData.Aout3Part = (int/*unsigned char*/) ComBuf[0].PcRcvMsgDataExt.MsgData.Aout[3];

  MsgNewData.Aout1BPart = (int/*unsigned char*/) ComBuf[0].PcRcvMsgDataExt.MsgData.Ain[1]; // (gen)anvendes for ikke udvidde datastruktur

  TrigWatchDog();

  if(MsgNewData.Aout0Part != NO_DATA)
  {
    Setup.MaxAout0 = (int) ((float) MsgNewData.Aout0Part /** AIO_FS10V / PCUTIL_FS + 0.5*/); /* aout i count */
    Setup.GainAout0 = (float) (Setup.MaxAout0 - Setup.MinAout0) / PCUTIL_FS/*AIO_FS10V*/;
  }
  if(MsgNewData.Aout1APart != NO_DATA)
  {
    Setup.MaxAout1A = (int) ((float) MsgNewData.Aout1APart * AIO_FS10V / PCUTIL_FS + 0.5); /* aout i count */
    Setup.GainAout1A = (float) (Setup.MaxAout1A - Setup.MinAout1A) / AIO_FS10V;
  }
  if(MsgNewData.Aout1BPart != NO_DATA)
  {
    Setup.MaxAout1B = (int) ((float) MsgNewData.Aout1BPart * AIO_FS10V / PCUTIL_FS + 0.5); /* aout i count */
    Setup.GainAout1B = (float) (Setup.MaxAout1B - Setup.MinAout1B) / AIO_FS10V;
  }
  if(MsgNewData.Aout2Part != NO_DATA)
  {
    Setup.MaxAout2 = (int) ((float) MsgNewData.Aout2Part * AIO_FS10V / PCUTIL_FS + 0.5); /* aout i count */
    Setup.GainAout2 = (float) (Setup.MaxAout2 - Setup.MinAout2) / AIO_FS10V;
  }
  if(MsgNewData.Aout3Part != NO_DATA)
  {
    Setup.MaxAout3 = (int) ((float) MsgNewData.Aout3Part * AIO_FS10V / PCUTIL_FS + 0.5); /* aout i count */
    Setup.GainAout3 = (float) (Setup.MaxAout3 - Setup.MinAout3) / AIO_FS10V;
  }

  return 1;
}

/*-----------------------------------------------------------------
Modtag ordre: indlæs min. for sum-analoge indgange:
------------------------------------------------------------------*/
char PcRxSetMinAin(void)
{
  char Idx;
  int Sum;
  int AoSum[AOUT_NBR];
  char AoIdx;
  char AinNbr;


  AinNbr = System.Setup.Reg.AinNbr;
  if((System.Setup.Reg.A1Rumsug != 0) OR(System.Setup.Reg.A2Rumsug != 0))
  { // rumsug aktiv
    AinNbr -= 1;
    if(AinNbr < 1)
      AinNbr = 1;
  }

  if(System.Setup.Reg.SumBox == 0) // ikke sumbox
  {
    for (Idx = 0; Idx < AinNbr; Idx++)
    {
      if(Idx >= ANTALIDX_GRP1)
      {
        Setup.AinScale[Idx + OFFSETIDX_GRP2].Min = (int) GetAin(AIN_START - (Idx + OFFSETIDX_GRP2), 1);
        Setup.AinScale[Idx + OFFSETIDX_GRP2].Gain = (float) AIO_FS / (Setup.AinScale[Idx + OFFSETIDX_GRP2].Max - Setup.AinScale[Idx + OFFSETIDX_GRP2].Min);
      }
      else
      {
        Setup.AinScale[Idx].Min = (int) GetAin(AIN_START - Idx, 1);
        Setup.AinScale[Idx].Gain = (float) AIO_FS / (Setup.AinScale[Idx].Max - Setup.AinScale[Idx].Min);
      }
    }
  }
  else
  { // sumbox
    Sum = 0;
    for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
      AoSum[AoIdx] = 0;

    for (Idx = 0; Idx < AinNbr; Idx++)
    {
      if(Idx == LAAGE_IDX AND(System.Setup.Reg.SumBox == 1))
      { // kombineret skab og sumbox
        Setup.AinScale[Idx].Min = (int) GetAin(AIN_START - Idx, 1);
        Setup.AinScale[Idx].Gain = (float) AIO_FS / (Setup.AinScale[Idx].Max - Setup.AinScale[Idx].Min);
        Sum = 0;
      }
      else
      {
        Sum = (int) GetAin(AIN_START - Idx, 1);
      }
      for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
      {
        if((Idx >= System.Setup.Reg.AoutSumStart[AoIdx]) AND(Idx <= (System.Setup.Reg.AoutSumStart[AoIdx] + System.Setup.Reg.AoutSumAntal[AoIdx] - 1)))
          AoSum[AoIdx] += Sum;
      }
    }

    for (Idx = 0; Idx < System.Setup.Reg.AntalSerStyring; Idx++) //qrst
    { // summering af luftmængder fra eksterne / serielt forbundne styringer:
      if(MBHoldingRegs.HoldingRegs.SystemDetails[(Idx * 32) + 0] != 0) // kanal 1,  type
        Sum = MBHoldingRegs.HoldingRegs.SystemDetails[(Idx * 32) + 5]; // kanal 1, luftmængde
      else Sum = 0;

      for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
      { // eksterne styringer har nr. 10...35  i register System.Setup.Reg.AoutSumStart[1..4]
        if(((Idx + 10) >= System.Setup.Reg.AoutSumStart[AoIdx]) AND((Idx + 10) <= (System.Setup.Reg.AoutSumStart[AoIdx] + System.Setup.Reg.AoutSumAntal[AoIdx] - 1)))
          AoSum[AoIdx] += Sum;
      }
    }

    for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
    {
      Setup.SumScale[AoIdx].Min = AoSum[AoIdx];
      Setup.SumScale[AoIdx].Gain = (float) AIO_FS / (Setup.SumScale[AoIdx].Max - Setup.SumScale[AoIdx].Min);
      //if (System.Setup.Reg.AntalSerStyring == 0)
      //  Setup.SumScale[AoIdx].Gain = (Setup.SumScale[AoIdx].Gain * AinNbr) / System.Setup.Reg.AinNbr;
    }
  }

  return 1;

}

/*-----------------------------------------------------------------
Modtag ordre: indlæs max. for sum-analoge indgange:
------------------------------------------------------------------*/
char PcRxSetMaxAin(void)
{
  char Idx;
  int Sum;
  int AoSum[AOUT_NBR];
  char AoIdx;
  char AinNbr;


  AinNbr = System.Setup.Reg.AinNbr;
  if((System.Setup.Reg.A1Rumsug != 0) OR(System.Setup.Reg.A2Rumsug != 0))
  { // rumsug aktiv
    AinNbr -= 1;
    if(AinNbr < 1)
      AinNbr = 1;
  }

  if(System.Setup.Reg.LaageMax == 1) // indlæs enkelte låges max. (alle 10 ain indlæses).
  {
    for (Idx = 0; Idx < MAX_AIN; Idx++)
      Setup.AinLimit[Idx] = (int) GetAin(AIN_START - Idx, 1);
    System.Setup.Reg.LaageMax = 0;
  }
  else if(System.Setup.Reg.LaageMax == 2) // enkelte låges max. disables (alle 10 ain).
  {
    for (Idx = 0; Idx < MAX_AIN; Idx++)
      Setup.AinLimit[Idx] = 1024;
    System.Setup.Reg.LaageMax = 0;
  }
  else if(System.Setup.Reg.SumBox == 0) // ikke sumbox
  {
    for (Idx = 0; Idx < AinNbr; Idx++)
    {
      if(Idx >= ANTALIDX_GRP1)
      {
        Setup.AinScale[Idx + OFFSETIDX_GRP2].Max = (int) GetAin(AIN_START - (Idx + OFFSETIDX_GRP2), 1);
        Setup.AinScale[Idx + OFFSETIDX_GRP2].Gain = (float) AIO_FS / (Setup.AinScale[Idx + OFFSETIDX_GRP2].Max - Setup.AinScale[Idx + OFFSETIDX_GRP2].Min);
      }
      else
      {
        Setup.AinScale[Idx].Max = (int) GetAin(AIN_START - Idx, 1);
        Setup.AinScale[Idx].Gain = (float) AIO_FS / (Setup.AinScale[Idx].Max - Setup.AinScale[Idx].Min);
      }
    }
  }
  else
  { // sumbox
    Sum = 0;
    for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
      AoSum[AoIdx] = 0;

    for (Idx = 0; Idx < AinNbr; Idx++)
    {
      if(Idx == LAAGE_IDX AND(System.Setup.Reg.SumBox == 1))
      { // kombineret skab og sumbox  
        Setup.AinScale[Idx].Max = (int) GetAin(AIN_START - Idx, 1);
        Setup.AinScale[Idx].Gain = (float) AIO_FS / (Setup.AinScale[Idx].Max - Setup.AinScale[Idx].Min);
        Sum = AIO_FS;
      }
      else
      {
        Sum = (int) GetAin(AIN_START - Idx, 1);
      }

      for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
      {
        if((Idx >= System.Setup.Reg.AoutSumStart[AoIdx]) AND(Idx <= (System.Setup.Reg.AoutSumStart[AoIdx] + System.Setup.Reg.AoutSumAntal[AoIdx] - 1)))
          AoSum[AoIdx] += Sum;
      }
    }

    for (Idx = 0; Idx < System.Setup.Reg.AntalSerStyring; Idx++) //qrst
    { // summering af luftmængder fra eksterne / serielt forbundne styringer:
      if(MBHoldingRegs.HoldingRegs.SystemDetails[(Idx * 32) + 0] != 0) // kanal 1,  type
        Sum = MBHoldingRegs.HoldingRegs.SystemDetails[(Idx * 32) + 5]; // kanal 1, luftmængde
      else Sum = 0;

      for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
      { // eksterne styringer har nr. 10...35  i register System.Setup.Reg.AoutSumStart[1..4]
        if(((Idx + 10) >= System.Setup.Reg.AoutSumStart[AoIdx]) AND((Idx + 10) <= (System.Setup.Reg.AoutSumStart[AoIdx] + System.Setup.Reg.AoutSumAntal[AoIdx] - 1)))
          AoSum[AoIdx] += Sum;
      }
    }

    for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
    {
      Setup.SumScale[AoIdx].Max = AoSum[AoIdx];
      Setup.SumScale[AoIdx].Gain = (float) AIO_FS / (Setup.SumScale[AoIdx].Max - Setup.SumScale[AoIdx].Min);
      //if (System.Setup.Reg.AntalSerStyring == 0)
      //  Setup.SumScale[AoIdx].Gain = (Setup.SumScale[AoIdx].Gain * AinNbr) / System.Setup.Reg.AinNbr;
    }
  }

  return 1;

}

/*---------------------------------------------
Modtag ordre: set flowoffset, kanal 1:
-----------------------------------------------*/
char PcRxSetMinFlow0(void)
{
  SetFlowOffsetAuto(0);

  return 1;
}

/*---------------------------------------------
Modtag ordre: set flowoffset, kanal 2:
-----------------------------------------------*/
char PcRxSetMinFlow1(void)
{

  SetFlowOffsetAuto(1);

  return 1;
}

/*---------------------------------------------
Modtag ordre: set flowoffset, kanal 3:
-----------------------------------------------*/
char PcRxSetMinFlow2(void)
{
  SetFlowOffsetAuto(2);

  return 1;
}

/*---------------------------------------------
Modtag ordre: set flowoffset, kanal 4:
-----------------------------------------------*/
char PcRxSetMinFlow3(void)
{
  SetFlowOffsetAuto(3);

  return 1;
}

/*---------------------------------------------
Modtag ordre: set flowoffset, kanal 5:
-----------------------------------------------*/
char PcRxSetMinFlow4(void)
{
  SetFlowOffsetAuto(4);

  return 1;
}

/*---------------------------------------------
Modtag ordre: set flowoffset, kanal 6:
-----------------------------------------------*/
char PcRxSetMinFlow5(void)
{
  SetFlowOffsetAuto(5);

  return 1;
}

/*---------------------------------------------
Modtag ordre: set flowoffset, kanal 7:
-----------------------------------------------*/
char PcRxSetMinFlow6(void)
{
  SetFlowOffsetAuto(6);

  return 1;
}

/*---------------------------------------------
Modtag ordre: set flowoffset, kanal 8:
-----------------------------------------------*/
char PcRxSetMinFlow7(void)
{
  SetFlowOffsetAuto(7);

  return 1;
}

/*---------------------------------------------
Modtag 16 bit register:
-----------------------------------------------*/
char PcRxIReg(int No, int Data)
{
  char AoIdx;

  if(No == 1) // AinNbr
  {
    if(System.Setup.RegTab[1] != Data)
    { // nye data i register 1 (antal ain):
      for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
      {
        if(System.Setup.Reg.AoutSumStart[AoIdx] < 10)
        { // summering af analoge udgange
          System.Setup.Reg.AoutSumStart[AoIdx] = 0;
          if(((System.Setup.Reg.A1Rumsug != 0) OR(System.Setup.Reg.A2Rumsug != 0)) AND(AoIdx == 2))
          { // rumsug aktiveret og A3
            if(Data > 1)
              System.Setup.Reg.AoutSumAntal[AoIdx] = Data - 1;
          }
          else System.Setup.Reg.AoutSumAntal[AoIdx] = Data; // ikke rumsug
        }
      }
    }
  }

  System.Setup.RegTab[No] = Data;

  return 1;
}

/*---------------------------------------------
Modtag 16 bit register:
-----------------------------------------------*/
char PcRxAdr(unsigned char Adr)
{
  System.Setup.Reg.Rs485Adr = Adr;

  return 1;
}

/*---------------------------------------------
Modtag flowoffset fra PC:
-----------------------------------------------*/
char PcRxMinFlow(void)
{
  char Idx;

  for (Idx = 0; Idx < 8; Idx++)
    Setup.FlowScale[Idx].Offset = ComBuf[0].PcRcvMsgDataExt.MsgData.Flow[Idx];

  return 1;
}

/*---------------------------------------------
Modtag flowgain fra PC:
-----------------------------------------------*/
char PcRxMaxFlow(void)
{
  char Idx;

  for (Idx = 0; Idx < 8; Idx++)
    Setup.FlowScale[Idx].Gain = ComBuf[0].PcRcvMsgDataExt.MsgData.Flow[Idx];

  return 1;
}

/*---------------------------------------------
Modtag komplet setup fra PC:
-----------------------------------------------*/
char PcRxSetup(void)
{

  Setup = ComBuf[0].PcRcvSetup.Setup;

  return 1;
}

/*---------------------------------------------
Modtag ordre: Set Ain x min. eller max.:
-----------------------------------------------*/
char PcRxSetAin(char Ch, char Max)
{
  if(!Max)
    Setup.AinScale[Ch].Min = (int) GetAin(AIN_START - Ch, 1);
  else
    Setup.AinScale[Ch].Max = (int) GetAin(AIN_START - Ch, 1);

  Setup.AinScale[Ch].Gain = (float) AIO_FS / (Setup.AinScale[Ch].Max - Setup.AinScale[Ch].Min);

  return 1;
}


/*---------------------------------------------
Modtag returdata fra slave (eller PC)
-----------------------------------------------*/
#define ONLINE_MASK         0x01    // OK
char OutTypeReq[2] = 0, 0;

char PcRxCtlRet(char Ch)
{
  if(OutTypeReq[Ch] == 4)
  {
    SlaveDataModtaget = (unsigned char) (ComBuf[Ch].PcRcvCtlRet4.OutData[6]);
    SlaveReturData[0] = ComBuf[Ch].PcRcvCtlRet4.OutData[0];
    SlaveReturData[1] = ComBuf[Ch].PcRcvCtlRet4.OutData[1];
    SlaveReturData[2] = ComBuf[Ch].PcRcvCtlRet4.OutData[2];
    SlaveReturData[3] = ComBuf[Ch].PcRcvCtlRet4.OutData[3];
    SlaveReturData[4] = ComBuf[Ch].PcRcvCtlRet4.OutData[4];
    SlaveReturData[5] = ComBuf[Ch].PcRcvCtlRet4.OutData[5];
    SlaveReturData[6] = ComBuf[Ch].PcRcvCtlRet4.OutData[6] BITAND(BITINVERT ONLINE_MASK);
    SlaveReturData[7] = ComBuf[Ch].PcRcvCtlRet4.OutData[7];
  }

  else
  { // outtype 3
    SlaveDataModtaget = (unsigned char) (ComBuf[Ch].PcRcvCtlRet.OutData[0]);
    SlaveReturData[0] = ComBuf[Ch].PcRcvCtlRet.OutData[0] BITAND(BITINVERT ONLINE_MASK);
    SlaveReturData[1] = ComBuf[Ch].PcRcvCtlRet.OutData[1];
    SlaveReturData[2] = ComBuf[Ch].PcRcvCtlRet.OutData[2];
  }
  return 1;
}

/*---------------------------------------------
Send 16 bit måleværdi til PC eller slave
-----------------------------------------------*/
char PcRxMsgData16(unsigned char Adr, int Data)
{
  char Ok = 0;
  PcLngType Lng;

  if(TxRdy)
  {
    ComBuf[0].PcRcvMsgData16.MsgData = Data;

    Lng = sizeof (PcRcvMsgData16Type);
    LoadHeader(RX_MSGDATA16, Lng, Adr, 0);
    AwaitSlvData[0] = Adr; // slave adr. 26..50
    PcStartTx(Lng, TRUE, 0);
    Ok = 1;

    InitTimer(TIMER_UTIL, 2000);
    while (!TRMT1 AND !Timeout(TIMER_UTIL))
      TrigWatchDog();
    if(!TxRdy OR !TRMT1)
      Ok = 0;

    InitTimer(TIMER_UTIL, 2);
    while (!Timeout(TIMER_UTIL))
      TrigWatchDog();
    PcStartRx(0);

  }
  return Ok;
}

/*-----------------------------------------------------------------------
Send 16 bit styresignal + digitale styresignaler til slave (eller PC).
Slave (eller PC) returnerer 0,3 eller 8 stk. 16 bit værdier.
------------------------------------------------------------------------*/

char PcRxCtl(unsigned char Adr, int CtlData, unsigned CtlBits, char OutType, char Ch)
{
  char Ok = 0;
  PcLngType Lng;

  if(TxRdy)
  {
    ComBuf[Ch].PcRcvCtl.CtlData = CtlData;
    ComBuf[Ch].PcRcvCtl.CtlBits = CtlBits;
    ComBuf[Ch].PcRcvCtl.OutType = OutType;
    OutTypeReq[Ch] = OutType;

    Lng = sizeof (PcRcvCtlType);
    LoadHeader(RX_CTLRW, Lng, Adr, Ch);
    AwaitSlvData[Ch] = Adr; // slave adr.
    PcStartTx(Lng, TRUE, Ch);
    Ok = 1;

    InitTimer(TIMER_UTIL, 2000);
    if(Ch == 0)
    {
      while (!TRMT1 AND !Timeout(TIMER_UTIL))
        TrigWatchDog();
      if(!TxRdy OR !TRMT1)
        Ok = 0;
    }
    else
    { // Ch 1
      while (!TRMT2 AND !Timeout(TIMER_UTIL))
        TrigWatchDog();
      if(!MBTxRdy OR !TRMT2)
        Ok = 0;
    }


    InitTimer(TIMER_UTIL, 2);
    while (!Timeout(TIMER_UTIL))
      TrigWatchDog();
    PcStartRx(Ch);

  }
  return Ok;
}

/*-----------------------------------------------------------------------
Send x antal 16 bit data + digitale styresignaler til slave (eller PC).
Slave (eller PC) returnerer 0,3 eller 8 stk. 16 bit værdier.
------------------------------------------------------------------------*/
char PcRxMltCtl(unsigned char Adr, int CtlDataAdr, int CtlDataCnt, int *CtlData, unsigned CtlBits, char OutType)
{
  char Ok = 0;
  PcLngType Lng;
  int Idx;

  if(TxRdy)
  {
    ComBuf[0].PcRcvMltCtl.CtlDataAdr = CtlDataAdr;
    ComBuf[0].PcRcvMltCtl.CtlDataCnt = CtlDataCnt;
    if(CtlDataCnt > 100)
      CtlDataCnt = 100;
    if(CtlDataCnt < 0)
      CtlDataCnt = 0;
    for (Idx = 0; Idx < CtlDataCnt; Idx++)
    {
      ComBuf[0].PcRcvMltCtl.CtlData[Idx] = *(CtlData + Idx);
    }
    ComBuf[0].PcRcvMltCtl.CtlBits = CtlBits;
    ComBuf[0].PcRcvMltCtl.OutType = OutType;

    Lng = sizeof (PcRcvMltCtlType);
    LoadHeader(RX_CTLRW, Lng, Adr, 0);
    AwaitSlvData[0] = Adr; // slave adr.
    PcStartTx(Lng, TRUE, 0);
    Ok = 1;

    InitTimer(TIMER_UTIL, 2000);
    while (!TRMT1 AND !Timeout(TIMER_UTIL))
      TrigWatchDog();
    if(!TxRdy OR !TRMT1)
      Ok = 0;

    InitTimer(TIMER_UTIL, 2);
    while (!Timeout(TIMER_UTIL))
      TrigWatchDog();
    PcStartRx(0);

  }
  return Ok;
}

/*---------------------------------------------
Send ack (incl. status) til PC:
-----------------------------------------------*/
char PcTxAck(unsigned char Status, unsigned char Adr)
{
  PcLngType Lng;
  char Ok = 0;

  if(TxRdy)
  {
    ComBuf[0].PcRcvAck.Status = Status;
    Lng = sizeof (PcRcvAckType);
    LoadHeader(RX_ACK, Lng, Adr, 0);
    PcStartTx(Lng, TRUE, 0);
    Ok = 1;
  }
  return Ok;
}

/*char PcTxLVAck( unsigned char Status, unsigned char Adr )
  {
	PcLngType Lng;
	char Ok = 0;

	if (TxRdy)
	  {
		ComBuf[0].PcRcvAck.Status = Status;
		Lng = sizeof(PcRcvAckType);
        LoadLVHeader(RX_ACK, Lng, Adr, 0);
        PcStartTx(Lng, TRUE, 0);
		Ok = 1;
	  }
	return Ok;
  }*/

/*--------------------------------------------------
Verifikation af telegram modtaget fra PC:
Hvis telegram indeholder kalib. Ordre checkes
dipswitchskode.
---------------------------------------------------*/
char PcDataOk(char Ch)
{
  char Ok = 1;

  TrigWatchDog();
  
  if(RxErr AND(Ch == 0))
  {
    Ok = 0;
  }
  else if(MBRxErr AND(Ch == 1))
  {
    Ok = 0;
  }
  else if((ComBuf[Ch].PcHeader.DstAdr == PC_ADR) AND((ComBuf[Ch].PcHeader.SrcAdr < 1) OR(ComBuf[Ch].PcHeader.SrcAdr > 200)))
  { // data til master ikke afsendt fra kendte slaver !
    Ok = 0;
  }
  else if((ComBuf[Ch].PcHeader.DstAdr == PC_ADR) AND(ComBuf[Ch].PcHeader.SrcAdr != AwaitSlvData[Ch]))
  { // data til master ikke afsendt fra den korrekte slave !
    Ok = 0;
  }
  else if((ComBuf[Ch].PcHeader.Cmd < MIN_CMD) OR(ComBuf[Ch].PcHeader.Cmd > MAX_CMD))
  {
    Ok = 0;
  }
  else if((ComBuf[Ch].PcHeader.Lng < (sizeof (PcHdrType) + sizeof (PcTrlType))) OR(ComBuf[Ch].PcHeader.Lng > (MAX_COMBUF - 2)))
  {
    Ok = 0;
  }
  else if(PcCalcCs(ComBuf[Ch].PcHeader.Lng, Ch) != ComBuf[Ch].IntCom[ComBuf[Ch].PcHeader.Lng - sizeof (PcTrlType)])
  {
    Ok = 0;
  }
  else if(ComBuf[Ch].IntCom[ComBuf[Ch].PcHeader.Lng - 1] != PCCOM_STOP)
  {
    Ok = 0;
  }
  else if((ComBuf[Ch].PcHeader.Cmd >= CAL_START) AND(Setup.AccessLevel != 0))
  {
    Ok = 0;
  }
  else if((ComBuf[Ch].PcHeader.DstAdr != System.Setup.Reg.Rs485Adr) AND(ComBuf[Ch].PcHeader.DstAdr != (System.Setup.Reg.Rs485Adr + 200)) AND
    (ComBuf[Ch].PcHeader.DstAdr != TEST_ADR) AND(ComBuf[Ch].PcHeader.DstAdr != PC_ADR))
  {
    Ok = 0;
    if(Ch == 0)
      SetupPcOnline = 1; // kommuniktion med anden SN937 eller SN950
    else SetupPcOnlineCom2 = 1;
  }
  
  if ( Ok )
  {
    if ( Timeout( TIMER_EEPROM_LOCK ) )
    {
      bEEpromLocked = TRUE;
    }
  }

  if(!Ok)
  {
    /*set_bit(DOUT_TST);*/
    PcStartRx(Ch);
  }
  return Ok;
}

char ReqLVReg(int No, unsigned char Adr);
char SetLVReg( int No, int Data );
char GatewayReq( char CommandNo );

/*------------------------------------------------
Fortolkning af data modtaget fra PC:
---------------------------------------------------*/
char PcDataDecode(void)
{
  char Ok = 0;
  char NySetup = 0;

  InitTimer(TIMER_UTIL, 30);
  TrigWatchDog();
  while (!Timeout(TIMER_UTIL)); /* afvent modtager (PC) klar */
  SetupPcOnline = 0;
  
  if ( ( ComBuf[0].PcHeader.DstAdr >= GATEWAY_OFFSET ) AND
       ( ComBuf[0].PcHeader.DstAdr < GATEWAY_OFFSET + 10 ) )  // Forespørgelse til motorstyring (gateway funktion))
  {
    switch (ComBuf[0].PcHeader.Cmd)
    {
      case TX_MSGDATA_EXT: /* telegram: send alle måleværdier */
        Ok = GatewayReq( TX_MSGDATA_EXT );
        SetupPcOnlineCom2 = 1; // Stop COM2
        break;
      case TX_IREG: /* telegram: send 16 bit register */
        Ok = GatewayReq( TX_IREG );
        SetupPcOnlineCom2 = 1; // Stop COM2
        break;
      case RX_SET_MIN_AIN: /* telegram: indlæs min. ain. */
        Ok = GatewayReq( RX_SET_MIN_AIN );
        SetupPcOnlineCom2 = 1; // Stop COM2
        break;
      case RX_SET_MAX_AIN: /* telegram: indlæs max. ain. */
        Ok = GatewayReq( RX_SET_MAX_AIN );
        SetupPcOnlineCom2 = 1; // Stop COM2
        break;
      case RX_IREG: /* telegram: modtag 16 bit register */
        Ok = GatewayReq( RX_IREG );
        SetupPcOnlineCom2 = 1; // Stop COM2
        break;
      default:
        break;
    }
  }
  else // Forspørgelse til sumboks
  {
    switch (ComBuf[0].PcHeader.Cmd)
    {
        //case TX_ID:        		/* telegram: send ID */
        //  Ok = PcTxID(PC_ADR);
        //  break;
      case TX_MSGDATA_EXT: /* telegram: send alle måleværdier */
        Ok = PcTxMsgDataExt(PC_ADR, 0);
        SetupPcOnline = 1;
        break;
      case TX_MSGDATA_SERVICE: /* telegram: send alle serviceværdier */
        Ok = PcTxMsgDataService(PC_ADR, 0);
        SetupPcOnline = 1;
        break;
      case TX_MINAOUT: /* telegram: send min aoutv?rdier */
        Ok = PcTxMinAoutData(PC_ADR);
        SetupPcOnline = 1;
        break;
      case TX_MAXAOUT: /* telegram: send max aoutv?rdier */
        Ok = PcTxMaxAoutData(PC_ADR);
        SetupPcOnline = 1;
        break;
      case TX_IREG: /* telegram: send 16 bit register */
        Ok = PcTxIReg(ComBuf[0].PcRcvIReg.RegNo, PC_ADR);
        SetupPcOnline = 1;
        break;
      case TX_MINFLOW: /* telegram: send flowoffset */
        Ok = PcTxMinFlow(PC_ADR);
        SetupPcOnline = 1;
        break;
      case TX_MAXFLOW: /* telegram: send flowgain */
        Ok = PcTxMaxFlow(PC_ADR);
        SetupPcOnline = 1;
        break;
      case TX_SETUP: /* telegram: send komplet setup */
        Ok = PcTxSetup(PC_ADR);
        SetupPcOnline = 1;
        break;

      case TX_REQ_UNLOCK: /* telegram: send request to unlock */
        Ok = PcTxReqUnlock(PC_ADR);
        SetupPcOnline = 1;
        break;
      case TX_REQ_ISLOCKED: /* telegram: send request locked status */
        if ( ComBuf[0].PcHeader.SrcAdr == PC_ADR )
        {
          Ok = PcTxReqLockedStatus( ComBuf[0].PcRcvMsgData16.MsgData, PC_ADR );
          SetupPcOnline = 1;
        }
        break;

      case RX_MINAOUT: /* telegram: modtag min aoutværdier */
        if ( bEEpromLocked == TRUE )
        {
          Ok = PcTxAck(0, PC_ADR); // Nack
        }
        else
        {
          Ok = PcRxMinAoutData();
          NySetup = 1;
        }
        break;
      case RX_MAXAOUT: /* telegram: modtag max aoutværdier */
        if ( bEEpromLocked == TRUE )
        {
          Ok = PcTxAck(0, PC_ADR); // Nack
        }
        else
        {
          Ok = PcRxMaxAoutData();
          NySetup = 1;
        }
        break;
      case RX_SET_MIN_AIN: /* telegram: indlæs min. ain. */
        Ok = PcRxSetMinAin();
        NySetup = 1;
        break;
      case RX_SET_MAX_AIN: /* telegram: indlæs max. ain. */
        Ok = PcRxSetMaxAin();
        NySetup = 1;
        break;
      case RX_SET_MIN_FLOW0: /* telegram: set flowoffset - kanal 1 */
        Ok = PcRxSetMinFlow0();
        NySetup = 1;
        break;
      case RX_SET_MIN_FLOW1: /* telegram: set flowoffset - kanal 2 */
        Ok = PcRxSetMinFlow1();
        NySetup = 1;
        break;
      case RX_SET_MIN_FLOW2: /* telegram: set flowoffset - kanal 3 */
        Ok = PcRxSetMinFlow2();
        NySetup = 1;
        break;
      case RX_SET_MIN_FLOW3: /* telegram: set flowoffset - kanal 4 */
        Ok = PcRxSetMinFlow3();
        NySetup = 1;
        break;
      case RX_SET_MIN_FLOW4: /* telegram: set flowoffset - kanal 5 */
        Ok = PcRxSetMinFlow4();
        NySetup = 1;
        break;
      case RX_SET_MIN_FLOW5: /* telegram: set flowoffset - kanal 6 */
        Ok = PcRxSetMinFlow5();
        NySetup = 1;
        break;
      case RX_SET_MIN_FLOW6: /* telegram: set flowoffset - kanal 7 */
        Ok = PcRxSetMinFlow6();
        NySetup = 1;
        break;
      case RX_SET_MIN_FLOW7: /* telegram: set flowoffset - kanal 8 */
        Ok = PcRxSetMinFlow7();
        NySetup = 1;
        break;
      case RX_IREG: /* telegram: modtag 16 bit register */
        if ( bEEpromLocked == TRUE )
        {
          Ok = PcTxAck(0, PC_ADR); // Nack
        }
        else
        {
          Ok = PcRxIReg(ComBuf[0].PcRcvIReg.RegNo, ComBuf[0].PcRcvIReg.RegData);
          NySetup = 1;
        }
        break;
      case RX_ADR: /* telegram: modtag RS485 adresse */
        Ok = PcRxAdr(ComBuf[0].PcRcvAdr.Adresse);
        NySetup = 1;
        break;
      case RX_MINFLOW: /* telegram: modtag flow offset */
        if ( bEEpromLocked == TRUE )
        {
          Ok = PcTxAck(0, PC_ADR); // Nack
        }
        else
        {
          Ok = PcRxMinFlow();
          NySetup = 1;
        }
        break;
      case RX_MAXFLOW: /* telegram: modtag flow gain     0x3B*/
        if ( bEEpromLocked == TRUE )
        {
          Ok = PcTxAck(0, PC_ADR); // Nack
        }
        else
        {
          Ok = PcRxMaxFlow();
          NySetup = 1;
        }
        break;
      case RX_SETUP: /* telegram: modtag komplet setup */
        Ok = PcRxSetup();
        NySetup = 1;
        break;
      case RX_SETAIN: /* telegram: saet ain x min eller max */
        Ok = PcRxSetAin(ComBuf[0].PcRcvSetAin.Ch, ComBuf[0].PcRcvSetAin.Max);
        NySetup = 1;
        break;
      case RX_CTLRET: /* telegram: modtag måleværdier fra slave (svar på PcRxCtl eller PcRcvMltClt) */
        Ok = PcRxCtlRet(0);
        AwaitSlvData[0] = 0;
        break;
      case RX_ACK:
        SlaveDataModtaget = ComBuf[0].PcRcvAck.Status;
        AwaitSlvData[0] = 0;
        break;
      case RX_CTLRW: /* telegram: modtag styresignal fra master/sumboks (returner outputdata) */
        Ok = PcRxCtlRW(ComBuf[0].PcRcvCtl.CtlData, ComBuf[0].PcRcvCtl.OutType, ComBuf[0].PcRcvCtl.CtlBits, ComBuf[0].PcRcvCtl.Hdr.SrcAdr);
        break;

      default:;
    }
  }

  if(NySetup)
  {
    if(Ok)
    {
      Ok = InitSetup();
    }
    if(ComBuf[0].PcRcvIReg.RegNo == 132) // MODBUS baud rate m.v.
    {
      MBStartRx();
    }
    if(Ok)
    {
      // EEPROM_WR_DELAY
      // WriteSetup();
      InitTimer( TIMER_EEPROM_WRITE_DELAY, 2000 ); // Delay write to EEPROM if eg PC tool sends a lot of write to registers
      bRequestEEpromWrite = TRUE;
    }
    Ok = PcTxAck(Ok, PC_ADR);
  }

  InitTimer(TIMER_UTIL, 2000);
  while (!TRMT1 AND !Timeout(TIMER_UTIL))
    TrigWatchDog();
  if(!TxRdy OR !TRMT1)
  {
    Ok = 0; /* fejl i transmission til PC */
  }

  InitTimer(TIMER_UTIL, 2);
  while (!Timeout(TIMER_UTIL)) /* pause før transmitter disables */
    TrigWatchDog();
  PcStartRx(0);
  return Ok;
}

/*------------------------------------------------
Fortolkning af data modtaget fra SN949:
---------------------------------------------------*/
char PcDataDecodeCom2(void)
{
  char Ok = 0;

  InitTimer(TIMER_UTIL, 30);
  TrigWatchDog();
  while (!Timeout(TIMER_UTIL)); /* afvent modtager (PC) klar */
  SetupPcOnlineCom2 = 0;

  switch (ComBuf[1].PcHeader.Cmd)
  {
    case TX_MSGDATA_EXT: /* telegram: send alle måleværdier */
      Ok = PcTxMsgDataExt(PC_ADR, 1);
      SetupPcOnlineCom2 = 1;
      break;

    case RX_CTLRET: /* telegram: modtag måleværdier fra slave (svar på PcRxCtl eller PcRcvMltClt) */
      Ok = PcRxCtlRet(1);
      AwaitSlvData[1] = 0;
      break;

    default:;
  };

  InitTimer(TIMER_UTIL, 2000);
  while (!TRMT2 AND !Timeout(TIMER_UTIL))
    TrigWatchDog();
  if(!MBTxRdy OR !TRMT2)
  {
    Ok = 0; /* fejl i transmission til PC */
  }

  InitTimer(TIMER_UTIL, 2);
  while (!Timeout(TIMER_UTIL)) /* pause før transmitter disables */
    TrigWatchDog();
  PcStartRx(1);
  return Ok;
}


/*--------------------------------------------------------------------------------------------
Start MODBUS funktioner
---------------------------------------------------------------------------------------------*/

//MBHoldingRegsType MBHoldingRegs;

unsigned char ExCode = 0;

// High-Order Byte Table
/* Table of CRC values for high?order byte */
const /*static*/ unsigned char auchCRCHi[] = {
  0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
  0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
  0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01,
  0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
  0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81,
  0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0,
  0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01,
  0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
  0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
  0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
  0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01,
  0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
  0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
  0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0,
  0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01,
  0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
  0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81,
  0x40
};
// Low-Order Byte Table
/* Table of CRC values for low?order byte */
const /*static*/ char auchCRCLo[] = {
  0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7, 0x05, 0xC5, 0xC4,
  0x04, 0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09,
  0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD,
  0x1D, 0x1C, 0xDC, 0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
  0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32, 0x36, 0xF6, 0xF7,
  0x37, 0xF5, 0x35, 0x34, 0xF4, 0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A,
  0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38, 0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE,
  0x2E, 0x2F, 0xEF, 0x2D, 0xED, 0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
  0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60, 0x61, 0xA1, 0x63, 0xA3, 0xA2,
  0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4, 0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F,
  0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68, 0x78, 0xB8, 0xB9, 0x79, 0xBB,
  0x7B, 0x7A, 0xBA, 0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
  0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0, 0x50, 0x90, 0x91,
  0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C,
  0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98, 0x88,
  0x48, 0x49, 0x89, 0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
  0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83, 0x41, 0x81, 0x80,
  0x40
};

unsigned int CRC16(unsigned char *puchMsg, unsigned int usDataLen)
{
  unsigned char uchCRCHi = 0xFF; /* high byte of CRC initialized */
  unsigned char uchCRCLo = 0xFF; /* low byte of CRC initialized */
  unsigned uIndex; /* will index into CRC lookup table */

  while (usDataLen--) /* pass through message buffer */
  {
    uIndex = uchCRCLo ^ *puchMsg++; /* calculate the CRC */
    uchCRCLo = uchCRCHi ^ auchCRCHi[uIndex];
    uchCRCHi = auchCRCLo[uIndex];
  }
  return (uchCRCHi << 8 | uchCRCLo);
}

/*------------------------------------------------------
Swap bytes i 16 bit variabel.
------------------------------------------------------*/
unsigned int SwapI(unsigned int Data)
{
  unsigned char LoByte;

  LoByte = (Data >> 8);
  Data = (Data << 8) BITOR LoByte;

  return Data;
}

/*---------------------------------------------
Send fejlkode (ExceptionCode) til master:
-----------------------------------------------*/
char MBSendErrorCode(unsigned char FuncCode, unsigned char ExCode, char Ch)
{
  char Ok = 0;
  int Lng;

  if((TxRdy AND(Ch == 0)) OR(MBTxRdy AND(Ch == 1)))
  {
    ComBuf[Ch].MBReadRegsRsp.DstAdr = System.Setup.Reg.RS485AdrMB;
    ComBuf[Ch].MBSendErrorCode.ErrorCode = FuncCode BITOR 0x80;
    ComBuf[Ch].MBSendErrorCode.ExcCode = ExCode;
    ComBuf[Ch].MBSendErrorCode.CRC = CRC16((unsigned char*) &(ComBuf[Ch]), 3);
    Lng = 5;
    ExCode = 0;

    if(Ch == 0)
      PcStartTx(Lng, FALSE, 0);
    else
      MBStartTx(Lng, FALSE);
    Ok = 1;
  }
  return Ok;
}

int GetMBHoldingRegIndex(unsigned int RegAdr)
{
  int Idx;

  if((RegAdr >= MBSTART_HOLDINGREGS1) AND(RegAdr <= MBEND_HOLDINGREGS1))
  { // public adresseområde 100..118
    Idx = (RegAdr - MBSTART_HOLDINGREGS1) + MBSTART_HOLDINGIDX1; // index 0..18
  }
  else if((RegAdr >= MBSTART_HOLDINGREGS2) AND(RegAdr <= MBEND_HOLDINGREGS2))
  { // public adresseområde 200..217
    Idx = (RegAdr - MBSTART_HOLDINGREGS2) + MBSTART_HOLDINGIDX2; // index 19..36
  }
  else if((RegAdr >= MBSTART_HOLDINGREGS3) AND(RegAdr <= MBEND_HOLDINGREGS3))
  { // public adresseområde 300..312
    Idx = (RegAdr - MBSTART_HOLDINGREGS3) + MBSTART_HOLDINGIDX3; // index 37..49
  }
  else if((RegAdr >= MBSTART_HOLDINGREGS4) AND(RegAdr <= MBEND_HOLDINGREGS4))
  { // public adresseområde 400..431
    Idx = (RegAdr - MBSTART_HOLDINGREGS4) + MBSTART_HOLDINGIDX4; // index 50..81
  }
  else if((RegAdr >= MBSTART_SYSTEMREGS) AND(RegAdr <= MBEND_SYSTEMREGS))
  { // public adresseområde 40000..40800
    Idx = (RegAdr - MBSTART_SYSTEMREGS) + MBSTART_SYSTEMIDX; // index 82..401
  }
  else if((RegAdr >= MBSTART_HOLDINGREGS5) AND(RegAdr <= MBEND_HOLDINGREGS5))
  { // public adresseområde 500..759
    Idx = (RegAdr - MBSTART_HOLDINGREGS5) + MBSTART_HOLDINGIDX5; // index 412..671
  }
  else if ( ( RegAdr >= MBSTART_HOLDINGREGS_AL_KEMISKAB ) AND ( RegAdr < ( MBSTART_HOLDINGREGS_AL_KEMISKAB + Antal_MBCombiTypeAl_KS ) ) )  // 800..809
  {
    Idx = RegAdr - MBSTART_HOLDINGREGS_AL_KEMISKAB + MBSTART_HOLDINGIDX4 + 1; // +1, da data starter i modbus reg 401
  }
  else if ( ( RegAdr >= MBSTART_HOLDINGREGS_AL_SUGEBOKS ) AND ( RegAdr < ( MBSTART_HOLDINGREGS_AL_SUGEBOKS + Antal_MBCombiTypeAl_SB ) ) )  // 810..819
  {
    Idx = RegAdr - MBSTART_HOLDINGREGS_AL_SUGEBOKS + MBSTART_HOLDINGIDX4 + Antal_MBCombiTypeAl_KS + 1; // +1, da data starter i modbus reg 401
  }
  else if ( ( RegAdr >= MBSTART_HOLDINGREGS_AL_ANDET ) AND ( RegAdr < ( MBSTART_HOLDINGREGS_AL_ANDET + Antal_MBCombiTypeAl_AN ) ) ) // 820..829
  {
    Idx = RegAdr - MBSTART_HOLDINGREGS_AL_ANDET + MBSTART_HOLDINGIDX4 + Antal_MBCombiTypeAl_KS + Antal_MBCombiTypeAl_SB + 1; // +1, da data starter i modbus reg 401
  }
  else if ( ( RegAdr >= MBSTART_HOLDINGREGS_AL_PSUG ) AND ( RegAdr <= MBEND_HOLDINGREGS8 ) ) // 830..859
  {
    Idx = RegAdr - MBSTART_HOLDINGREGS_AL_PSUG + MBSTART_HOLDINGIDX4 + Antal_MBCombiTypeAl_KS + Antal_MBCombiTypeAl_SB + Antal_MBCombiTypeAl_AN + 1; // +1, da data starter i modbus reg 401
  }
  else if ( ( RegAdr >= MBSTART_HOLDINGREGS_A1 ) AND ( RegAdr < ( MBSTART_HOLDINGREGS_A1 + UnitStatus[ A1SPStatus ].ObjectNbr ) ) )
  { // A1 Rumsug
    Idx = RegAdr - MBSTART_HOLDINGREGS_A1 + MBSTART_HOLDINGIDX5 + UnitStatus[ A1SPStatus ].StartIdx;
  }
  else if ( ( RegAdr >= MBSTART_HOLDINGREGS_A2 ) AND ( RegAdr < ( MBSTART_HOLDINGREGS_A2 + UnitStatus[ A2SPStatus ].ObjectNbr ) ) )
  { // A2 Trykstyret spjæl
    Idx = RegAdr - MBSTART_HOLDINGREGS_A2 + MBSTART_HOLDINGIDX5 + UnitStatus[ A2SPStatus ].StartIdx;
  }
  else if ( ( RegAdr >= MBSTART_HOLDINGREGS_A3 ) AND ( RegAdr < ( MBSTART_HOLDINGREGS_A3 + UnitStatus[ A3SPStatus ].ObjectNbr ) ) )
  { // A3 Indblæsning
    Idx = RegAdr - MBSTART_HOLDINGREGS_A3 + MBSTART_HOLDINGIDX5 + UnitStatus[ A3SPStatus ].StartIdx;
  }
  else if ( ( RegAdr >= MBSTART_HOLDINGREGS_A4 ) AND ( RegAdr < ( MBSTART_HOLDINGREGS_A4 + UnitStatus[ A4SPStatus ].ObjectNbr ) ) )
  { // A4 Stinkskabsspjæld
    Idx = RegAdr - MBSTART_HOLDINGREGS_A4 + MBSTART_HOLDINGIDX5 + UnitStatus[ A4SPStatus ].StartIdx;
  }
  else if ( ( RegAdr >= MBSTART_HOLDINGREGS_PSUG ) AND ( RegAdr < ( MBSTART_HOLDINGREGS_PSUG + UnitStatus[ PSStatus ].ObjectNbr - ( AntalLafMotor * ObjNbrPrSP ) ) ) )
  { // P-sug/kemisug (LV952 panel)
    Idx = RegAdr - MBSTART_HOLDINGREGS_PSUG + MBSTART_HOLDINGIDX5 + UnitStatus[ PSStatus ].StartIdx + ( AntalLafMotor * ObjNbrPrSP );
  }
  else if ( ( RegAdr >= MBSTART_HOLDINGREGS_LAF ) AND ( RegAdr < ( MBSTART_HOLDINGREGS_LAF + ( AntalLafMotor * ObjNbrPrSP ) ) ) )
  { // LAF
    Idx = RegAdr - MBSTART_HOLDINGREGS_LAF + MBSTART_HOLDINGIDX5 + UnitStatus[ PSStatus ].StartIdx;
  }
  else if ( ( RegAdr >= MBSTART_HOLDINGREGS_SSK ) AND ( RegAdr < ( MBSTART_HOLDINGREGS_SSK + UnitStatus[ SSKStatus ].ObjectNbr ) ) )
  { // Stinkskabsværdier
    Idx = RegAdr - MBSTART_HOLDINGREGS_SSK + MBSTART_HOLDINGIDX5 + UnitStatus[ SSKStatus ].StartIdx;
  }
  else Idx = -1;

  return Idx;
}

/*---------------------------------------------------
Svar på 'Read holding registers'
NB! max antal registre: 50 (MODBUS standard: 125)
---------------------------------------------------*/
char MBReadHoldingRegs(unsigned int StartAdr, unsigned int Number, char Ch)
{
  int Offset;
  unsigned int Idx;
  int Lng;
  char Ok = 0;
  int MBFirstReg, MBLastReg;

  if((TxRdy AND(Ch == 0)) OR(MBTxRdy AND(Ch == 1)))
  {
    MBFirstReg = GetMBHoldingRegIndex(StartAdr); // oversætter public adresse til intern index
    MBLastReg = GetMBHoldingRegIndex(StartAdr + Number - 1);

    if((Number < 1) OR(Number > (MBEND_HRREAD - MBSTART_HRREAD)) OR(Number > 50))
    { // illegal antal registre
      ExCode = 3;
    }
    else if( ( MBFirstReg < MBSTART_HRREAD) OR ( MBLastReg >= MBEND_HRREAD ) )
    { // registeradr. undenfor område
      ExCode = 2;
    }

    if(Number > 50)
      Number = 50; // just in case !!

    ComBuf[Ch].MBReadRegsRsp.DstAdr = System.Setup.Reg.RS485AdrMB;
    if(ExCode == 0)
      //if (TRUE)
    { // ingen fejl i master-telegram

      Offset = MBFirstReg;
      for (Idx = 0; Idx < Number; Idx++)
        ComBuf[Ch].MBReadRegsRsp.Registers[Idx] = SwapI(MBHoldingRegs.HoldingRegsTabI[Idx + Offset]);

      Lng = (Number * 2) + 5;
      ComBuf[Ch].MBReadRegsRsp.FuncCode = FC_READ_HOLDING_REGS;
      ComBuf[Ch].MBReadRegsRsp.ByteCnt = Number * 2;
      ComBuf[Ch].MBReadRegsRsp.Registers[Number] = CRC16((unsigned char*) &(ComBuf[Ch]), Lng - 2);
    }
    else
    { // fejl i master-telegram
      ComBuf[Ch].MBSendErrorCode.ErrorCode = FC_READ_HOLDING_REGS BITOR 0x80;
      ComBuf[Ch].MBSendErrorCode.ExcCode = ExCode;
      ComBuf[Ch].MBSendErrorCode.CRC = CRC16((unsigned char*) &(ComBuf[Ch]), 3);
      Lng = 5;
      ExCode = 0;
    }

    if(Ch == 0)
      PcStartTx(Lng, FALSE, 0);
    else
      MBStartTx(Lng, FALSE);
    Ok = 1;
  }
  return Ok;
}

/*-----------------------------------------------------------------------------------------------------------------------------------------
Svar på 'Write holding register (06)'

 Kun register 105 (idx 5), 114 (idx 14), 115 (idx 15), 209 (idx 28), 212 (idx 31), 216 (idx 35), 303 (idx 40), 305 (idx 42) og 313 (idx 50) kan skrives.
            + reg. 500 (idx 412) ... reg. 759 (Idx 671).
 Skrivning med til reg. 303 (idx 40) medfører også
 skrivning til 'MBRumPIRAktiveret'.
-------------------------------------------------------------------------------------------------------------------------------------------*/
char MBWriteHoldingReg(unsigned int RegisterAdr, unsigned int RegisterValue, char Ch)
{
  int Offset;
  unsigned int Idx;
  int Lng;
  char Ok = 0;
  int MBFirstReg;

  if((TxRdy AND(Ch == 0)) OR(MBTxRdy AND(Ch == 1)))
  {
    MBFirstReg = GetMBHoldingRegIndex(RegisterAdr);

    if(RegisterValue > 0xfffe)
    { // ilegal dataværdi
      ExCode = 3;
    }
    else if((MBFirstReg == 14) AND(((signed int) RegisterValue < -1000) OR((signed int) RegisterValue > 1000)))
    {
      ExCode = 3; // illegal offsetværdi
    }
    else if((MBFirstReg != 5) AND(MBFirstReg != 14) AND(MBFirstReg != 15) AND
             ((MBFirstReg == 23) AND (abs(System.Setup.Reg.Rum1TrykSetp) < 10000)) AND
             ( MBFirstReg != 28 ) AND (MBFirstReg != 31) AND (MBFirstReg != 35) AND (MBFirstReg != 40) AND (MBFirstReg != 42) AND (MBFirstReg != 50) AND
             ((MBFirstReg < 412) OR (MBFirstReg > 671)))
    { // registeradr. undenfor område
      ExCode = 2;
    }

    ComBuf[Ch].MBWriteReg.DstAdr = System.Setup.Reg.RS485AdrMB;
    if(ExCode == 0)
      //if (TRUE)
    { // ingen fejl i master-telegram            
      if(MBFirstReg == 40)
      {
        if(RegisterValue != 0) MBRumPirAktiveret = 1;
        else MBRumPirAktiveret = 0;
      }
      if(MBFirstReg == 14)
        InitTimer(TIMER_A3_MBTIMEOUT, MB_OFFSETTIMEOUT);
      if(MBFirstReg == 23)
      {
        InitTimer(TIMER_MB_SETPUNKT_TIMEOUT, MB_SETPUNKT_TIMEOUT);
        bTrykSetpunktReceivedFromModBus = TRUE;
      }
      if(MBFirstReg == 42)
      {
        for (Idx = 0; Idx < 10; Idx++)
          MBHoldingRegs.HoldingRegs.Spare5[Idx] = 0; // slet 5 registersæt for opsamling af comm. fejl
        ComErrorIdx = 0;
      }

      Offset = MBFirstReg;
      MBHoldingRegs.HoldingRegsTabI[Offset] = RegisterValue;

      Lng = 8;
      ComBuf[Ch].MBWriteReg.FuncCode = FC_WRITE_HOLDING_REG;
      ComBuf[Ch].MBWriteReg.RegisterAdr = SwapI(RegisterAdr);
      ComBuf[Ch].MBWriteReg.RegisterValue = SwapI(RegisterValue);
      ComBuf[Ch].MBWriteReg.CRC = CRC16((unsigned char*) &(ComBuf[Ch]), Lng - 2);
    }
    else
    { // fejl i master-telegram
      ComBuf[Ch].MBSendErrorCode.ErrorCode = FC_WRITE_HOLDING_REG BITOR 0x80;
      ComBuf[Ch].MBSendErrorCode.ExcCode = ExCode;
      ComBuf[Ch].MBSendErrorCode.CRC = CRC16((unsigned char*) &(ComBuf[Ch]), 3);
      Lng = 5;
      ExCode = 0;
    }

    if(Ch == 0)
      PcStartTx(Lng, FALSE, 0);
    else
      MBStartTx(Lng, FALSE);

    Ok = 1;
  }
  return Ok;
}

/*--------------------------------------------------------------------------------------------------------------------------------------------
Svar på 'Write Multible holding registers (16)'
 NB! kun 1 register kan skrives ad gangen !
 Kun register 105 (idx 5), 114 (idx 14), 115 (idx 15), 209 (idx 28), 212 (idx 31), 216 (idx 35), 303 (idx 40) og 305 (idx 42) og 313 (idx 50) kan skrives.
 Skrivning til reg. 303 medfører også
 skrivning til 'MBRumPIRAktiveret'.
---------------------------------------------------------------------------------------------------------------------------------------------*/
char MBWriteMltHoldingRegs(unsigned int StartAdr, unsigned int Number, char Ch)
{
  int Offset;
  unsigned int Idx;
  int Lng;
  char Ok = 0;
  int MBFirstReg;


  if((TxRdy AND(Ch == 0)) OR(MBTxRdy AND(Ch == 1)))
  {
    MBFirstReg = GetMBHoldingRegIndex(StartAdr);

    if ( (Number < 1) OR (Number > (1 /*MBEND_HRWRITE-MBSTART_HRWRITE*/) ) OR(ComBuf[Ch].MBWriteMltRegs.ByteCnt = !(Number * 2)))
    { // illegal antal registre
      ExCode = 3;
    }
    else if((MBFirstReg == 14) AND((SwapI(ComBuf[Ch].MBWriteMltRegs.Value[0]) < -1000) OR(SwapI(ComBuf[Ch].MBWriteMltRegs.Value[0]) > 1000)))
    {
      ExCode = 4; // illegal offsetværdi
    }
    else if((MBFirstReg != 5) AND(MBFirstReg != 14) AND(MBFirstReg != 15) AND(MBFirstReg != 28) AND(MBFirstReg != 31) AND(MBFirstReg != 35) AND(MBFirstReg != 40) AND(MBFirstReg != 42) AND(MBFirstReg != 50)/*(MBFirstReg < MBSTART_HRWRITE) OR (MBLastReg >= MBEND_HRWRITE)*/)
    { // registeradr. undenfor område
      ExCode = 2;
    }

    ComBuf[Ch].MBWriteMltRegs.DstAdr = System.Setup.Reg.RS485AdrMB;
    if(ExCode == 0)
      //if (TRUE)
    { // ingen fejl i master-telegram
      if(MBFirstReg == 40)
      {
        if(SwapI(ComBuf[Ch].MBWriteMltRegs.Value[0] != 0))
          MBRumPirAktiveret = 1;
        else MBRumPirAktiveret = 0;
      }
      if(MBFirstReg == 42)
        for (Idx = 0; Idx < 10; Idx++)
          MBHoldingRegs.HoldingRegs.Spare5[Idx] = 0; // slet 5 registersætfor opsamling af comm. fejl

      Offset = MBFirstReg;
      for (Idx = 0; Idx < Number; Idx++)
        MBHoldingRegs.HoldingRegsTabI[Idx + Offset] = SwapI(ComBuf[Ch].MBWriteMltRegs.Value[Idx]);

      Lng = 8;
      ComBuf[Ch].MBWriteMltRegsRsp.FuncCode = 16;
      ComBuf[Ch].MBWriteMltRegsRsp.StartAdr = SwapI(StartAdr);
      ComBuf[Ch].MBWriteMltRegsRsp.Number = SwapI(Number);
      ComBuf[Ch].MBWriteMltRegsRsp.CRC = CRC16((unsigned char*) &(ComBuf[Ch]), Lng - 2);
    }
    else
    { // fejl i master-telegram
      ComBuf[Ch].MBSendErrorCode.ErrorCode = 16 BITOR 0x80;
      ComBuf[Ch].MBSendErrorCode.ExcCode = ExCode;
      ComBuf[Ch].MBSendErrorCode.CRC = CRC16((unsigned char*) &(ComBuf[Ch]), 3);
      Lng = 5;
      ExCode = 0;
    }

    if(Ch == 0)
      PcStartTx(Lng, FALSE, 0);
    else
      MBStartTx(Lng, FALSE);

    Ok = 1;
  }
  return Ok;
}

/*-----------------------------------------------------------
Verifikation af telegram modtaget fra master / klient:

Hvis adresse ikke er ok returneres umiddelbart (Ok = 0),
- ellers checkes resten af telegrammet.
-----------------------------------------------------------*/

char MBDataOk(char Ch)
{
  char Ok = 1;

  TrigWatchDog();
  ExCode = 0;

  if((ComBuf[Ch].MBReadRegs.DstAdr == System.Setup.Reg.RS485AdrMB) AND
    ((((ComBuf[Ch].MBReadRegs.FuncCode == 3) OR(ComBuf[Ch].MBReadRegs.FuncCode == 6)) AND(ComBuf[Ch].MBReadRegs.CRC == CRC16((unsigned char*) &(ComBuf[Ch]), 6))) OR
     ((ComBuf[Ch].MBWriteMltRegs.FuncCode == 16) AND(ComBuf[Ch].MBWriteMltRegs.Value[SwapI(ComBuf[Ch].MBWriteMltRegs.Number)] == CRC16((unsigned char*) &(ComBuf[Ch]), ComBuf[Ch].MBWriteMltRegs.ByteCnt + 7)))))
  {
    //if (Ch == 0)
    //    ModbusModeDetekt = 1;
    if((ComBuf[Ch].MBReadRegs.FuncCode != 3) AND(ComBuf[Ch].MBReadRegs.FuncCode != 6) AND(ComBuf[Ch].MBReadRegs.FuncCode != 16))
    { // functionscode ikke understøttet
      ExCode = 1;
    }
  }
  else Ok = 0;

  if(!Ok)
  {
    //if (!ModbusModeDetekt AND (Ch == 0) )
    //    ModbusMode = 0;
    if(Ch == 0)
      PcStartRx(0);
    else
      MBStartRx();
  }

  return Ok;
}

/*------------------------------------------------
 Opdatering af MB regs. (212 og 303)
 der er afhændige af Multistate (MB reg 313).
 -------------------------------------------------*/
#define TAVS_ALARM  0   // lyd slukkes/ikke drift (reg. 114=5)
#define PIR_AKTIV   1   // PIR aktiveret ( person tilstede )

void MultistateUpdate(void)
{
  switch (MBHoldingRegs.HoldingRegs.CTSMultiState) // MB313
  {
    case MULTISTATE_OFF:
      break;
    case MULTISTATE_STOP:
      MBHoldingRegs.HoldingRegs.TavsAlarmLab = TAVS_ALARM; // MB212
      MBHoldingRegs.HoldingRegs.PirLab = PIR_AKTIV; // MB303
      MBRumPirAktiveret = MBHoldingRegs.HoldingRegs.PirLab;
      break;
    case MULTISTATE_OPSTART:
      MBHoldingRegs.HoldingRegs.TavsAlarmLab = TAVS_ALARM;
      MBHoldingRegs.HoldingRegs.PirLab = PIR_AKTIV;
      MBRumPirAktiveret = MBHoldingRegs.HoldingRegs.PirLab;
      break;
    case MULTISTATE_DRIFT_PIRPASSIV:
      MBHoldingRegs.HoldingRegs.TavsAlarmLab = !TAVS_ALARM;
      MBHoldingRegs.HoldingRegs.PirLab = !PIR_AKTIV;
      MBRumPirAktiveret = MBHoldingRegs.HoldingRegs.PirLab;
      break;
    case MULTISTATE_DRIFT_PIRAKTIV:
      MBHoldingRegs.HoldingRegs.TavsAlarmLab = !TAVS_ALARM;
      MBHoldingRegs.HoldingRegs.PirLab = PIR_AKTIV;
      MBRumPirAktiveret = MBHoldingRegs.HoldingRegs.PirLab;
      break;
    case MULTISTATE_UTS_VENTSVIGT:
      MBHoldingRegs.HoldingRegs.TavsAlarmLab = !TAVS_ALARM;
      MBHoldingRegs.HoldingRegs.PirLab = PIR_AKTIV;
      MBRumPirAktiveret = MBHoldingRegs.HoldingRegs.PirLab;
      break;
    default:;
  }
}

/*------------------------------------------------
Fortolkning af data modtaget fra MB master
--------------------------------------------------*/
char MBDataDecode(char Ch)
{
  char Ok = 0;

  InitTimer(TIMER_UTIL, 20);
  TrigWatchDog();
  while (!Timeout(TIMER_UTIL)); /* afvent modtager (master) klar */

  if(ExCode == 0)
  {
    switch (ComBuf[Ch].MBReadRegs.FuncCode)
    {
      case 3: /* telegram: read holding registers */
        Ok = MBReadHoldingRegs(SwapI(ComBuf[Ch].MBReadRegs.StartAdr), SwapI(ComBuf[Ch].MBReadRegs.Number), Ch);
        break;
      case 6: /* telegram: write holding register */
        Ok = MBWriteHoldingReg(SwapI(ComBuf[Ch].MBWriteReg.RegisterAdr), SwapI(ComBuf[Ch].MBWriteReg.RegisterValue), Ch);
        MultistateUpdate();
        break;
      case 16: /* telegram: read holding registers */
        Ok = MBWriteMltHoldingRegs(SwapI(ComBuf[Ch].MBReadRegs.StartAdr), SwapI(ComBuf[Ch].MBReadRegs.Number), Ch);
        MultistateUpdate();
        break;

      default:;
    }
  }
  else Ok = MBSendErrorCode(ComBuf[Ch].MBReadRegs.FuncCode, ExCode, Ch);

  if(Ch == 0)
  {
    InitTimer(TIMER_UTIL, 2000);
    while (!TRMT1 AND !Timeout(TIMER_UTIL))
      TrigWatchDog();
    if(!TxRdy OR !TRMT1)
    {
      Ok = 0; /* fejl i transmission til PC */
    }
    PcStartRx(0);
  }
  else
  { // Ch 2
    InitTimer(TIMER_UTIL, 2000);
    while (!TRMT2 AND !Timeout(TIMER_UTIL))
      TrigWatchDog();
    if(!MBTxRdy OR !TRMT2)
    {
      Ok = 0; /* fejl i transmission til PC */
    }
    MBStartRx();
  }

  return Ok;
}



/*-------------------------------------------
 Check om MODBUS master er online:
--------------------------------------------*/
#define CHECK_ONLY  1
#define UPDATE      0

char MBOnline(char CheckOnly)
{
  if(MBRxRdy)
  {
    if(!CheckOnly) MBRxRdy = 0;
    return TRUE;
  }
  else return FALSE;
}


/*-------------------------------------------
 Check om PC eller slave er online:
--------------------------------------------*/
#define CHECK_ONLY  1
#define UPDATE      0

char PcOnline(char CheckOnly)
{
  if(RxRdy)
  {
    if(!CheckOnly) RxRdy = 0;
    return TRUE;
  }
  else return FALSE;
}

char PcCom2Online(char CheckOnly)
{
  if(MBRxRdy)
  {
    if(!CheckOnly) MBRxRdy = 0;
    return TRUE;
  }
  else return FALSE;
}

/*---------------------------------------------
 * 
 * Funktioner til kommunikation mellem stikskabstyring og motorstyring
 * 
-----------------------------------------------*/

/*
 * Funktion som spørger efter et register i en motorstyring tilsluttet et stinkskab
 */
char GatewayReq( char CommandNo )
{
  PcLngType Lng;
  char ReturnCommand;
  char Ok = 0;

  if ( MBTxRdy )
  {
    TrigWatchDog();
    
    switch ( CommandNo )
    {
    case TX_MSGDATA_EXT:
    case RX_SET_MIN_AIN:
    case RX_SET_MAX_AIN:
        Lng = sizeof( PcRcvCommandType );
      break;
    case TX_IREG:
        ComBuf[ 1 ].PcRcvIReg.RegNo = ComBuf[0].PcRcvIReg.RegNo;
        Lng = sizeof( PcRcvIRegType );
        break;
      case RX_IREG:
        ComBuf[ 1 ].PcRcvIReg.RegNo = ComBuf[ 0 ].PcRcvIReg.RegNo;
        ComBuf[ 1 ].PcRcvIReg.RegData = ComBuf[ 0 ].PcRcvIReg.RegData;
        Lng = sizeof ( PcRcvIRegType );
        break;
      default:
        Ok = 0;
        break;
    }

    LoadHeader( ComBuf[ 0 ].PcHeader.Cmd, Lng, 130, 1 );
    PcStartTx( Lng, TRUE, 1 );
    Ok = 1;

    InitTimer( TIMER_UTIL, 2000 );
    while ( !TRMT2 AND !Timeout( TIMER_UTIL ) )
      TrigWatchDog();
    if ( !MBTxRdy OR !TRMT2 )
      Ok = 0;

    InitTimer( TIMER_UTIL, 2 );
    while ( !Timeout( TIMER_UTIL ) )
      TrigWatchDog();
    PcStartRx( 1 );

    InitTimer( TIMER_UTIL, 2000 );
    while ( ( PcCom2Online( UPDATE ) == 0 ) AND !Timeout( TIMER_UTIL ) )
      TrigWatchDog();

    switch ( CommandNo )
      {
      case TX_MSGDATA_EXT:
        ComBuf[0].PcRcvMsgDataExt.MsgData.Ain[0] = 0x55;
        ComBuf[0].PcRcvMsgDataExt.MsgData.Ain[1] = 0x22;
        ComBuf[0].PcRcvMsgDataExt = ComBuf[1].PcRcvMsgDataExt;
        ReturnCommand = RX_MSGDATA_EXT;
        Lng = sizeof ( PcRcvMsgDataExtType);
        break;

      case TX_IREG:
        ComBuf[ 0 ].PcRcvIReg.RegData = ComBuf[ 1 ].PcRcvIReg.RegData;
        ReturnCommand = RX_IREG;
        Lng = sizeof( PcRcvIRegType );
        break;
    case RX_SET_MIN_AIN:
    case RX_SET_MAX_AIN:
    case RX_IREG:
        ComBuf[ 0 ].PcRcvAck.Status = ComBuf[ 1 ].PcRcvAck.Status;
        ReturnCommand = RX_ACK;
        Lng = sizeof( PcRcvAckType );
        break;
      default:
        Ok = 0;
        break;
    }

    if ( TxRdy AND !Timeout( TIMER_UTIL ) )
    {
      LoadLVHeader( ReturnCommand, Lng, PC_ADR, 0 );
      PcStartTx( Lng, TRUE, 0 );
      Ok = 1;
    }
    else
    {
      Ok = 0;
    }
    
  }

  return Ok;
}

/*------------------------------------------------------------------------
Sender streng af ASCII char. via UART. Strengen er termineret af \0. 
-------------------------------------------------------------------------*/
void TransmitString(char Data[])
{
  char Index;

  if(TxRdy)
  {
    Index = 0;
    while (Data[Index] != 0)
    {
      ComBuf[0].IntCom[Index] = Data[Index];
      Index++;
    }
    PcStartTx(Index, FALSE, 0);
  }
  InitTimer(TIMER_UTIL, 80);
  while (!Timeout(TIMER_UTIL))
    TrigWatchDog();
}



/*------------------------------------------------------------------------
Sender en integer (incl. fortegn) som ASCII char. via UART.
              Format:        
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

void TransmitInt(int Data, char DpPos, char LF)
{
  signed char Index;
  char Buffer[BUF_LNG];


  /* Inds?t fortegn:
  ---------------------*/
  if(Data < 0)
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
  if(DpPos != 0)
  {
    for (Index = BUF_MSD; Index < (BUF_LSD - DpPos); Index++)
      Buffer[Index] = Buffer[Index + 1];
    Buffer[Index] = ',';
  }


  /* Indsæt CR, LF og afslutning:
  ----------------------------------*/
  if(LF)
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
  if(LeadingZeroBlank)
  {
    for (Index = BUF_MSD; Index < BUF_LSD; Index++)
    {
      if((Buffer[Index] == 0x30) AND(Buffer[Index + 1] != ','))
        Buffer[Index] = ASCII_SP;
      else break;
    }
  }

  TransmitString(Buffer);
}




/********************************************
Slut funktioner mv. for seriel kommunikation.
 *********************************************/



/*************************************************
Start digitale (incl. relæer) I/O funktioner.
 *************************************************/

//unsigned char BitTabel[12] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0, 0, 0, 0};


#define PORtD   0
#define PORtE   1

typedef struct
{
  char PORt;
  char IOBit;
} OutBitType;

const OutBitType OutBit[16] ={
  0, 0x01, // output # 1 (pORtD, bit 1)
  0, 0x02,
  0, 0x04,
  0, 0x08,
  0, 0x10,
  0, 0x20,
  0, 0x40,
  0, 0x80,

  1, 0x01, // output # 9 (pORtE, bit 1)
  1, 0x02,
  1, 0x04,
  1, 0x08,
  1, 0x10,
  1, 0x20,
  1, 0x40,
  1, 0x80
};


void SetDout(char Ch, char On);

void SetDout(char Ch, char On)
{

  static unsigned char StatusD = 0;
  static unsigned char StatusE = 0;

  if(On)
  {
    if(OutBit[Ch].PORt == PORtD)
    {
      TRISD &= ~(OutBit[Ch].IOBit); // bit = output
      StatusD |= OutBit[Ch].IOBit; // set output
      PORTD = StatusD;
    }
    else // pORt E
    {
      TRISE &= ~(OutBit[Ch].IOBit); // bit = output
      StatusE |= OutBit[Ch].IOBit; // set output
      PORTE = StatusE;
    }
  }
  else // off
  {
    if(OutBit[Ch].PORt == PORtD)
    {
      TRISD &= ~(OutBit[Ch].IOBit); // bit = output
      StatusD &= ~(OutBit[Ch].IOBit); // clear output
      PORTD = StatusD;
    }
    else // pORt E
    {
      TRISE &= ~(OutBit[Ch].IOBit); // bit = output
      StatusE &= ~(OutBit[Ch].IOBit); // clear output
      PORTE = StatusE;
    }
  }
}


char GetDin(char Ch);

char GetDin(char Ch)
{
  unsigned char Port;

  if(OutBit[Ch].PORt == PORtD)
  {
    TRISD |= OutBit[Ch].IOBit; // bit = input
    //InitTimer(TIMER_UTIL, 2);
    //while (!Timeout(TIMER_UTIL))
    //     TrigWatchDog();
    Port = PORTD;
  }
  else // pORt E
  {
    TRISE |= OutBit[Ch].IOBit; // bit = input
    //InitTimer(TIMER_UTIL, 2);
    //while (!Timeout(TIMER_UTIL))
    //     TrigWatchDog();
    if(System.Setup.Reg.DioX2Active)
      Port = PORTE;
    else
      Port = 0;
  }

  if((Port & OutBit[Ch].IOBit) != 0)
    return 1;
  else
    return 0; // læs bit
}


void SetRelOut(char RelNo, char On);

void SetRelOut(char RelNo, char On)
{
#define REL1  0   // 230VAC relæ
#define REL2  1   // 24VAC relæ
#define REL3  2   // DIO1 relæ
#define REL4  3   // DIO2 relæ

  switch (RelNo)
  {
    case 0:
      RC0 = On;
      break;
    case 1:
      RA7 = On;
      break;
    case 2:
      RB1 = On;
      break;
    case 3:
      RB0 = On;
      break;
    default:
      break;
  }
}


SetAnyRelOut(char RelFunc, char On)
{
  char ActivateLightRelay;

  ActivateLightRelay = 0;

  if( ( System.Setup.Reg.DriftRel % 10 ) == RelFunc )
  {
    // Test for inverteret aktivering
    if ( System.Setup.Reg.DriftRel < 10 )
    {
      SetRelOut( REL_DRIFT, On );
    }
    else
    {
      SetRelOut( REL_DRIFT, !On );
    }
    
    if ( ( System.Setup.Reg.Relay1Follow % 10 ) == REL1_REL2MODE )
    {
      ActivateLightRelay = 1;
    }
  }

  if( ( System.Setup.Reg.X1RelMode % 10 ) == RelFunc )
  {
    // Test for inverteret aktivering
    if ( System.Setup.Reg.X1RelMode < 10 )
    {
      SetRelOut( REL_X1, On );
    }
    else
    {
      SetRelOut( REL_X1, !On );
    }
    
    if ( ( System.Setup.Reg.Relay1Follow % 10 ) == REL1_X1MODE )
    {
      ActivateLightRelay = 1;
    }
  }
  
  if( ( System.Setup.Reg.X2RelMode % 10 ) == RelFunc )
  {
    // Test for inverteret aktivering
    if ( System.Setup.Reg.X2RelMode < 10 )
    {
      SetRelOut( REL_X2, On );
    }
    else
    {
      SetRelOut( REL_X2, !On );
    }
    
    if ( ( System.Setup.Reg.Relay1Follow % 10 ) == REL1_X2MODE )
    {
      ActivateLightRelay = 1;
    }
  }
  
/*  if(System.Setup.Reg.DriftRel == RelFunc)
  {
    No = REL_DRIFT;
    State = On;
    if ( System.Setup.Reg.Relay1Follow == REL1_REL2MODE )
    {
      ActivateLightRelay = 1;
    }
  }
  else if(System.Setup.Reg.DriftRel == (RelFunc + 10))
  {
    No = REL_DRIFT;
    State = !On;
    if ( System.Setup.Reg.Relay1Follow == REL1_REL2MODE )
    {
      ActivateLightRelay = 1;
    }
  }
  else if(System.Setup.Reg.X1RelMode == RelFunc)
  {
    No = REL_X1;
    State = On;
    if ( System.Setup.Reg.Relay1Follow == REL1_X1MODE )
    {
      ActivateLightRelay = 1;
    }
  }
  else if(System.Setup.Reg.X1RelMode == (RelFunc + 10))
  {
    No = REL_X1;
    State = !On;
    if ( System.Setup.Reg.Relay1Follow == REL1_X1MODE )
    {
      ActivateLightRelay = 1;
    }
  }
  else if(System.Setup.Reg.X2RelMode == RelFunc)
  {
    No = REL_X2;
    State = On;
    if ( System.Setup.Reg.Relay1Follow == REL1_X2MODE )
    {
      ActivateLightRelay = 1;
    }
  }
  else if(System.Setup.Reg.X2RelMode == (RelFunc + 10))
  {
    No = REL_X2;
    State = !On;
    if ( System.Setup.Reg.Relay1Follow == REL1_X2MODE )
    {
      ActivateLightRelay = 1;
    }
  }
  if( ( No > 0 ) AND ( No <= 3 ) )
    SetRelOut(No, State);
  */
  
  // Activate light relay with other relay activation
  if ( ActivateLightRelay == 1 )
  {
    if ( System.Setup.Reg.Relay1Follow < 10 )
      SetRelOut( REL_LYS, On );
    else
      SetRelOut( REL_LYS, !On );
  }

}


/*************************************************
Slut digitale (incl. relæer) I/O funktioner.
 *************************************************/

void AddOffset(char No)
{
  int OffsetScale;
  int OffsetMask = 0x0001;

  if(No > 14)
    No = 14;
  OffsetMask = OffsetMask << No;

  switch (No)
  {
    case 0:
      OffsetScale = System.Setup.Reg.OffsetScale1;
      break;
    case 1:
      OffsetScale = System.Setup.Reg.OffsetScale2;
      break;
    case 2:
      OffsetScale = System.Setup.Reg.OffsetScale3;
      break;
    case 3:
      OffsetScale = System.Setup.Reg.OffsetScale4;
      break;
    case 4:
      OffsetScale = System.Setup.Reg.OffsetScale5;
      break;
    case 5:
      OffsetScale = System.Setup.Reg.OffsetScale6;
      break;
    case 6:
      OffsetScale = System.Setup.Reg.OffsetScale7;
      break;
    case 7:
      OffsetScale = System.Setup.Reg.OffsetScale8;
      break;
    case 13:
      OffsetScale = System.Setup.Reg.OffsetScalePir; // PIR offset (nr. 14) bestemt af reg. 131
      break;

    default:
      OffsetScale = System.Setup.Reg.OffsetScale8; // offset nr. 8..13 får ens størrelse, bestemt af reg. 66
  }

  if(System.Setup.Reg.OffsetA1Enable BITAND OffsetMask)
    OffsetA1 += (int) (((long) System.Setup.Reg.OffsetA1 * OffsetScale) / OFFSET_SCALE);
  if(System.Setup.Reg.OffsetA2Enable BITAND OffsetMask)
    OffsetA2 += (int) (((long) System.Setup.Reg.OffsetA2 * OffsetScale) / OFFSET_SCALE);
  if(System.Setup.Reg.OffsetA3Enable BITAND OffsetMask)
  {
    MBOffsetRegA3[No] = (int) (((long) System.Setup.Reg.OffsetA3 * OffsetScale) / OFFSET_SCALE);
    OffsetA3 += MBOffsetRegA3[No];
    //PsugNoMotorAir += (MBOffsetRegA3[No] * (long)System.Setup.Reg.OffsetAirPrV) / 100;
    //PsugNoMotorAir += (No < (SerPsug949Nbr.rem-(SerPsug949Nbr.quot-1)+System.Setup.Reg.StartSerPanel))? 0 : (MBOffsetRegA3[No] * (long)System.Setup.Reg.OffsetAirPrV) / OFFSET_SCALE_AIR/*100*/;  
    PsugNoMotorAir += (No < (AntalLafMotor + System.Setup.Reg.StartSerPanel)) ? 0 : (MBOffsetRegA3[No] * (long) System.Setup.Reg.OffsetAirPrV) / OFFSET_SCALE_AIR/*100*/; // paneler uden tilhørende motor (type 1)
  }
  if(System.Setup.Reg.OffsetA4Enable BITAND OffsetMask)
    OffsetA4 += (int) (((long) System.Setup.Reg.OffsetA4 * OffsetScale) / OFFSET_SCALE);
}

void SubtOffset(char No)
{
  int OffsetScale;
  int OffsetMask = 0x0001;

  if(No > 14)
    No = 14;
  OffsetMask = OffsetMask << No;

  switch (No)
  {
    case 0:
      OffsetScale = System.Setup.Reg.OffsetScale1;
      break;
    case 1:
      OffsetScale = System.Setup.Reg.OffsetScale2;
      break;
    case 2:
      OffsetScale = System.Setup.Reg.OffsetScale3;
      break;
    case 3:
      OffsetScale = System.Setup.Reg.OffsetScale4;
      break;
    case 4:
      OffsetScale = System.Setup.Reg.OffsetScale5;
      break;
    case 5:
      OffsetScale = System.Setup.Reg.OffsetScale6;
      break;
    case 6:
      OffsetScale = System.Setup.Reg.OffsetScale7;
      break;
    case 7:
      OffsetScale = System.Setup.Reg.OffsetScale8;
      break;

    case 13:
      OffsetScale = System.Setup.Reg.OffsetScalePir; // PIR offset (nr. 14) bestemt af reg. 131
      break;
    default:
      OffsetScale = System.Setup.Reg.OffsetScale8; // offset nr. 8..49 (bortset fra nr. 14) får samme størrelse, bestemt af reg. 66
  }

  if(System.Setup.Reg.OffsetA1Enable BITAND OffsetMask)
    OffsetA1 -= (int) (((long) System.Setup.Reg.OffsetA1 * OffsetScale) / OFFSET_SCALE);
  if(System.Setup.Reg.OffsetA2Enable BITAND OffsetMask)
    OffsetA2 -= (int) (((long) System.Setup.Reg.OffsetA2 * OffsetScale) / OFFSET_SCALE);
  if(System.Setup.Reg.OffsetA4Enable BITAND OffsetMask)
    OffsetA4 -= (int) (((long) System.Setup.Reg.OffsetA4 * OffsetScale) / OFFSET_SCALE);

  if(System.Setup.Reg.OffsetA3Enable BITAND OffsetMask)
  {
    if(System.Setup.Reg.OffsetA1TilA3 AND(No > 0))
    {
      if(OffsetA1 < 0)
      {
        OffsetA1 = 0;
        OffsetA3 += (int) (((long) System.Setup.Reg.OffsetA3 * OffsetScale) / OFFSET_SCALE);
      }
    }
    else OffsetA3 -= (int) (((long) System.Setup.Reg.OffsetA3 * OffsetScale) / OFFSET_SCALE);
  }
}

void PsugAddOffset(char No)
{
  int OffsetScale;
  int OffsetMask = 0x0001;

  if(No > 7)
    No = 7;
  OffsetMask = OffsetMask << No;

  switch (No)
  {
    case 0:
      OffsetScale = System.Setup.Reg.PsugOffsetScale1;
      break;
    case 1:
      OffsetScale = System.Setup.Reg.PsugOffsetScale2;
      break;
    case 2:
      OffsetScale = System.Setup.Reg.PsugOffsetScale3;
      break;
    case 3:
      OffsetScale = System.Setup.Reg.PsugOffsetScale4;
      break;
    case 4:
      OffsetScale = System.Setup.Reg.PsugOffsetScale5;
      break;
    case 5:
      OffsetScale = System.Setup.Reg.PsugOffsetScale6;
      break;
    case 6:
      OffsetScale = System.Setup.Reg.PsugOffsetScale7;
      break;
    case 7:
      OffsetScale = System.Setup.Reg.PsugOffsetScale8;
      break;

    default:
      OffsetScale = System.Setup.Reg.PsugOffsetScale8; // offset nr. 8..49 får ens størrelse, bestemt af reg. 161
  }

  if(System.Setup.Reg.PsugOffsetA1Enable BITAND OffsetMask)
    OffsetA1 += (int) (((long) System.Setup.Reg.OffsetA1 * OffsetScale) / OFFSET_SCALE);
  if(System.Setup.Reg.PsugOffsetA2Enable BITAND OffsetMask)
    OffsetA2 += (int) (((long) System.Setup.Reg.OffsetA2 * OffsetScale) / OFFSET_SCALE);
  if(System.Setup.Reg.PsugOffsetA3Enable BITAND OffsetMask)
  {
    MBOffsetRegA3[No] = (int) (((long) System.Setup.Reg.OffsetA3 * OffsetScale) / OFFSET_SCALE);
    OffsetA3 += MBOffsetRegA3[No];
    //PsugNoMotorAir += ((SerPsug949Nbr.quot >= 1) AND (No < (SerPsug949Nbr.rem-(SerPsug949Nbr.quot-1)+System.Setup.Reg.StartSerPanel)))? 0 : (MBOffsetRegA3[No] * (long)System.Setup.Reg.OffsetAirPrV) / 100;  // paneler uden tilhørende motor
    //PsugNoMotorAir += (No < (SerPsug949Nbr.rem-(SerPsug949Nbr.quot-1)+System.Setup.Reg.StartSerPanel))? 0 : (MBOffsetRegA3[No] * (long)System.Setup.Reg.OffsetAirPrV) / OFFSET_SCALE_AIR/*100*/;  // paneler uden tilhørende motor
    PsugNoMotorAir += (No < ((SerPsug949Nbr.rem - AntalLafMotor) + System.Setup.Reg.StartSerPanel)) ? 0 : (MBOffsetRegA3[No] * (long) System.Setup.Reg.OffsetAirPrV) / OFFSET_SCALE_AIR/*100*/; // paneler uden tilhørende motor (type 1)
  }
  if(System.Setup.Reg.PsugOffsetA4Enable BITAND OffsetMask)
    OffsetA4 += (int) (((long) System.Setup.Reg.OffsetA4 * OffsetScale) / OFFSET_SCALE);
}



/*---------------------------------------------------------------
Hardwaretest (komplet) med ser. output.:

Aktiveres ved at holde DIO4 / pin4 og pin 8 (eller 10)
kortsluttet under power-up.
Forudsætter at speciel testconnector-sæt er monteret.
-----------------------------------------------------------------*/
#define FLOW_LIMIT	50
#define FLOW_OFFSET1	340
#define FLOW_OFFSET2	1023

#define AIN_LIMIT	50

#define AIN_OFFSET1	280
#define AIN_OFFSET2	252
#define AIN_OFFSET3	224
#define AIN_OFFSET4	195
#define AIN_OFFSET5	472
#define AIN_OFFSET6	760
#define AIN_OFFSET7	790 //794
#define AIN_OFFSET8	855 //864
#define AIN_OFFSET9	540
#define AIN_OFFSET10	540

#define PGM_OFFSET1	107
#define PGM_OFFSET2	428
#define PGM_LIMIT	50


void UpdateAout(int Data, int Kanal);

void UpdateAout(int Data, int Kanal)
{
  SetAout(Data, Kanal);
}

void Dyt(char Antal);

void Dyt(char Antal)
{
  char i;

  for (i = 0; i < Antal; i++)
  {
    InitTimer(TIMER_UTIL, 300);
    while (!Timeout(TIMER_UTIL))
      TrigWatchDog();
    BUZZER = 1;
    IOMODE_BUZZER_OPT = 0; /* output */
    BUZZER_OPT = 1;

    InitTimer(TIMER_UTIL, 300);
    while (!Timeout(TIMER_UTIL))
      TrigWatchDog();
    BUZZER = 0;
    IOMODE_BUZZER_OPT = 1; /* input */
    BUZZER_OPT = 0;
  }
  InitTimer(TIMER_UTIL, 200);
  while (!Timeout(TIMER_UTIL))
    TrigWatchDog();
}

char Din(char Ch);

char Din(char Ch)
{
  unsigned char Port;

  if(OutBit[Ch].PORt == PORtD)
  {
    TRISD |= OutBit[Ch].IOBit; // bit = input
    InitTimer(TIMER_UTIL, 30);
    while (!Timeout(TIMER_UTIL))
      TrigWatchDog();
    Port = PORTD;
  }
  else // port E
  {
    TRISE |= OutBit[Ch].IOBit; // bit = input
    InitTimer(TIMER_UTIL, 30);
    while (!Timeout(TIMER_UTIL))
      TrigWatchDog();
    Port = PORTE;
  }
  if((Port & OutBit[Ch].IOBit) != 0)
    return 1;
  else return 0; // læs bit
}


int TestHw(void);

int TestHw(void)
{
  unsigned char TestStatus = 0;
  unsigned char GTestStatus = 0;
  int Cycles = 0;
  int Status;
  char Kanal = 0;
  int TestAktiveret = 0;

  nRBPU = 0;
  TRISB3 = 1; // RB3 (CSx1) = input m. pull up modst.
  InitTimer(TIMER_UTIL, 100);
  while (!Timeout(TIMER_UTIL))
    TrigWatchDog();
  if(RB3 == 0)
  { // hardwaretest aktiveret	
    TestAktiveret = 1;
    Status = GetAin(6, 1); // for init. ??
    TRISB3 = 0; // RB3 (CSx1) = output u. pull up modst. og = 1
    nRBPU = 1;
    RB3 = 1;
    TXSTA2 = 0x00;
    RCSTA2 = 0x00; /* UART: disable ch 2 */

    strcpy(Text, "\x1b[2J"); // clear screen
    TransmitString(Text);


    for (Cycles = 1; Cycles <= 3; Cycles++)
    {
      SetLed(LED_ON);
      InitTimer(TIMER_UTIL, 300);
      while (!Timeout(TIMER_UTIL))
        TrigWatchDog();
      SetLed(LED_OFF);

      strcpy(Text, "\x1b[H\x1b[30m"); // cursor home,sort
      TransmitString(Text);

      UpdateAout(651, 0); /* udgang 1 !! */
      UpdateAout(744, 1); /* udgang 2 !! */
      UpdateAout(837, 2); /* udgang 3 !! */
      UpdateAout(930, 3); /* udgang 4 !! */
      Din(0);
      Din(1);
      Din(2);
      Din(3);
      Din(4);
      Din(5);
      Din(6);
      Din(7);
      Din(8);
      Din(9);
      Din(10);
      Din(11);
      Din(12);
      Din(13);
      Din(14);
      Din(15);
      Din(16);
      TestStatus = 0;
      //GTestStatus = 0;


      /* test pgm. conn.:
      --------------------------------------------*/
      strcpy(Text, "\rSN937 sw ver.: ");
      TransmitString(Text);
      TransmitInt(SW_VER, 3, 0);
      strcpy(Text, "        Cycles: ");
      TransmitString(Text);
      TransmitInt(Cycles, 0, 1);
      strcpy(Text, "\r\nPGMcon+Rs485:   \r\n");
      TransmitString(Text);
      TRISB7 = 0;
      TRISB6 = 0;
      TRISG2 = 0;
      TRISG1 = 0;

      RB7 = 0;
      RB6 = 0;
      RG2 = 0;
      RG1 = 0;
      Status = GetAin(6, 1);
      if((Status > PGM_LIMIT) OR(Status < -PGM_LIMIT))
        if(TestStatus == 0)
          TestStatus = 50;
      TransmitInt(Status, 0, 0); /* PGM conn */

      RB7 = 1;
      RB6 = 0;
      RG2 = 0;
      RG1 = 0;
      Status = GetAin(6, 1) - PGM_OFFSET1;
      if((Status > PGM_LIMIT) OR(Status < -PGM_LIMIT))
        if(TestStatus == 0)
          TestStatus = 51;
      TransmitInt(Status, 0, 0); /* PGM conn */

      RB7 = 0;
      RB6 = 1;
      RG2 = 0;
      RG1 = 0;
      Status = GetAin(6, 1) - PGM_OFFSET1;
      if((Status > PGM_LIMIT) OR(Status < -PGM_LIMIT))
        if(TestStatus == 0)
          TestStatus = 52;
      TransmitInt(Status, 0, 0); /* PGM conn */

      RB7 = 0;
      RB6 = 0;
      RG2 = 1;
      RG1 = 0;
      Status = GetAin(6, 1) - PGM_OFFSET1;
      if((Status > PGM_LIMIT) OR(Status < -PGM_LIMIT))
        if(TestStatus == 0)
          TestStatus = 53;
      TransmitInt(Status, 0, 0); /* PGM conn */

      RB7 = 0;
      RB6 = 0;
      RG2 = 0;
      RG1 = 1;
      Status = GetAin(6, 1) - PGM_OFFSET1;
      if((Status > PGM_LIMIT) OR(Status < -PGM_LIMIT))
        if(TestStatus == 0)
          TestStatus = 54;
      TransmitInt(Status, 0, 0); /* PGM conn */

      RB7 = 1;
      RB6 = 1;
      RG2 = 1;
      RG1 = 1;
      Status = GetAin(6, 1) - PGM_OFFSET2;
      if((Status > PGM_LIMIT) OR(Status < -PGM_LIMIT))
        if(TestStatus == 0)
          TestStatus = 55;
      TransmitInt(Status, 0, 0); /* PGM conn */

      Status = 0;
      //RC6 = 0;	// test RS485 modtager
      //if (RC7 != 0)
      //    Status = 56;
      RC6 = 1;
      if(RC7 != 1)
        Status = 57;
      if(Status != 0)
        if(TestStatus == 0)
          TestStatus = Status;
      TransmitInt(Status, 0, 1); /* PGM conn */

      DOUT_TXEN = 0; /* disable RS485 transmitter */
      TRISB7 = 1;
      TRISB6 = 1;
      TRISG2 = 1;
      TRISG1 = 1;



      /* test digital I/O:
      -----------------------*/
      Status = 0;
      for (Kanal = 0; Kanal < 8; Kanal++)
      {
        SetDout(Kanal, 1);
        InitTimer(TIMER_UTIL, 50);
        while (!Timeout(TIMER_UTIL))
          TrigWatchDog();
        if(Din(Kanal + 8) != 1)
          if(Status == 0)
            Status = Kanal + 1;
        SetDout(Kanal, 0);
        InitTimer(TIMER_UTIL, 50);
        while (!Timeout(TIMER_UTIL))
          TrigWatchDog();
        if(Din(Kanal + 8) != 0)
          if(Status == 0)
            Status = Kanal + 1;
      }
      TRISB1 = 0; // B1 (rel 3/X1) = output
      RB1 = 1;
      TRISB0 = 1; // B0 (rel 4) = input
      InitTimer(TIMER_UTIL, 50);
      while (!Timeout(TIMER_UTIL))
        TrigWatchDog();
      if(RB0 != 1)
        if(Status == 0)
          Status = 171;
      RB1 = 0;
      InitTimer(TIMER_UTIL, 50);
      while (!Timeout(TIMER_UTIL))
        TrigWatchDog();
      if(RB0 != 0)
        if(Status == 0)
          Status = 172;

      TRISB0 = 0; // B0 (rel 4/X2) = output
      RB0 = 1;
      TRISB1 = 1; // B1 (rel 3) = input
      InitTimer(TIMER_UTIL, 50);
      while (!Timeout(TIMER_UTIL))
        TrigWatchDog();
      if(RB1 != 1)
        if(Status == 0)
          Status = 181;
      RB0 = 0;
      InitTimer(TIMER_UTIL, 50);
      while (!Timeout(TIMER_UTIL))
        TrigWatchDog();
      if(RB1 != 0)
        if(Status == 0)
          Status = 182;

      if(TestStatus == 0)
        TestStatus = Status;
      strcpy(Text, "\r\nDIO 0..8 + relX1,X2:\r\n");
      TransmitString(Text);
      TransmitInt(Status, 0, 1);


      for (Kanal = 8; Kanal < 16; Kanal++)
      {
        SetDout(Kanal, 1);
        InitTimer(TIMER_UTIL, 50);
        while (!Timeout(TIMER_UTIL))
          TrigWatchDog();
        if(Din(Kanal - 8) != 1)
          if(Status == 0)
            Status = Kanal + 1;
        SetDout(Kanal, 0);
        InitTimer(TIMER_UTIL, 50);
        while (!Timeout(TIMER_UTIL))
          TrigWatchDog();
        if(Din(Kanal - 8) != 0)
          if(Status == 0)
            Status = Kanal + 1;
      }
      if(TestStatus == 0)
        TestStatus = Status;
      strcpy(Text, "\r\nDIO 8..16:\r\n");
      TransmitString(Text);
      TransmitInt(Status, 0, 1);

      /* test relæer:
      --------------------------------------------*/
      for (Kanal = 0; Kanal < 4; Kanal++)
      {
        SetRelOut(Kanal, 1);
        InitTimer(TIMER_UTIL, 200);
        while (!Timeout(TIMER_UTIL))
          TrigWatchDog();
        //if (Din( Kanal) != 1) 
        //    if (TestStatus == 0) 
        //        TestStatus = Kanal + 1;
        SetRelOut(Kanal, 0);
        InitTimer(TIMER_UTIL, 200);
        while (!Timeout(TIMER_UTIL))
          TrigWatchDog();
        //if (Din( Kanal) != 0) 
        //   if (TestStatus == 0) 
        //       TestStatus = Kanal + 1;
      }
      InitTimer(TIMER_UTIL, 200);
      while (!Timeout(TIMER_UTIL))
        TrigWatchDog();

      /* test flowcon.:
      --------------------------------------------*/
      strcpy(Text, "\r\nFlowconn:\r\n");
      TransmitString(Text);
      TRISC5 = 0;
      TRISC4 = 0;
      TRISC3 = 0;
      TRISG4 = 0;
      TRISB4 = 0;
      CCP5CON = 0x00; // PWM mode off (CCP5)  

      RC5 = 0;
      RC4 = 0;
      RC3 = 0;
      RG4 = 0;
      RB4 = 0;
      Status = GetAin(0, 1);
      if((Status > FLOW_LIMIT) OR(Status < -FLOW_LIMIT))
        if(TestStatus == 0)
          TestStatus = 21;
      TransmitInt(Status, 0, 0); /* flowmodul */
      RC5 = 1;
      RC4 = 0;
      RC3 = 0;
      RG4 = 0;
      RB4 = 0;
      Status = GetAin(0, 1) - FLOW_OFFSET1;
      if((Status > FLOW_LIMIT) OR(Status < -FLOW_LIMIT))
        if(TestStatus == 0)
          TestStatus = 22;
      TransmitInt(Status, 0, 0); /* flowmodul */
      RC5 = 0;
      RC4 = 1;
      RC3 = 0;
      RG4 = 0;
      RB4 = 0;
      Status = GetAin(0, 1) - FLOW_OFFSET1;
      if((Status > FLOW_LIMIT) OR(Status < -FLOW_LIMIT))
        if(TestStatus == 0)
          TestStatus = 23;
      TransmitInt(Status, 0, 0); /* flowmodul */
      RC5 = 0;
      RC4 = 0;
      RC3 = 1;
      RG4 = 0;
      RB4 = 0;
      Status = GetAin(0, 1) - FLOW_OFFSET1;
      if((Status > FLOW_LIMIT) OR(Status < -FLOW_LIMIT))
        if(TestStatus == 0)
          TestStatus = 24;
      TransmitInt(Status, 0, 0); /* flowmodul */
      RC5 = 0;
      RC4 = 0;
      RC3 = 0;
      RG4 = 1;
      RB4 = 0;
      Status = GetAin(0, 1) - FLOW_OFFSET1;
      if((Status > FLOW_LIMIT) OR(Status < -FLOW_LIMIT))
        if(TestStatus == 0)
          TestStatus = 25;
      TransmitInt(Status, 0, 0); /* flowmodul */
      RC5 = 0;
      RC4 = 0;
      RC3 = 0;
      RG4 = 0;
      RB4 = 1;
      Status = GetAin(0, 1) - FLOW_OFFSET1;
      if((Status > FLOW_LIMIT) OR(Status < -FLOW_LIMIT))
        if(TestStatus == 0)
          TestStatus = 26;
      TransmitInt(Status, 0, 0); /* flowmodul */

      RC5 = 1;
      RC4 = 1;
      RC3 = 1;
      RG4 = 1;
      RB4 = 1;
      Status = GetAin(0, 1) - FLOW_OFFSET2;
      if((Status > FLOW_LIMIT) OR(Status < -FLOW_LIMIT))
        if(TestStatus == 0)
          TestStatus = 27;
      TransmitInt(Status, 0, 1); /* flowmodul */

      //TransmitInt (GetAin(0, 1), 0, 0);  /* flowmodul */

      strcpy(Text, "\r\nAout 4..1:\r\n");
      TransmitString(Text);

      Status = GetAin(1, 1) - AIN_OFFSET1;
      if((Status > AIN_LIMIT) OR(Status < -AIN_LIMIT))
        if(TestStatus == 0)
          TestStatus = 31;
      TransmitInt(Status, 0, 0);
      Status = GetAin(2, 1) - AIN_OFFSET2;
      if((Status > AIN_LIMIT) OR(Status < -AIN_LIMIT))
        if(TestStatus == 0)
          TestStatus = 32;
      TransmitInt(Status, 0, 0);
      Status = GetAin(3, 1) - AIN_OFFSET3;
      if((Status > AIN_LIMIT) OR(Status < -AIN_LIMIT))
        if(TestStatus == 0)
          TestStatus = 33;
      TransmitInt(Status, 0, 0);
      Status = GetAin(4, 1) - AIN_OFFSET4;
      if((Status > AIN_LIMIT) OR(Status < -AIN_LIMIT))
        if(TestStatus == 0)
          TestStatus = 34;
      TransmitInt(Status, 0, 0);

      strcpy(Text, "\r\n\n   CLMP,   LIM,   24V,  VBAT,    5V:\r\n");
      TransmitString(Text);
      InitTimer(TIMER_UTIL, 80);
      while (!Timeout(TIMER_UTIL))
        TrigWatchDog();
      Status = GetAin(5, 1) - AIN_OFFSET5;
      if((Status > AIN_LIMIT) OR(Status < -AIN_LIMIT))
        if(TestStatus == 0)
          TestStatus = 35;
      TransmitInt(Status, 0, 0);
      //Status = GetAin(6, 1)- AIN_OFFSET6;
      //if ((Status > AIN_LIMIT) OR (Status < -AIN_LIMIT))
      //    if (TestStatus == 0)
      //        TestStatus = 36;
      //TransmitInt (Status, 0, 0);				  
      Status = GetAin(7, 1) - AIN_OFFSET7;
      if((Status > AIN_LIMIT) OR(Status < -AIN_LIMIT))
        if(TestStatus == 0)
          TestStatus = 37;
      TransmitInt(Status, 0, 0);
      Status = GetAin(8, 1) - AIN_OFFSET8;
      if((Status > AIN_LIMIT) OR(Status < -AIN_LIMIT))
        if(TestStatus == 0)
          TestStatus = 38;
      TransmitInt(Status, 0, 0);
      Status = GetAin(9, 1) - AIN_OFFSET9;
      if((Status > AIN_LIMIT) OR(Status < -AIN_LIMIT))
        if(TestStatus == 0)
          TestStatus = 39;
      TransmitInt(Status, 0, 0);
      Status = GetAin(10, 1) - AIN_OFFSET10;
      if((Status > AIN_LIMIT) OR(Status < -AIN_LIMIT))
        if(TestStatus == 0)
          TestStatus = 40;
      TransmitInt(Status, 0, 1);

      if(TestStatus == 0)
      {
        strcpy(Text, "\x1b[32;1m\r\n\n   ++++     OK      ++++");
        TransmitString(Text);
      }
      else
      {
        strcpy(Text, "\x1b[31;1m\r\n\n  !!!! FEJL !!!! ");
        TransmitString(Text);
        InitTimer(TIMER_UTIL, 50);
        while (!Timeout(TIMER_UTIL))
          TrigWatchDog();

        TransmitInt(TestStatus, 0, 0);
        GTestStatus = TestStatus;
      }


      if(TestStatus != 0)
      {
        Dyt(3);
      }
      else Dyt(1);

      DOUT_TXEN = 0; /* disable RS485 transmitter */
      TRISB7 = 1;
      TRISB6 = 1;
      TRISG2 = 1;
      TRISG1 = 1;
    }
  }
  TRISB3 = 0; // RB3 (CSx1) = output u. pull up modst. og = 1
  nRBPU = 1;
  RB3 = 1;

  if(TestAktiveret AND GTestStatus == 0)
  {
    strcpy(Text, "        default setup ");
    TransmitString(Text);
    return TRUE;
  }
  else
  {
    if(TestAktiveret)
    {
      strcpy(Text, "      ( ingen default setup !! )");
      TransmitString(Text);
    }
    return FALSE;
  }
}

/*-----------------------------------------------------------*/

/*-------------------------------------------
Init. af div. I/O:
--------------------------------------------*/
void InitIO()
{
  STATUS = 0x00;

  OSCTUNE = 0x00; // centerfrekvens
  OSCCON = 0x72; // 16 MHz, intern osc.
  BAUDCON1 = 0x00;

  TRISA = 0x2F; /* RA4 (buzzer), RA6 (LED) og RA7 (RELDRV2) = output */
  PORTA = 0x2F; /* alle output = 0 */

  TRISB = 0xC0;
  PORTB = 0x3C; /* 4 stk. CS = 1 */

  TRISC = 0x90;
  PORTC = 0x90;

  TRISD = 0xf0;
  PORTD = 0xf0;

  TRISE = 0xF0;
  PORTE = 0xF0;

  TRISF = 0xFF;
  PORTF = 0xFF;

  TRISG = 0xE6;
  PORTG = 0xE6;

  ADCON0 = 0x01; /* start ADC */
  //ADCON1  = 0x07;

  ANCON0 = 0xff; /* 8 stk. analog input */
  ANCON1 = 0x0f; /* 4 stk. analog input - resten digital input */
  ANCON2 = 0x00; /* digital input buffer enablet */

  TXSTA1 = 0x04; /* UART: High speed, async. mode, Tx disable */
  RCSTA1 = 0x90; /* UART: ser. pORt enable, cont. rec. enable */
  TXSTA2 = 0x04; /* UART: High speed, async. mode, Tx disable */
  RCSTA2 = 0x90; /* UART: ser. pORt enable, cont. rec. enable */


  T1CON = 0x20; /* Timer 1 config.: int. clock, 1:4 prescale (16MHz xtal), stoppet */
  //T1CON = 0x00;		/* Timer 1 config.: int. clock, 1:1 prescale (16MHz xtal), stoppet */
  TMR1H = T1_CNT_L;
  TMR1L = T1_CNT_L;
  TMR1ON = 1; /* start timer 1 */

  T3CON = 0x31; /* Timer 3 config.: int. clock, 1:8 prescale, 	16 bit r/w, stoppet */
  TMR3H = MODBUS_TIMEOUT;
  TMR3L = 0;
  TMR3IF = 0;
  TMR3ON = 1; /* start timer 3 */

  T5CON = 0x31; /* Timer 5 config.: int. clock, 1:8 prescale, 	16 bit r/w, stoppet */
  TMR5H = MODBUS_TIMEOUT;
  TMR5L = 0;
  TMR5IF = 0;
  TMR5ON = 1; /* start timer 5 */

  TrigWatchDog();
  PSA = 1; /* not assigned to timer 0 */
  RBPU = 1; /* port B pull-up disable */

  TMR0IE = 0; /* Disable timer 0 interrupt  */
  TMR2IE = 0; /* Disable timer 2 interrupt  */
  TMR1IE = 1; /* Enable timer 1 interrupt  */
  TMR3IE = 1; /* Enable timer 3 interrupt  */
  TMR5IE = 1; /* Enable timer 5 interrupt  */

  GIE = 1; /* Enable global interrupt. (incl. perif. int.)  */
  PEIE = 1;


}

void SetComError(int SlaveNr)
{
  //int Idx;

  if(!ComError)
  {
    ComError = 1;
    //SetDout(DOUT_BLITZ, 1);
    //SetDout(DOUT_BLITZ, 1);
    //SetDout(DOUT_BLITZ, 1);
    //SetDout(DOUT_BLITZ, 1);
    //SetDout(DOUT_BLITZ, 1);
    //SetDout(DOUT_BLITZ, 1);
    //SetDout(DOUT_BLITZ, 1);
    //SetDout(DOUT_BLITZ, 1);
    //SetDout(DOUT_BLITZ, 1);
    //SetDout(DOUT_BLITZ, 0); // X2-37 test only !!!
  }

  if(!MBHoldingRegs.HoldingRegs.CommErrorAdr)
  {
    MBHoldingRegs.HoldingRegs.CommErrorAdr = SlaveNr;
    //for (Idx = 0; Idx < 10; Idx++)
    //  MBHoldingRegs.HoldingRegs.SystemDetails[20+Idx] = ComBuf[0].IntCom[Idx];  // styring # 1,kanal 3 - test only
  }
  if(ComErrorIdx < 5)
  {
    MBHoldingRegs.HoldingRegs.Spare5[ComErrorIdx * 2] = CommCycleNo;
    MBHoldingRegs.HoldingRegs.Spare5[(ComErrorIdx * 2) + 1] = SlaveNr;
    ComErrorIdx++;
  }
}

/*********************************************
 Start hovedfunktion.
 **********************************************/
void main(void)
{
  //char OpServiceret = FALSE;
  //char NedServiceret = FALSE;
  unsigned char Mode;
  char FoersteAfstil = TRUE;
  char FoersteTimeout = TRUE;
  //char AlarmLyd = TRUE, AfstilLyd = 0;
  char DriftInvert = 0, FoersteDrift = 1; /* start i DRIFT */
  char Max = 0, MaxInvert = 0;
  char LydPuls = 0;
  char Lys = 0, LysInvert = 0;
  char MotorAlarm = 0, BlitzAlarm = 0, SerMotorAlarm = 0, SerMotorAlarmStatus = 0;
  char AlarmRel = 0;
  char Idx, FlowIdx = 0;
  char FlowAlarm = 0;
  char PSFlowAlarm1 = 0;
  char PSFlowAlarm2 = 0;
  char PSFlowAlarm3 = 0;
  char PSFlowAlarm4 = 0;
  char MaxFlowChModul;
  //char TavsAlarm = 0;
  char TavsFlowAlarm = 0;
  char AfstilBlitzLyd = 0;
  char OptoStat;
  float Rampe = 0;
  int PrevLaagePos;
  int Fejl;
  int Setpunkt;
  char DoorOpenR1, DoorOpenR2;
  int FlowReduktion;
  char FlowOffsetStart;
  char FlowOffsetSlut;
  char OffsetAktiveret; // AK if this variable is set then relay RELFUNC_OFFSET will be triggered 
  int RumsugKorr, RumsugKorrA3;
  char LaageAlarm[MAX_AIN];
  int AinForSum;
  float SetpunktKorrektion;
  char AinNbr;
  long AoSum[AOUT_NBR];
  char AoIdx;
  char AutoLukAlarm = 0;
  char PS1On = 0, PS2On = 0, PS3On = 0, PS4On = 0;
  char PS1Bu = 0, PS2Bu = 0, PS3Bu = 0, PS4Bu = 0;
  char PS1Invert = 0, PS2Invert = 0, PS3Invert = 0, PS4Invert = 0;
  char CtsEnablePS = 1;
  //char OffsetDinAdj = 0;
  char ForsteDrift = TRUE;
  char CTSsignal = FALSE;
  char ToggleTryk = FALSE;
  //float OffsetRampe[13];
  int FlowLim, FlowLimRed, FlowLimSSK;
  div_t FlowPart;
  //char PanelNr = 0;
  char SlaveNr = 1, LocalSlaveNr = 0;
  char LocalIdx = 0;
  int PanelData;
  unsigned char PanelCtlBits = 0;
  char PanelOffset[MAX_PANELOFFSET + 2] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0/*,0,0*/};
  char PrevPanelOffset = 0;
  char PanelAfstilLydStatus = 0;
  char PanelAfstilLyd = 0;
  char EnergiMode = 0;
  int AlmPanelDataAdr, AlmPanelDataCnt;
  int AlmPanelData[5];
  char ControllerNo = 1;
  char ControllerCh = 0;
  char Line3Idx, Line4Idx;
  char DataEnd = 0;
  char MbDataEnd = 0;
  char PanelBufAdr = 1;
  char Ch;
  char MbCh0StinkSkab;
  char MbTrykKanal;
  char FlowRegFreeze;
  char GasDetectCh;
  int A3OffsetAir;
  int SerMotorActAirStatus[2];
  int SerMotorSetAirStatus[2];
  int Rum1TrykSetp_Shadow;

  //int Aout2Air;
  //int RampeA3Air;

  /*---------------------------------
  Init. diverse hardware:
  ----------------------------------*/
  InitIO();
  InitAout();
  TrigWatchDog();
  DefaultSetup();

  /* Check om testfunktion skal aktiveres:
  ----------------------------------------------*/
  if(TestHw())
  { // testfunktion aktiveret og ingen fejl fundet -> default setup til EEPROM !!
    InitIO();
    DefaultSetup();
    WriteSetup();
    InitTimer(TIMER_UTIL, 100); // afvent skrivning afsluttet
    while (!Timeout(TIMER_UTIL))
      TrigWatchDog();

  }
  InitIO();

  /* Check bypass funktion:
  ------------------------------------*/
  DOUT_TXEN = 0; /* disable RS485 transmitter */
  IOMODE_TXEN = 1; /* input */
  IOMODE_TXEN_MB = 1; /* input */
  IOMODE_BUZZER_OPT = 1; /* input */
  Mode = (Mode1) ? 1 : 0;
  Mode |= (Mode2) ? 2 : 0;
  Mode |= (Mode4) ? 4 : 0;
  if((PgmTast) && (Mode == BYPASS_MODE))
  {
    WriteSetup();
  }
  else ReadSetup();
  while (PgmTast)
    TrigWatchDog(); /* afvent at 'PGM' tast deaktiveres */
  InitSetup();
  PcStartRx(0);
  MBStartRx();

  SetLed(LED_ON);
  InitTimer(TIMER_FLOWALARM, 1000);
  while (!Timeout(TIMER_FLOWALARM))
    TrigWatchDog();
  SetLed(LED_OFF);
  InitTimer(TIMER_FLOWALARM, ALARM_DELAY);
  InitTimer(TIMER_PIR, (long) System.Setup.Reg.PIRdelay * 1000);
  InitTimer(TIMER_OFFSETSAMPLE, OFFSET_SAMPLETIME);
  SetFlow(0, Setup.FlowScale[0].Gain, Setup.FlowScale[0].Offset);
  IOMODE_BUZZER_OPT = 0; /* output */
  
  if(System.Setup.Reg.PowerUpDrift) 
    Drift = 1;
  else 
    Drift = 0;
  
  
  InitTimer(TIMER_PU_DELAY, 5000);
  InitTimer(TIMER_EM_DELAY, 600000); // energimode delay 10 min.
  MBHoldingRegs.HoldingRegs.A3OffsetAdd = 0;
  if( System.Setup.Reg.TavsAlarmAktiv == 6 ) // Ikke inverteret i mode 7
    MBHoldingRegs.HoldingRegs.TavsAlarmLab = 0; // drift (inverteret MB driftsignal)
  else
    MBHoldingRegs.HoldingRegs.TavsAlarmLab = 1; // drift
  MBEnergiMode = 0;
  if((System.Setup.Reg.RumPirInverteret BITAND MBPIR_MASK) != 0)
    MBRumPirAktiveret = 0; // MB rumpir inverteret (energimode off))
  else MBRumPirAktiveret = 1; // MB rumpir ikke inverteret
  MBHoldingRegs.HoldingRegs.CTSMultiState = MULTISTATE_OFF;

  //        for (Idx = 0; Idx < 120; Idx++)
  //            MBHoldingRegs.HoldingRegs.MBReg500[Idx] = Idx;  // Test only !!!
  //        MBHoldingRegs.HoldingRegs.RumsugSignal = 25;

  /**********************************
  Hovedsløjfe.
   ***********************************/
  while (3 > 2)
  {
    
    if( bTrykSetpunktReceivedFromModBus == TRUE )
    {
      if ( abs( System.Setup.Reg.Rum1TrykSetp ) > 20000 ) // Setpoint from modbus without timeout
      {
        Rum1TrykSetp_Shadow = MBHoldingRegs.HoldingRegs.SetpLab + System.Setup.Reg.TrykFunk;
      }
      else // Setpoint from modbus with timout
      {
        if( Timeout(TIMER_MB_SETPUNKT_TIMEOUT) == TRUE )
        {
          Rum1TrykSetp_Shadow = System.Setup.Reg.Rum1TrykSetp % 10000; // Remove mode (given by +10000 or +20000) from setpoint
        }
        else
        {
          Rum1TrykSetp_Shadow = MBHoldingRegs.HoldingRegs.SetpLab + System.Setup.Reg.TrykFunk;
        }
      }
    }
    else
    {
      Rum1TrykSetp_Shadow = System.Setup.Reg.Rum1TrykSetp % 10000; // Remove mode (given by +10000 or +20000) from setpoint
    }
      
    // MODBUS registre:
    //-----------------------
    if(!MasterMode)
    {
      MBHoldingRegs.HoldingRegs.Drift = Drift; // reg. 100
      MBHoldingRegs.HoldingRegs.Alarm = Alarm; // reg. 101
    }
    else
    {
      MBHoldingRegs.HoldingRegs.Drift = SerStyringDrift OR DriftLokalStinkskab; // reg. 100
//      MBHoldingRegs.HoldingRegs.DriftGlobal = DriftGlobal OR DriftLokal OR PanelDriftVar OR StinkskabDriftVar; // reg. 106 DT-003
      MBHoldingRegs.HoldingRegs.DriftGlobal = ( DriftGlobal AND ( StinkskabDriftVar != 0 ) ) OR DriftLokal OR PanelDriftVar; // reg. 106 DT-003
      MBHoldingRegs.HoldingRegs.Alarm = SerStyringAlarm OR PanelFlowalarm OR Alarm; // reg. 101
      MBHoldingRegs.HoldingRegs.AlarmPunktsug = PanelFlowalarm; // reg. 301
      MBHoldingRegs.HoldingRegs.AlarmSSkabCommon = SerStyringAlarm; // 214   - kun flowalarm og bagtryksalarm
      MBHoldingRegs.HoldingRegs.AlarmSSkabCommon |= StinkskabFejlkode;
    }

    MBHoldingRegs.HoldingRegs.Max = Max;
    MBHoldingRegs.HoldingRegs.Lys = Lys;
    MBHoldingRegs.HoldingRegs.EcoMode = EcoMode; // reg. 104
    if(/*((System.Setup.Reg.RumPirInverteret BITAND MBPIR_MASK) != 0) AND*/ (System.Setup.Reg.MBRumPirDelay == 0))
      MBHoldingRegs.HoldingRegs.PirLab = MBRumPirAktiveret;
    else MBHoldingRegs.HoldingRegs.PirLab = !EnergiMode; // person tilstede / forceret drift  reg. 303
    MBHoldingRegs.HoldingRegs.EnergiDriftLab = EnergiMode; // Energidrift Lab  reg. 306
    MBHoldingRegs.HoldingRegs.RumPirSignal = PersonILab; // RumPIR signal - evt. inverteret - (person i lab)  reg. 311
    MBHoldingRegs.HoldingRegs.TempLab = (System.Setup.Reg.AinNoTemp != 0) ? Ain[System.Setup.Reg.AinNoTemp - 1] : -1; // Temperatur i Lab   reg. 307
    
    // AK: Door mask Reg#29
    
    MBHoldingRegs.HoldingRegs.DoorOpen  = DoorOpenR1;
    //MBHoldingRegs.HoldingRegs.DoorOpen |= DoorOpenR2;
    
    // AK: OffsetLysEnable er i mode --> 2 eller 3
    if ( System.Setup.Reg.OffsetLysEnable BITAND 0x0002 )
    {
      MBHoldingRegs.HoldingRegs.AlarmLaf = GetDin( DIN_X2_DOORSW4 );
    }
    else
    {
      MBHoldingRegs.HoldingRegs.AlarmLaf = 0;
    }

    MBHoldingRegs.HoldingRegs.LaagePos = (int) (((long) LaagePos * 1000) / 1023); // reg. 109
    if ( MBHoldingRegs.HoldingRegs.LaagePos > 1500 )
    {
      MBHoldingRegs.HoldingRegs.LaagePos = 1500;
    }
    //MBHoldingRegs.HoldingRegs.LuftUdsugning = (unsigned int)((((Aout3 + RampeA4) - Setup.MinAout3)* MBA4Gain) + System.Setup.Reg.MBA4Offset); // kan ikke kompileres (linkes)
    LocalA3 = (Aout3 + RampeA3) - Setup.MinAout3; // LocalA3 som global var. er nødvendig for at kunne kompilere program.
    MBHoldingRegs.HoldingRegs.LuftUdsugning = (unsigned int) ((LocalA3 * MBA4Gain) + System.Setup.Reg.MBA4Offset);
    if(MotorAlarm)
      MBHoldingRegs.HoldingRegs.LuftUdsugning = 0;
    if(!MasterMode)
      MBHoldingRegs.HoldingRegs.LuftIndblaesning = (unsigned int) (((Aout2 - Setup.MinAout2) * MBA3Gain) + System.Setup.Reg.MBA3Offset);
    MBHoldingRegs.HoldingRegs.AirFlow = Flow[0];

//    MBTavsAlarmLab = ( System.Setup.Reg.TavsAlarmAktiv == 6 ) ? !MBHoldingRegs.HoldingRegs.TavsAlarmLab : MBHoldingRegs.HoldingRegs.TavsAlarmLab;
    if ( System.Setup.Reg.TavsAlarmAktiv == 6 )
    {
      MBTavsAlarmLab = !MBHoldingRegs.HoldingRegs.TavsAlarmLab;
    }
    else
    {
      MBTavsAlarmLab = MBHoldingRegs.HoldingRegs.TavsAlarmLab;
    }

    if( MBTavsAlarmLab OR 
        ( ( System.Setup.Reg.TavsAlarmAktiv != 3 ) AND ( System.Setup.Reg.TavsAlarmAktiv != 5 ) AND ( System.Setup.Reg.TavsAlarmAktiv != 6 ) AND ( System.Setup.Reg.TavsAlarmAktiv != 7 ) ) ) // reg. 212 driftsignal fra CTS
    { // drift
      MBDrift = 1;
      Aout2Air = Aout2;
      RampeA3Air = RampeA3;
      //if (EnergiMode)
      //{
      //  Aout2Air -= (int)(((long)System.Setup.Reg.OffsetScalePir * System.Setup.Reg.OffsetA3) / 100); //sofa    
      //}
      Aout2Air -= RampeA3;
      MBHoldingRegs.HoldingRegs.LuftIndblLab = (unsigned int) (((Aout2Air - Setup.MinAout2) * MBA3Gain) + System.Setup.Reg.MBA3Offset); // reg. 206  luftmængde (indblæsning) uden offset
      if(EnergiMode)
      {
        MBHoldingRegs.HoldingRegs.LuftIndblLab += System.Setup.Reg.EnergiModeOffsetAir; // reg. 206  luftmængde incl. energimode luftreduktion.
        RampeA3Air -= (int) (((long) System.Setup.Reg.OffsetScalePir * System.Setup.Reg.OffsetA3) / OFFSET_SCALE);
      }
      A3OffsetAir = 0;
      if(RampeA3Air)
      {
        A3OffsetAir = (int) (((float) RampeA3Air * System.Setup.Reg.OffsetAirPrV) / OFFSET_SCALE_AIR);
        MBHoldingRegs.HoldingRegs.LuftIndblLab += A3OffsetAir; // reg. 206 luftmængde incl. offset (Din og serielle))
      }
      if(System.Setup.Reg.SumBox >= 3)
        MBAoSum = MBHoldingRegs.HoldingRegs.LuftUdsugning;
      MBHoldingRegs.HoldingRegs.LuftUdsugLab = MBAoSum + A3OffsetAir; // reg. 210
      MBHoldingRegs.HoldingRegs.AlarmLab = SerStyringAlarm OR PanelFlowalarm OR(Alarm AND(StinkskabFejlkode != SSKFC_LUGE) AND(StinkskabFejlkode != SSKFC_MAX)) OR TrykFejl
        OR MBHoldingRegs.HoldingRegs.AlarmKemiskab OR MBHoldingRegs.HoldingRegs.AlarmLaf
        OR MBHoldingRegs.HoldingRegs.GasAlarm[0] OR MBHoldingRegs.HoldingRegs.GasAlarm[1]; // reg. 211
      
      MBHoldingRegs.HoldingRegs.LuftBalancefejl = TrykFejl; // OR PanelFlowalarm; // reg. 213
      if( ( ( System.Setup.Reg.TavsAlarmAktiv == 5 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 6 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 7 ) ) AND ( MasterMode OR !SlaveMode ) ) // mastermode eller stand alone mode
        MBEnergiMode = 0;
      if( ( System.Setup.Reg.TavsAlarmAktiv == 6 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 7 ) )
      {
        SetAnyRelOut(RELFUNC_MBREL, 0); // relæ 1..3 (hvis valgt i reg 44, 178 eller 179)
      }
    }
    else
    { // ikke drift
      MBDrift = 0;
      MBHoldingRegs.HoldingRegs.LuftIndblLab = 0;
      MBHoldingRegs.HoldingRegs.LuftUdsugLab = 0;
      MBHoldingRegs.HoldingRegs.AlarmLab = 0;
      MBHoldingRegs.HoldingRegs.LuftBalancefejl = 0;
      if( ( ( System.Setup.Reg.TavsAlarmAktiv == 5 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 6 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 7 ) ) AND ( MasterMode OR !SlaveMode ) ) // mastermode eller stand alone mode
      {
        MBEnergiMode = 1;
      }

      if( ( System.Setup.Reg.TavsAlarmAktiv == 6 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 7 ) )
      {
        SetAnyRelOut(RELFUNC_MBREL, 1); // relæ 1..3 (hvis valgt i reg 44, 178 eller 179)
      }
    }

    MBHoldingRegs.HoldingRegs.TrykLab = TrykInput; // MB 202
    if( ( bTrykSetpunktReceivedFromModBus == FALSE ) ||
        ( ( Timeout(TIMER_MB_SETPUNKT_TIMEOUT) == TRUE ) && ( abs( System.Setup.Reg.Rum1TrykSetp ) < 20000 ) ) )
    {
      // Only update MB holding with system setpoint if not controled by CTS
      MBHoldingRegs.HoldingRegs.SetpLab = TrykSetpunkt; // MB 204
    }
    MBHoldingRegs.HoldingRegs.TrykSluse = TrykInput2; // MB 203
    MBHoldingRegs.HoldingRegs.SetpSluse = TrykSetpunkt2; // MB 205
    if( ( MasterMode ) AND
        ( ( System.Setup.Reg.TavsAlarmAktiv == 3 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 5 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 6 ) OR ( System.Setup.Reg.TavsAlarmAktiv == 7 ) ) )
      TavsAlarm = !MBTavsAlarmLab; // driftsignal fra CTS via reg. 212
    else if(System.Setup.Reg.TavsAlarmAktiv == 4)
      TavsAlarm = MBHoldingRegs.HoldingRegs.AfstilAlarm; // tavsalarmsignal fra CTS via reg. 105
      
    //dt-002
    DoorClosed = 0;
    DoorClosed += (u8DinDoor_1) << 4; // X2_30 (949 maske: 0x10)
    DoorClosed += (u8DinDoor_2) << 5; // X2_31 (949 maske: 0x20)
    DoorClosed += (u8DinDoor_3) << 6; // X2_32 (949 maske: 0x40)
    DoorClosed += (u8DinDoor_4) << 7; // X2_33 (949 maske: 0x80)
    DoorClosed = DoorClosed BITAND PC_DOOROPEN_MASK;

    // Summering af luftmængder (udsugning og indblæsning) fra spjæld og
    // data (RVD Modbus reg.) til BACnetmodul SN963
    // !!!!!!!!!!!!!!! summering af luftmængder fra motorer flyttet til funktion for styring af serielle motorer !!!!!!!!!
    //-------------------------------------------------------------------------------------------------------------- 
    //MBHoldingRegs.HoldingRegs.Dummy426 = PsugNoMotorAir /*A3OffsetAir*/; // udsugning
    //MBHoldingRegs.HoldingRegs.Dummy427 = 0; // indblæsning
    //MBHoldingRegs.HoldingRegs.Dummy428 = PsugNoMotorAir /*A3OffsetAir*/; // udsugning setpunkt
    //MBHoldingRegs.HoldingRegs.Dummy429 = 0; // indblæsning setpunkt

    //for (Idx = 0; Idx < MBHoldingRegs.HoldingRegs.BacNetSetup[2]; Idx++ )   // antal spjæld
    //{
    //    if (MBHoldingRegs.HoldingRegs.MBReg500[Idx*ObjNbrPrSP] < Uds)
    //    {
    //        MBHoldingRegs.HoldingRegs.Dummy427 += MBHoldingRegs.HoldingRegs.MBReg500[(Idx*ObjNbrPrSP)+4]; // indblæsning - aktuel luft
    //        MBHoldingRegs.HoldingRegs.Dummy429 += MBHoldingRegs.HoldingRegs.MBReg500[(Idx*ObjNbrPrSP)+5]; // indblæsning - setpunkt
    //    }
    //    else 
    //    {
    //        MBHoldingRegs.HoldingRegs.Dummy426 += MBHoldingRegs.HoldingRegs.MBReg500[(Idx*ObjNbrPrSP)+4]; // udsugning - aktuel luft         
    //        MBHoldingRegs.HoldingRegs.Dummy428 += MBHoldingRegs.HoldingRegs.MBReg500[(Idx*ObjNbrPrSP)+5]; // udsugning - setpunkt         
    //    }
    //}
    MBHoldingRegs.HoldingRegs.SPLuftIndblLab = (int) ((float) MBHoldingRegs.HoldingRegs.Dummy427 * System.Setup.Reg.MBReg310Gain / 1000) + System.Setup.Reg.MBReg310Offset;
    MBHoldingRegs.HoldingRegs.SPLuftUdsugLab = (int) ((float) (MBHoldingRegs.HoldingRegs.Dummy426 + PsugNoMotorAir) * System.Setup.Reg.MBReg312Gain / 1000) + System.Setup.Reg.MBReg312Offset;

    for (Idx = 0; Idx < MBHoldingRegs.HoldingRegs.BacNetSetup[4]; Idx++) // antal RVD
    {
      //if (System.Setup.Reg.BacNetVal[Idx] != BacnetToModbusWriteRegNo)   // Modbus reg. ikke opdateret fra BACnet
      MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[RVDStatus].StartIdx + Idx] = MBHoldingRegs.HoldingRegsTabI[GetMBHoldingRegIndex(System.Setup.Reg.BacNetVal[Idx])];
    }

    MbCh0StinkSkab = 0;
    MbTrykKanal = 0;
    GasDetectCh = 0;
    MbDataEnd = 0;
    DriftLokal     = 0;    
    DriftLokalStinkskab = 0;
    AlarmTilstand = 0;
    if(AfstilLyd) // lyd afstillet
      AlarmTilstand |= AFSTIL_MASK;
    if(!AlarmLyd) // lyd afstillet permanent
      AlarmTilstand |= ALARMLYD_MASK;

    if((System.Setup.Reg.Rs485Adr > 0) AND(System.Setup.Reg.Rs485Adr < (STYRING_END - 1))) // adr. område 1..23
    {
      for (Ch = 0; Ch < 8; Ch++)
      { // alle 8 kanaler: type sættes på 0
        MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 0] = 0; // type
      }
      for (Ch = 0; Ch < 8; Ch++)
      {
        MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 0] = System.Setup.Reg.Dspl955Name[Ch]; // type
        MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 1] = AlarmTilstand; // alarmtilstand er fælles for alle 8 kanaler.
        switch (System.Setup.Reg.Dspl955Name[Ch] BITAND TYPE_MASK)
        {
          case 0: // tom -> afslut for sløjfe
            MbDataEnd = 1;
            break;
          case 1: // stinkskab
            if(Ch == 0)
              MbCh0StinkSkab = 1;

            MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 2] = StinkskabFejlkode;
            if(EcoMode)
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 3] = DRIFTMODE_ECO;
            else
            {
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 3] = Drift;
              if(Drift)
              {
                DriftLokal = 1;
                DriftLokalStinkskab = 1;
              }
            }
            MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 4] = ((long) Flow[0]*1000) / 1023; // stinkskab anvender altid 1. flowinput
            MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 5] = MBHoldingRegs.HoldingRegs.LuftUdsugning;
            MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 6] = MBHoldingRegs.HoldingRegs.LuftUdsugning; // motorpos kendes ikke
            MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 7] = MBHoldingRegs.HoldingRegs.LaagePos;
            break;
          case 2: // punktsug  æøå
          case 3: // kemiskab - skal altid være tændt
          case 4: // LAF  - ingen alarmtilstand !
          case 6: // ATS
            if(PSAlarm[Ch - MbCh0StinkSkab] AND((System.Setup.Reg.Dspl955Name[Ch] BITAND TYPE_MASK) != 4))
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 2] = SSKFC_FLOW;
            else
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 2] = 0;

            if(PSAlarm[Ch - MbCh0StinkSkab] AND((System.Setup.Reg.Dspl955Name[Ch] BITAND TYPE_MASK) == 3))
              MBHoldingRegs.HoldingRegs.AlarmKemiskab = 1; // kemiskab reg. 300
            else MBHoldingRegs.HoldingRegs.AlarmKemiskab = 0;

            MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 3] = PSAlarmEnable[Ch - MbCh0StinkSkab];
            if(MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 3] != DRIFTMODE_OFF)
            {
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 4] = (int) (((long) Flow[Ch - MbTrykKanal]*1000) / 1023);
              DriftLokal = 1;
            }
            else
            {
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 4] = 0;
            }
            if(Ch == 0)
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 5] = (unsigned int) ((OffsetA3 * MBA4Gain) + System.Setup.Reg.MBA4Offset);
            else
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 5] = (unsigned int) ((MBOffsetRegA3[Ch] * MBA4Gain) + System.Setup.Reg.MBA4Offset);
            break;
          case 5: // trykstyring scooter
            if(TrykFejl)
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 2] = SSKFC_FLOW;
            else
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 2] = 0;

            MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 3] = (System.Setup.Reg.TrykRegEnable == 0) ? 0 : 1;
            MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 4] = TrykSetpunkt;
            MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 5] = MBHoldingRegs.HoldingRegs.LuftUdsugning;
            MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 7] = TrykInput;

            if(System.Setup.Reg.TrykRegEnable == 3)
              MbCh0StinkSkab += 1; // ingen dørkontakter -> korrektion for evt. efterfølgende punktsug (m.v.) kanaler.

            MbTrykKanal = 1;
            break;
          case 9: // gasdetektor
            if((System.Setup.Reg.GasDetectType >> (8 * GasDetectCh) BITAND 0x00ff))
            {
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 3] = 1; // drift on
              MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 4] = (System.Setup.Reg.GasDetectType >> (8 * GasDetectCh) BITAND 0x00ff);
              if(GetDin((GasDetectCh == 0) ? DIO_X2_31 : DIO_X2_33))
              {
                MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 2] = GDFC_ALARM; // 11
                MBHoldingRegs.HoldingRegs.GasAlarm[GasDetectCh] = 2; // alarm 1  MB 308, 309
              }
              else if(GetDin((GasDetectCh == 0) ? DIO_X2_30 : DIO_X2_32))
              {
                MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 2] = GDFC_WARNING; // 10
                MBHoldingRegs.HoldingRegs.GasAlarm[GasDetectCh] = 1; // advarsel  MB 308, 309
              }
              else
              {
                MBHoldingRegs.HoldingRegs.SystemDetails[((System.Setup.Reg.Rs485Adr - STYRING_START)*32)+(Ch * 8) + 2] = 0;
                MBHoldingRegs.HoldingRegs.GasAlarm[GasDetectCh] = 0; // ok
              }
            }
            else MBHoldingRegs.HoldingRegs.GasAlarm[GasDetectCh] = 0;
            if(++GasDetectCh > 1)
              GasDetectCh = 1;

            break;
          default:;
        }
        if(MbDataEnd)
          break;
      } // for ...
    } // if (System.Setup.Reg.Rs485Adr <= STYRING_END)

    if(DIN_SLAVEMODE)
    { // PGM-stik isat
      if(!PCSetupMode)
      {
        PCSetupMode = 1;
        PcStartRx(0);
      }
    }
    else
    { // PGM-stik ikke isat
      if(PCSetupMode)
      {
        PCSetupMode = 0;
        PcStartRx(0);
      }
    }

    TrigWatchDog();
    Alarm = 0;
    //TavsAlarm = 0;
    MotorAlarm = 0;
    BlitzAlarm = 0;
    AlarmRel = 0;
    PanelAlarmRel = 0;
    FlowAlarm = 0;
    PSFlowAlarm1 = 0;
    PSFlowAlarm2 = 0;
    PSFlowAlarm3 = 0;
    PSFlowAlarm4 = 0;
    PirAktiveret = 0;
    OffsetA1 = 0;
    OffsetA2 = 0;
    OffsetA3 = 0;
    OffsetA4 = 0;
    FlowReduktion = 0;
    OffsetAktiveret = 0;
    RumPIRAktiveret = OffsetPIRAktiveret;
    OffsetPIRAktiveret = 0;
    PersonILab = 0;
    PsugNoMotorAir = 0;


    if(System.Setup.Reg.Com2Master)
    { // Com2 master
      if(PcCom2Online(UPDATE))
      { // Com2 på Ch 2
        if(PcDataOk(1))
        {
          SetLed(LED_ON);
          PcDataDecodeCom2();
          SetLed(LED_OFF);
        }
      }
    }
    else
    { // MODBUS på Ch 2
      if(MBOnline(UPDATE))
      { // MODBUS på Ch 2
        if(MBDataOk(1))
        {
          SetLed(LED_ON);
          MBDataDecode(1);
          SetLed(LED_OFF);
          //ModbusMode = 0; // just in case !!
        }
      }
    }


    if(PcOnline(UPDATE))
    {
      if(PcDataOk(0))
      {
        SetLed(LED_ON);
        PcDataDecode();
        SetLed(LED_OFF);
      }
    }

    // EEPROM_WR_DELAY
    if ( bRequestEEpromWrite == TRUE )
    {
      if ( Timeout( TIMER_EEPROM_WRITE_DELAY ) )
      {
        WriteSetup();
        bRequestEEpromWrite = FALSE;
      }
    }

    if(MBEnergiMode)
    {
      AddOffset(13); // offset # 14 (OffsetScale8 / reg. 131)
      if(!MBEnergiModeDetekt)
      {
        MBEnergiModeDetekt = 1;
        if(System.Setup.Reg.SumBox < 2)
          Drift = 0;
      }
    }
    else MBEnergiModeDetekt = 0;

    StinkskabFejlkode = SSKFC_OK;
    //TrykFejl = 0;

    //    Forceret drift ( Din og CTS styret):
    //-----------------------------------------------------------------------------------------------------------
    if(!System.Setup.Reg.ExtBuzzerX2_34 AND(System.Setup.Reg.Blitz4FlowAntal == 0) AND(System.Setup.Reg.TavsAlarmAktiv != 2))
      MBHoldingRegs.HoldingRegs.ForceretDriftDin = GetDin(DINOUT_DOOROPEN); // forceret drift (X2/34) reg. 215
    else
      MBHoldingRegs.HoldingRegs.ForceretDriftDin = 0;

    if(!MBHoldingRegs.HoldingRegs.ForceretDriftDin)
    { // forceret drit ikke aktiveret fra din (X2/34)
      if(MBHoldingRegs.HoldingRegs.ForceretDriftCTS) // reg. 115
      { // aktiver forceret drift (offset))

        //if( System.Setup.Reg.InDigSignalMask & MASK_DIO_X2_34 ) // AK: DINOUT_DOOROPEN = DIO_X2_34 ?????
        {
          OffsetAktiveret = 1; //
        }
        AddOffset(4);
        MBHoldingRegs.HoldingRegs.ForceretDriftDin = 1;
      }
    }

    /*-----------------------------------------
    Håndtering af kontrolindgange:
    Digitale indg.: DRIFT, MAX, AFSTIL LYD, LYS.
    Analoge indg.:  Lågepos.
    -------------------------------------------*/
    /* DRIFT indgang:
    --------------------------*/
    if((System.Setup.Reg.PanelEnable == 1) OR(System.Setup.Reg.PanelEnable == 3))
      if(GetDin(DIN_DRIFT))
      {
        PirAktiveret = 1;
        RumPIRAktiveret = 1;
        if(GetDin(DIN_MAX) AND GetDin(DIN_AFSTIL))
        { /* disable PIR funktion */
          InitTimer(TIMER_PIROFF, PIROFF_TID);
        }

        if((System.Setup.Reg.LysToggle == DRIFT_T_LYS_NT) OR(System.Setup.Reg.LysToggle == DRIFT_T_LYS_T))
        { // DRIFT toggler
          if(!DriftInvert)
          {
            DriftInvert = 1;
            Drift = !Drift;
          }
          if(FoersteAfstil)
          {
            FoersteAfstil = FALSE;
            InitTimer(TIMER_AFSTIL, AFSTIL_TID);
          }
          if(Timeout(TIMER_AFSTIL) AND FoersteTimeout)
          {
            FoersteTimeout = FALSE;
            if(AlarmLyd)
              AlarmLyd = 0;
            else
              AlarmLyd = 1;
          }
        }
        else //  12345678
        { // DRIFT toggler ikke
          if(ForsteDrift)
          {
            ForsteDrift = FALSE;
            InitTimer(TIMER_AFSTIL, 2000);
            if(Drift)
              ToggleTryk = TRUE;
          }
          if(Timeout(TIMER_AFSTIL))
          {
            CTSsignal = TRUE;
            ToggleTryk = FALSE;
          }

          Drift = 1;
        }
      }
      else // drift indgang ikke aktiv 
        if((System.Setup.Reg.LysToggle == DRIFT_T_LYS_NT) OR(System.Setup.Reg.LysToggle == DRIFT_T_LYS_T))
      { // DRIFT toggler
        DriftInvert = 0;
        FoersteAfstil = TRUE;
        FoersteTimeout = TRUE;
      }
      else
      { // DRIFT toggler ikke
        ForsteDrift = TRUE;
        if(CTSsignal OR ToggleTryk)
        {
          CTSsignal = FALSE;
          ToggleTryk = FALSE;
          Drift = 0;
        }
      }

    /* MAX indgang:
    ---------------------------*/
    if((System.Setup.Reg.PanelEnable == 1) OR(System.Setup.Reg.PanelEnable == 3))
      if(GetDin(DIN_MAX) AND Drift /*AND !GetDin(DIN_DRIFT)*/)
      {
        PirAktiveret = 1;
        RumPIRAktiveret = 1;
        if(!MaxInvert)
        {
          MaxInvert = 1;
          Max = !Max;
        }
      }
      else MaxInvert = 0;


    /* Ekstern ALARM indgang:
    ---------------------------*/
    if(GetDin(DIN_ALARM))
    {
      //if ( !System.Setup.Reg.PirEnable AND (System.Setup.Reg.HighSpeedSetp == 0) AND ( DriftRelMode != DRIFT_RELX1 )  AND ( DriftRelMode != DRIFT_NRELX1 ) )
      SetAnyRelOut(RELFUNC_X1_31ALARM, 1);
      if(System.Setup.Reg.PanelEnable == 1)
      {
        Alarm = 1;
        MotorAlarm = 1;
        if(Drift)
          if(!StinkskabFejlkode) StinkskabFejlkode = SSKFC_MOTOR;
        //BlitzAlarm = 1;
        if((System.Setup.Reg.AlarmRel == ALARMREL_EXT) OR(System.Setup.Reg.AlarmRel == ALARMREL_EXT_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL_INV))
          AlarmRel = 1;
        if(System.Setup.Reg.PsugOkX1_32)
          SetDout(DINOUT_MAX, 0);
      }
    }
    else
    {
      //if ( !System.Setup.Reg.PirEnable AND (System.Setup.Reg.HighSpeedSetp == 0) AND ( DriftRelMode != DRIFT_RELX1 ) AND ( DriftRelMode != DRIFT_NRELX1 ) )
      SetAnyRelOut(RELFUNC_X1_31ALARM, 0);
      if((System.Setup.Reg.PanelEnable == 1) AND System.Setup.Reg.PsugOkX1_32)
        SetDout(DINOUT_MAX, 1);
    }


    /* Tavs alarm indgang:
    ---------------------------*/
    if(System.Setup.Reg.Blitz3FlowAntal == 0)
    {
      if(GetDin(DIN_TAVS_ALARM))
      {
        if(System.Setup.Reg.TavsAlarmAktiv == 1) TavsAlarm = 1;
        if(System.Setup.Reg.DoutEnable)
          if(System.Setup.Reg.InDigSignalMask & MASK_DIO_X2_35)//AK DIN_TAVS_ALARM = DIO_X2_35
          {
            OffsetAktiveret = 1; //done
          }
        if((System.Setup.Reg.RumPirInverteret BITAND PI_MASK) != 0)
        {
          RumPIRAktiveret = 1; // RumPir inverteret - person detekteret 
          PersonILab = 1;
        }
      }
      else
      {
        if(System.Setup.Reg.TavsAlarmAktiv == 1) 
          TavsAlarm = 0;
        
        if((System.Setup.Reg.RumPirInverteret BITAND PI_MASK) == 0)
        {
          RumPIRAktiveret = 1; // RumPir ikke inverteret - person detekteret (tyverialarm PIR mode)
          PersonILab = 1;
        }
      }
    }
    else
    {
      if(System.Setup.Reg.TavsAlarmAktiv == 1) 
        TavsAlarm = 0;

    }


    /* Alternativ tavs alarm indgang:
    --------------------------------------------------------------------*/
    if(System.Setup.Reg.TavsAlarmAktiv == 2)
    {
      if(GetDin(DINOUT_DOOROPEN))
        TavsAlarm = 1;
      else TavsAlarm = 0;
    }


    /* LYS indgang:
    (System.Setup.Reg.PanelEnable != 0) -> X1 kort monteret.
    -------------------------------------------------------------------------------------------------------*/
    // AK: OffsetLysEnable er i mode --> 0 eller 2
    if(GetDin(DIN_LYS) AND !(System.Setup.Reg.OffsetLysEnable BITAND 0x0001) AND(System.Setup.Reg.PanelEnable != 0))
    {
      if(System.Setup.Reg.LysToggle == DRIFT_T_LYS_NT_LP)
      {
        PirAktiveret = 1;
      }
      
      if((System.Setup.Reg.LysToggle == DRIFT_NT_LYS_T) OR(System.Setup.Reg.LysToggle == DRIFT_T_LYS_T))
      { // lys toggler
        PirAktiveret = 1;
        RumPIRAktiveret = 1;
        if(!LysInvert)
        {
          LysInvert = 1;
          Lys = !Lys;
        }
      }
      else
      { // lys toggler ikke
        Lys = 1;
        SetAnyRelOut(RELFUNC_DRIFT, 1);
      }
    }
    else if((System.Setup.Reg.LysToggle == DRIFT_NT_LYS_T) OR(System.Setup.Reg.LysToggle == DRIFT_T_LYS_T))
      LysInvert = 0;
    else
    { // lys toggler ikke
      Lys = 0;
      SetAnyRelOut(RELFUNC_DRIFT, 0);
    }


    /* AFSTIL LYD indgang:
    --------------------------------------------------*/
    if(GetDin(DIN_AFSTIL) AND((System.Setup.Reg.PanelEnable == 1) OR(System.Setup.Reg.PanelEnable == 3)))
    {
      PirAktiveret = 1;
      RumPIRAktiveret = 1;
      AfstilLyd = 1;
      AfstilBlitzLyd = 1;
      //if ( FoersteAfstil )
      //  {
      //	FoersteAfstil = FALSE;
      //	InitTimer(TIMER_AFSTIL, AFSTIL_TID);
      //  }
      //if ( Timeout(TIMER_AFSTIL) AND FoersteTimeout )
      //  {
      //	FoersteTimeout = FALSE;
      //	if ( AlarmLyd )
      //		AlarmLyd = 0;
      //	else
      //		AlarmLyd = 1;
      //  }
    }
    else
    {
      //FoersteAfstil = TRUE;
      //FoersteTimeout = TRUE;
    }

    
    //DT-002
    if( System.Setup.Reg.PanelEnable == 5 )
    {
      // in this mode DOOR inputs will be read from X1_BOARD
    
      u8DinDoor_1 = GetDin(DIN_X1_DOORSW1);
      u8DinDoor_2 = GetDin(DIN_X1_DOORSW2);
      u8DinDoor_3 = GetDin(DIN_X1_DOORSW3);
      u8DinDoor_4 = GetDin(DIN_X1_DOORSW4);
    }
    else
    {
      // DOOR inputs will be read from X2_BOARD
      u8DinDoor_1 = GetDin(DIN_X2_DOORSW1);
      u8DinDoor_2 = GetDin(DIN_X2_DOORSW2);
      u8DinDoor_3 = GetDin(DIN_X2_DOORSW3);
      u8DinDoor_4 = GetDin(DIN_X2_DOORSW4);
    }
    
    
    // Dørkontakter:
    //--------------------------
    if((System.Setup.Reg.PanelEnable != 3) AND(System.Setup.Reg.PanelEnable != 4))
    {
      DoorOpenR1 = 0;
      if(TrykRegEnableMode.rem == 4)
      {
        if(( !u8DinDoor_1 OR !u8DinDoor_2 OR !u8DinDoor_3 OR !u8DinDoor_4 ))
        {
          DoorOpenR1 = 1;
        }
      }
      else
      {
        if((!u8DinDoor_1 AND(TrykRegEnableMode.rem == 1)) OR 
           (!u8DinDoor_2 AND(TrykRegEnableMode.rem == 1)) OR 
           (!u8DinDoor_3 AND !System.Setup.Reg.DoutEnable AND (TrykRegEnableMode.rem <= 2)))//TrykRegEnableMode.rem
        {
          DoorOpenR1 = 1;
        }
      }
      
      DoorOpenR2 = 0;
      if(TrykRegEnableMode.rem == 4)
      {
        if(( !u8DinDoor_1 OR !u8DinDoor_2 OR !u8DinDoor_3 OR !u8DinDoor_4 ))
        {
          DoorOpenR2 = 1;
        }        
      }
      else
      {
        if((!u8DinDoor_3 AND !System.Setup.Reg.DoutEnable AND(TrykRegEnableMode.rem <= 2)) OR
           (!u8DinDoor_4 AND !System.Setup.Reg.OffsetDinEnable AND !System.Setup.Reg.DoutEnable) OR
            (u8DinDoor_4 AND !System.Setup.Reg.OffsetDinEnable AND System.Setup.Reg.DoutEnable))
        {
          DoorOpenR2 = 1;
          if(System.Setup.Reg.DoutEnable) // AK: already masked once
          {
            if((System.Setup.Reg.InDigSignalMask & MASK_DIO_X2_32) || (System.Setup.Reg.InDigSignalMask & MASK_DIO_X2_33)) //AK DIN_X2_DOORSW3 = DIO_X2_32 and DIN_X2_DOORSW4 = DIO_X2_33
            {
              OffsetAktiveret = 1; //done
            }
          }
        }
      }
    }


    /* Lågepos.og eksterne analoge signaler indlæses og skaleres
       alle - hver for sig.
       (Alle interne analoge signaler skaleres og begrænses
       til område: 0..1023)
    ------------------------------------------------------------*/
    TrigWatchDog();
    for (Idx = 0; Idx < MAX_AIN; Idx++)
    {
      Ain[Idx] = (int) GetAin(AIN_START - Idx, 1);
      if(Idx < System.Setup.Reg.AinNbr)
      {
        if(Ain[Idx] > Setup.AinLimit[Idx])
          LaageAlarm[Idx] = 1;
        else if(Ain[Idx] < (Setup.AinLimit[Idx] - 10))
          LaageAlarm[Idx] = 0;
        if(LaageAlarm[Idx])
        {
          Alarm = 1;
          if(Drift)
            if(!StinkskabFejlkode) StinkskabFejlkode = SSKFC_LUGE;
        }
      }
      if((System.Setup.Reg.SumBox == 0) OR((Idx == LAAGE_IDX) AND(System.Setup.Reg.SumBox == 1)))
      {
        Ain[Idx] = (int) (((Ain[Idx] - Setup.AinScale[Idx].Min) * Setup.AinScale[Idx].Gain) + 0.5);
      }
      if(((System.Setup.Reg.A1Rumsug != 0) OR(System.Setup.Reg.A2Rumsug != 0)) AND(Idx == System.Setup.Reg.AinNbr - 1))
      {
        if((System.Setup.Reg.A1Rumsug == 11) OR(System.Setup.Reg.A1Rumsug == 12) OR(System.Setup.Reg.A2Rumsug == 11) OR(System.Setup.Reg.A2Rumsug == 12))
          Ain[Idx] = MBHoldingRegs.HoldingRegs.RumsugSignal;
        else if((System.Setup.Reg.A1Rumsug == 13) OR(System.Setup.Reg.A1Rumsug == 14) OR(System.Setup.Reg.A2Rumsug == 13) OR(System.Setup.Reg.A2Rumsug == 14) OR
          (System.Setup.Reg.A1Rumsug == 23) OR(System.Setup.Reg.A1Rumsug == 24) OR(System.Setup.Reg.A2Rumsug == 23) OR(System.Setup.Reg.A2Rumsug == 24))
        {
          Ain[Idx] = System.Setup.Reg.RumsugSignal;
          if(EnergiMode)
          {
            Ain[Idx] -= System.Setup.Reg.RumsugOffset;
            // Tilføj ekstra luft via MOD bus
            if(((System.Setup.Reg.A1Rumsug == 23) OR(System.Setup.Reg.A1Rumsug == 24) OR(System.Setup.Reg.A2Rumsug == 23) OR(System.Setup.Reg.A2Rumsug == 24)) AND
              (System.Setup.Reg.RumsugSignal - System.Setup.Reg.RumsugOffset <= 1000))
              Ain[Idx] += MBHoldingRegs.HoldingRegs.RumsugSignal;
          }
        }
        Ain[Idx] = (int) (((Ain[Idx] - System.Setup.Reg.MinAinRumsug) * Setup.AinTempScale.Gain) + 0.5);
      }
      if(Idx == LAAGE_IDX)
      {
        if(System.Setup.Reg.AinNbr <= 0)
          Ain[Idx] = 0;
        LaagePos = Ain[Idx]; // gem lågepos. inden begrænsning til 100%
      }
      if(Idx == System.Setup.Reg.AinNoTemp - 1)
      {
        if(System.Setup.Reg.AinNoTemp != 0) // betingelse overflødig !
          Ain[Idx] = (int) (((Ain[Idx] - System.Setup.Reg.MinAinTempMB) * Setup.AinTempScaleGainMB) + 0.5); // temp. / luftmængde indgang
      }
      else
      { // temp. / luftmængdesignal begrænses ikke (til 0..1023).
        if(Ain[Idx] > AIO_FS)
          Ain[Idx] = AIO_FS;
        if(Ain[Idx] <= 0)
          Ain[Idx] = 0;
      }
    }


    if((LaagePos > AIN_ALARM) AND(System.Setup.Reg.SumBox < 2))
    {
      Alarm = 1;
      if(Drift)
        if(!StinkskabFejlkode) StinkskabFejlkode = SSKFC_LUGE;
    }


    /* Flowmåling:
    Alle 4 eller 8  (afh. af modultype) kanaler indlæses altid !!
    (Område 0..1023)
    ----------------------------------------------------------------*/
    if(System.Setup.Reg.FlowModul8Ch)
      MaxFlowChModul = MAX_FLOWCH8;
    else MaxFlowChModul = MAX_FLOWCH;

    if(GetFlow(FlowIdx, &Flow[FlowIdx], 1))
    { // skift flowkanal:
      if(++FlowIdx >= MaxFlowChModul)
        FlowIdx = 0;
      OptoStat = SetFlow(FlowIdx, Setup.FlowScale[FlowIdx].Gain, Setup.FlowScale[FlowIdx].Offset);
      if(System.Setup.Reg.PIRinverteret)
        OptoStat = !OptoStat;
      if(OptoStat)
        PirAktiveret = 1;
      PirState = OptoStat;
      //Flow[OPTOSENSOR] = PirAktiveret;  /* visning af optostatus på PC */
    }


    /*----------------------------------------------------------------------------------------------
     COM2 kan anvendes til ser. comm. med udsugningsspjæld PÅ A4.
     Anvendes når styring er slave overfor en anden 937 (sumboks)
     COM2 kan ikke samtidig anvendes til MODBUS ( og dermed BACnet ).
     -----------------------------------------------------------------------------------------------*/
    if(!MasterMode AND System.Setup.Reg.Com2Master)
    {
      if(SetupPcOnlineCom2)
      {
        if(System.Setup.Reg.MMPause)
        {
          if(System.Setup.Reg.MMPause < 0)
            System.Setup.Reg.MMPause = 0;
          if(System.Setup.Reg.MMPause > 120)
            System.Setup.Reg.MMPause = 120; // max 120 min. (2 timer)
          InitTimer(TIMER_PU_DELAY, (long) System.Setup.Reg.MMPause * 60000); // tid i min.
          System.Setup.Reg.MMPause = 0;
        }
        else
          InitTimer(TIMER_PU_DELAY, 60000); // 60 sek. (1 min.)
        SetupPcOnlineCom2 = 0;
      }
      if(Timeout(TIMER_COM) AND Timeout(TIMER_PU_DELAY) /*OR SlaveDataModtaget*/)
      {
        if(SlaveDataSendt)
        {
          if(!SlaveDataModtaget)
          {
            SerMotorAlarmStatus = 1;
          }
          if(ObjNbrPrSP/*10*/ <= UnitStatus[A4SPStatus].ObjectNbr)
          {
            for (LocalIdx = 0; LocalIdx < 8; LocalIdx++)
              MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + LocalIdx + 2] = SlaveReturData[LocalIdx];
          }
          if(!SerMotorAlarmStatus) SerMotorAlarmStatus = ((SlaveReturData[0] & (int) MOTORALARM_MASK) != 0) ? 1 : 0; // alarm fra motor
        }
        SetLed(LED_ON);
        InitTimer(TIMER_COM, 500);
        SlaveNr = VENTILA4_START; // 130
        PanelData = (int) ((float) Aout3 * 1000 / AIO_FS10V + 0.5);
        if(PanelData < 0)
          PanelData = 0;
        if(PanelData > 1000)
          PanelData = 1000;
        PanelCtlBits = 0x00;
        PcRxCtl(SlaveNr, PanelData, PanelCtlBits, 4, 1);
        SlaveDataSendt = 1;
        SlaveDataModtaget = 0;
        SetLed(LED_OFF);
      }
    }

    /*-----------------------------------------------------------------------------------------------
  Opdatering af stinkskabsstyringer, spjælddtyringer, trykreguleringer, alarmpaneler,
      punktsug og energipanel med RS485 comm.
        
      Max 10 stinkskabsstyringer (SN937 eller SN950): adr. 1..10
  Max 49 punktsug (SN947-2, SN949-14 eller SN952) + 1 energipanel (SN947E):  adr. 26..75
      Max 4 alarmpaneler (Sn955): adr. 76..79
      Max 10 trykvisninger (SN947): adr. 80..89
      Max 10 trykstyringerer (SN949-14): adr. 90..99
      Max 10 A1 spjældstyringer (Sn949-14): adr. 100..109
      Max 10 A2 spjældstyringer (Sn949-14): adr. 110..119 
      Max 10 A3 spjældstyringer (Sn949-14): adr. 120..129    ( 128 reserveret til PC master )
      Max 10 A4 spjældstyringer (Sn949-14): adr. 130..139
 
       cykel
  ----------------------------------------------------------------------------------------------*/
    if(MasterMode)
    {
      if(SetupPcOnline)
      {
        if(System.Setup.Reg.MMPause)
        {
          if(System.Setup.Reg.MMPause < 0)
            System.Setup.Reg.MMPause = 0;
          if(System.Setup.Reg.MMPause > 120)
            System.Setup.Reg.MMPause = 120; // max 120 min. (2 timer)
          InitTimer(TIMER_PU_DELAY, (long) System.Setup.Reg.MMPause * 60000); // tid i min.
          System.Setup.Reg.MMPause = 0;
        }
        else InitTimer(TIMER_PU_DELAY, 60000); // 60 sek. (1 min.)
        SetupPcOnline = 0;
      }

      switch (SlaveNr)
      {
        case STYRING_START ... STYRING_END: // 1 ... 25:    qrst
          if(System.Setup.Reg.AntalSerStyring > 0)
          { // styringer (SN937 el. SN950)
            if(!PCSetupMode AND Timeout(TIMER_PU_DELAY) AND(Timeout(TIMER_COM) OR SlaveDataModtaget))
            {
              LocalSlaveNr = SlaveNr - STYRING_START;
              if(SlaveDataSendt)
              {
                if(!SlaveDataModtaget)
                {
                  //if (!ComError) ComError = 1;
                  //if (!MBHoldingRegs.HoldingRegs.CommErrorAdr) MBHoldingRegs.HoldingRegs.CommErrorAdr = SlaveNr;
                  SetComError(SlaveNr);
                }
                else if((LocalSlaveNr < System.Setup.Reg.AntalSerStyring) AND(SlaveNr < (STYRING_END - 1)))
                {
                  for (SlaveCh = 0; SlaveCh < 4; SlaveCh++)
                    MBHoldingRegs.HoldingRegs.SystemDetails[(LocalSlaveNr * 32)+(SlaveCh * 8) + 0] = 0; // 4 første kanaler på hver controller: type sættes på 0 inden evt. opdatering
                  for (SlaveCh = 0; SlaveCh < 8; SlaveCh++)
                  {
                    if(ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Type != 0)
                    { // Data til SN955 (hovedsaligt))
                      MBHoldingRegs.HoldingRegs.SystemDetails[(LocalSlaveNr * 32)+(SlaveCh * 8) + 0] = ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Type;
                      MBHoldingRegs.HoldingRegs.SystemDetails[(LocalSlaveNr * 32)+(SlaveCh * 8) + 1] = (int) ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].AlarmTilstand;
                      MBHoldingRegs.HoldingRegs.SystemDetails[(LocalSlaveNr * 32)+(SlaveCh * 8) + 2] = (int) ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].FejlKode;
                      MBHoldingRegs.HoldingRegs.SystemDetails[(LocalSlaveNr * 32)+(SlaveCh * 8) + 3] = ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[0];
                      MBHoldingRegs.HoldingRegs.SystemDetails[(LocalSlaveNr * 32)+(SlaveCh * 8) + 4] = ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[1];
                      MBHoldingRegs.HoldingRegs.SystemDetails[(LocalSlaveNr * 32)+(SlaveCh * 8) + 5] = ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[2];
                      MBHoldingRegs.HoldingRegs.SystemDetails[(LocalSlaveNr * 32)+(SlaveCh * 8) + 6] = ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[3];
                      MBHoldingRegs.HoldingRegs.SystemDetails[(LocalSlaveNr * 32)+(SlaveCh * 8) + 7] = ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[4];
                      if(!StyringAfstilLydStatus)
                        StyringAfstilLydStatus = ((ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].AlarmTilstand & AFSTIL_MASK) != 0) ? 1 : 0; // afstil lyd fra stinkskabsstyring
                      if(ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Type == 1)
                      { // stinkskab
                        if((ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].FejlKode == SSKFC_FLOW) OR(ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].FejlKode == SSKFC_MOTOR))
                          SerStyringAlarmStatus = LokalAlarmStatus = 1;
                        else LokalAlarmStatus = 0;

//                        if ( ( ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[0] != LokalDriftStatus ) AND
                        if ( ( ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[0] != MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[SSKStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSSK) + 6] ) AND
                             ( ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[0] != DRIFTMODE_ECO ) )
                        {
                          RumPIRAktiveret = 1; // styring er blevet tændt eller slukket siden forrige læsning
                        }
                        if(ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[0] != 0)
                          SerStyringDriftStatus = LokalDriftStatus = 1;
                        else LokalDriftStatus = 0;
                        
                        // Drift fra serielt stinkskab
                        MBDriftMaskVar = 1 << LocalSlaveNr;

                        if ( System.Setup.Reg.MBSSSDriftMaskReg & MBDriftMaskVar ) // Ved flere end 16 stinkskabe går det galt, men det gør det jo i forvejen
                        {
                          if( ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[0] != 0 ) // Drift
                          {
                            StinkskabDriftVar |= MBDriftMaskVar;
                          }
                          else
                          {
                            StinkskabDriftVar &= ~MBDriftMaskVar;
                          }
                        }                        
                        
                        // Hent lugepos fra sidste gang
                        LokalLugePos = MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[SSKStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSSK) + 4];
//                        if(((ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[4] / 10) > (LokalLugePos + 10)) OR
//                          ((ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[4] / 10) < (LokalLugePos - 10)))
                        if(((ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[4] / 10) > (LokalLugePos + 10)) OR
                          ((ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[4] / 10) < (LokalLugePos - 10)))
                          RumPIRAktiveret = 1; // luge er flyttet mere end +/- 10% siden forrige læsning
                        LokalLugePos = ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[4] / 10; // aktuel lugeåbning i %

                        if(((LocalSlaveNr * ObjNbrPrSSK) + ObjNbrPrSSK/*10*/) <= UnitStatus[SSKStatus].ObjectNbr)
                        { // Stinksskabsdata til MODBUS / BACnet:
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[SSKStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSSK) + 2] = 0; // min lugeåbning i %
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[SSKStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSSK) + 3] = 100; // max lugeåbning i %
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[SSKStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSSK) + 4] = LokalLugePos; // aktuel lugeåbning i %
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[SSKStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSSK) + 5] = ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[1] / 10; // lufthastighed
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[SSKStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSSK) + 6] = LokalDriftStatus; // driftstatus
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[SSKStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSSK) + 7] = LokalAlarmStatus; // alarmstatus
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[SSKStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSSK) + 8] = (ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].FejlKode == SSKFC_MAX) ? 1 : 0; // MAX status
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[SSKStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSSK) + 9] = (ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[IDX_DRIFTMODE] == DRIFTMODE_ECO) ? 1 : 0; // økomode                                   }
                        }

                        // Stinkskabsdata (type 1) -> udsugningsspjæld-motordata på kanal 3     NB!! ikke endelig løsning  !!!!!
                        //---------------------------------------------------------------------------------------------------------------
                        if(((LocalSlaveNr * ObjNbrPrSP) + ObjNbrPrSP/*10*/) <= UnitStatus[A4SPStatus].ObjectNbr)
                        { // udsugningsspjæld-data til MODBUS / BACnet:
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + 2] = ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[0]; // min luft
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + 3] = ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[1]; // max luft
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + 4] = ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[4]; // aktuel luftmængde
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + 5] = ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[2]; // setpunkt luftmængde
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + 6] = ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[3]; // spjældstilling
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + 7] = ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[3]; // differenstryk
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + 8] = (ComBuf[0].PcRcvCtlRetL.UnitData[3].FejlKode) ? 1 : 0; // alarmstatus
                          MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + 9] = 0; // option                                   }
                        }
                        if((System.Setup.Reg.A4AntalSP > 0) AND(System.Setup.Reg.A4AntalSP <= System.Setup.Reg.AntalSerStyring))
                        { // A4 udsugningsspjæld på stinkskabsstyringer (slaver)
                          SerMotorActAirStatus[(IUCode[A4SPStatus] == Uds) ? 0 : 1] += ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[4]; // sum aktuel luftmængde [udsugning, indblæsning]
                          SerMotorSetAirStatus[(IUCode[A4SPStatus] == Uds) ? 0 : 1] += ComBuf[0].PcRcvCtlRetL.UnitData[3].Data[2];
                          ; // sum setpunkt luftmængde [udsugning, indblæsning]
                        }
                      }
                      if(ComBuf[0].PcRcvCtlRetL.UnitData[SlaveCh].Data[0] != 0 ) DriftGlobalStatus = 1;
                    }
                    else break; // break for sløjfe
                  }
                }
              }
              else SlaveNr--;
              if(++SlaveNr >= (STYRING_START + System.Setup.Reg.AntalSerStyring))
              {
                SlaveNr = STYRING_END + 1; // næste gruppe
                SlaveDataSendt = 0;
                StyringAfstilLyd = StyringAfstilLydStatus;
                StyringAfstilLydStatus = 0;
                if(StyringAfstilLyd)
                {
                  AfstilLyd = 1;
                  AfstilBlitzLyd = 1;
                }
              }
              else
              {
                SetLed(LED_ON);
                InitTimer(TIMER_COM, 500);
                //PanelData = MBHoldingRegs.HoldingRegs.Rum2080_0[SlaveNr-TRYKREG_START];
                PanelData = 0;
                PanelCtlBits = 0x00;
                if(StyringAfstilLyd OR AfstilLyd OR PanelAfstilLyd)
                  PanelCtlBits |= PC_AFSTILLYD_MASK;
                if(TavsAlarm)
                  PanelCtlBits |= PC_TAVSALARM_MASK;
                if(MBEnergiMode)
                {
                  PanelCtlBits |= PC_ENERGYMODE_MASK;
                }
                PcRxCtl(SlaveNr, PanelData, PanelCtlBits, 8, 0);
                CommCycleNo++;
                SlaveDataSendt = 1;
                SlaveDataModtaget = 0;
                SetLed(LED_OFF);
              }
            }
          } // slut håndtering af styringer
          else
            SlaveNr = STYRING_END + 1; // næste gruppe
          break;
        case PANEL_START ... PANEL_END: //  26 ... 75:
          if((System.Setup.Reg.AntalSerPanel > 0) OR(SerPsug949Nbr.rem > 0))
          { // punktsugspaneler (SN947, SN949 og SN952)
            if(!PCSetupMode AND Timeout(TIMER_PU_DELAY) AND(Timeout(TIMER_COM) OR SlaveDataModtaget))
            { // PC comm. ikke aktuel og ser. paneler tilsluttet
              LocalSlaveNr = SlaveNr - PANEL_START;
              if(SlaveDataSendt)
              {
                if(!SlaveDataModtaget)
                {
                  //if (!ComError) ComError = 1;
                  //if (!MBHoldingRegs.HoldingRegs.CommErrorAdr) MBHoldingRegs.HoldingRegs.CommErrorAdr = SlaveNr;
                  SetComError(SlaveNr);
                }
                else if(System.Setup.Reg.EnergiPanel AND(LocalSlaveNr == (System.Setup.Reg.AntalSerPanel + SerPsug949Nbr.rem - 1)) AND SlaveDataModtaget)
                { //  energipanel
                  if(!PanelAfstilLydStatus)
                    PanelAfstilLydStatus = ((SlaveDataModtaget & AFSTIL_MASK) != 0) ? 1 : 0; // afstil lyd
                  EnergiModeDelayMin = (SlaveDataModtaget >> 4) * 10; // energidelay: 0..15 min * 10 fra energipanel
                  if(LocalSlaveNr < MAX_PANELOFFSET) PanelOffset[LocalSlaveNr] = 0;
                }
                else
                { // punktsug
                  PrevPanelOffset = PanelOffset[LocalSlaveNr];
                  if(SlaveDataSendt AND(LocalSlaveNr < (System.Setup.Reg.AntalSerPanel + SerPsug949Nbr.rem - System.Setup.Reg.EnergiPanel)) AND(LocalSlaveNr < MAX_PANELOFFSET))
                    PanelOffset[LocalSlaveNr] = (((SlaveDataModtaget & OFFSET_MASK) != 0) /*AND ((SlaveDataModtaget & FLOWALARM_MASK) == 0)*/) ? 1 : 0; // offset fra punktsugpanel hvis ikke flowalarm
                  
                  if(PanelOffset[LocalSlaveNr] > PrevPanelOffset)
                    RumPIRAktiveret = 1; // panel er blevet tændt siden forrige læsning
                  
                  if(!PanelAfstilLydStatus)
                    PanelAfstilLydStatus = ((SlaveDataModtaget & AFSTIL_MASK) != 0) ? 1 : 0; // afstil lyd fra punktsugpanel
                  
                  if(LocalSlaveNr < MAX_MBPSUGALARM)
                  {
                    if(SerPsug949Nbr.rem > 0)
                    { // SN949 type 0 eller 1 online
                      if(LocalSlaveNr < SerPsug949Nbr.rem)
                      {
                        PSMotorFlowAlarm[LocalSlaveNr] = ((SlaveDataModtaget & FLOWALARM_MASK) != 0) ? 1 : 0; // flowalarm fra SN949

                        SerMotorActAirStatus[(IUCode[PSStatus] == Uds) ? 0 : 1] += SlaveReturData[2]; // sum aktuel luftmængde [udsugning, indblæsning]
                        SerMotorSetAirStatus[(IUCode[PSStatus] == Uds) ? 0 : 1] += SlaveReturData[3]; // sum setpunkt luftmængde [udsugning, indblæsning]

                        //MBHoldingRegs.HoldingRegs.SerPsugAlarm[LocalSlaveNr+5] = ((SlaveDataModtaget & FLOWALARM_MASK) != 0 )? 1:0;   // test only
                        if(((LocalSlaveNr * ObjNbrPrSP) + ObjNbrPrSP/*10*/) <= UnitStatus[PSStatus].ObjectNbr)
                        {
                          //MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[PSStatus].StartIdx+(LocalSlaveNr*ObjNbrPrSP)+2] = SlaveReturData[0];  // min luft
                          //MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[PSStatus].StartIdx+(LocalSlaveNr*ObjNbrPrSP)+3] = SlaveReturData[1];  // max luft
                          //MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[PSStatus].StartIdx+(LocalSlaveNr*ObjNbrPrSP)+4] = SlaveReturData[2];  // aktuel luftmængde
                          //MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[PSStatus].StartIdx+(LocalSlaveNr*ObjNbrPrSP)+5] = SlaveReturData[3];  // setpunkt luftmængde
                          //MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[PSStatus].StartIdx+(LocalSlaveNr*ObjNbrPrSP)+6] = SlaveReturData[4];  // spjældstilling
                          //MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[PSStatus].StartIdx+(LocalSlaveNr*ObjNbrPrSP)+7] = SlaveReturData[5];  // differenstryk
                          //MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[PSStatus].StartIdx+(LocalSlaveNr*ObjNbrPrSP)+8] = SlaveReturData[6];  // alarmstatus
                          //MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[PSStatus].StartIdx+(LocalSlaveNr*ObjNbrPrSP)+9] = SlaveReturData[7];  // option                                   }
                          for (LocalIdx = 0; LocalIdx < 8; LocalIdx++)
                            MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[PSStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + LocalIdx + 2] = SlaveReturData[LocalIdx];
                        }
                      }
                    }
                    if((SerPsug949Nbr.quot == 0) OR((SerPsug949Nbr.quot >= 2) AND(LocalSlaveNr < (SerPsug949Nbr.quot - 1)))) // flowalarm fra SN952 eller SN949 (type 0))
                    {
                      //MBHoldingRegs.HoldingRegs.SerPsugAlarm[LocalSlaveNr + 1] = ((SlaveDataModtaget & FLOWALARM_MASK) != 0) ? 1 : 0; // flowalarm fra punktsug
                      if( (SlaveDataModtaget & FLOWALARM_MASK) != 0 )
                      {
                          MBHoldingRegs.HoldingRegs.SerPsugAlarm[LocalSlaveNr + 1] |=  0x0001;
                      }
                      else
                      {
                          MBHoldingRegs.HoldingRegs.SerPsugAlarm[LocalSlaveNr + 1] &= ~0x0001;
                      }
                      
                      if( SW_VER >=4326 )
                      {
                        if( (SlaveDataModtaget & OFFSET_MASK) != 0 )
                        {
                            MBHoldingRegs.HoldingRegs.SerPsugAlarm[LocalSlaveNr + 1] |=  0x0002;
                        }
                        else
                        {
                            MBHoldingRegs.HoldingRegs.SerPsugAlarm[LocalSlaveNr + 1] &= ~0x0002;
                        }
                      }


                    } 
                    else if(LocalSlaveNr >= SerPsug949Nbr.rem) // ingen flowalarm fra SN949 type 1, kun fra SN952 (forskudt))
                    {
                      //MBHoldingRegs.HoldingRegs.SerPsugAlarm[LocalSlaveNr + 1 - SerPsug949Nbr.rem] = ((SlaveDataModtaget & FLOWALARM_MASK) != 0) ? 1 : 0; // flowalarm fra punktsugpanel
                      if( (SlaveDataModtaget & FLOWALARM_MASK) != 0 )
                      {
                          MBHoldingRegs.HoldingRegs.SerPsugAlarm[LocalSlaveNr + 1 - SerPsug949Nbr.rem] |=  0x0001;
                      }
                      else
                      {
                          MBHoldingRegs.HoldingRegs.SerPsugAlarm[LocalSlaveNr + 1 - SerPsug949Nbr.rem] &= ~0x0001;
                      } 
                    
                      if( SW_VER >= 4326 )
                      {
                        if( (SlaveDataModtaget & OFFSET_MASK) != 0 )
                        {
                            MBHoldingRegs.HoldingRegs.SerPsugAlarm[LocalSlaveNr + 1 - SerPsug949Nbr.rem] |=  0x0002;
                        }
                        else
                        {
                            MBHoldingRegs.HoldingRegs.SerPsugAlarm[LocalSlaveNr + 1 - SerPsug949Nbr.rem] &= ~0x0002;
                        }
                      }
                    
                    }
                  }
                  if(!PanelFlowalarmStatus)
                    PanelFlowalarmStatus = ((SlaveDataModtaget & FLOWALARM_MASK) != 0) ? 1 : 0; // flowalarm fra punktsugpanel
                }
              }
              else
                SlaveNr--;
              
              if(++SlaveNr >= (System.Setup.Reg.AntalSerPanel + SerPsug949Nbr.rem + PANEL_START))
              {
                SlaveNr = PANEL_END + 1; // næste gruppe
                SlaveDataSendt = 0;
                PanelFlowalarm = PanelFlowalarmStatus;
                PanelFlowalarmStatus = 0;
                PanelAfstilLyd = PanelAfstilLydStatus;
                PanelAfstilLydStatus = 0;
                if(!PanelAfstilLyd)
                  InitTimer(TIMER_AFSTILTIMEOUT, 180000); // 180 sek. (3 min.)
                if(Timeout(TIMER_AFSTILTIMEOUT))
                  PanelAfstilLyd = 0;
                if(PanelAfstilLyd)
                {
                  AfstilLyd = 1;
                  AfstilBlitzLyd = 1;
                }
              }
              else
              {
                SetLed(LED_ON);
                InitTimer(TIMER_COM, 500);
                OutType = 3;
                if(System.Setup.Reg.EnergiPanel AND(SlaveNr + 1 - PANEL_START == (System.Setup.Reg.AntalSerPanel + SerPsug949Nbr.rem)))
                {
                  PanelData = Aout2UScale / 10; // energipanel -> indblæsning
                  if(PanelData > 105)
                    PanelData = 105;
                }
                else
                {
                  if((SlaveNr - PANEL_START) < SerPsug949Nbr.rem)
                  { // SN949 punktsug
                    //if (System.Setup.Reg.SerPsug949Nbr < 100)
                    if((SerPsug949Nbr.quot == 0) OR((SerPsug949Nbr.quot >= 2) AND((SlaveNr - PANEL_START)<(SerPsug949Nbr.quot - 1))))
                      PanelData = PSAlarmEnable[SlaveNr - PANEL_START]; // type 0: offsetindgange X2/10..37 åbner / lukker spjæld (og adderer offset))
                    else PanelData = PanelOffset[SlaveNr - PANEL_START + SerPsug949Nbr.rem - (SerPsug949Nbr.quot - 1)]; // type 1: SN952 on/off signal åbner / lukker spjæld
                    OutType = 4; // 8 stk. 16 bit værdier
                  }
                  else
                  { // SN947 eller SN952 paneler
                    if(((SlaveNr - PANEL_START) < ((2 * SerPsug949Nbr.rem) - (SerPsug949Nbr.quot - 1))) AND(SerPsug949Nbr.quot > 0)) // type 1 eller blandet type 0 og 1
                      PanelData = (PSMotorFlowAlarm[(SlaveNr - PANEL_START) - SerPsug949Nbr.rem + (SerPsug949Nbr.quot - 1) + System.Setup.Reg.StartSerPanel]) ? 0 : 100; // SN949 flowalarm status
                    else PanelData = Flow[(SlaveNr - PANEL_START) + System.Setup.Reg.StartSerPanel] / 10; // punktsugpanel 947 eller 952 (flowsignal fra 937))
                    if(PanelData > 100)
                      PanelData = 100;
                  }
                }
                PanelCtlBits = 0x00;
                if(PanelAfstilLyd OR AfstilLyd OR StyringAfstilLyd)
                  PanelCtlBits |= PC_AFSTILLYD_MASK;
                if(TavsAlarm)
                  PanelCtlBits |= PC_TAVSALARM_MASK;
                if(DoorOpenR1)
                  PanelCtlBits |= PC_DOOROPEN_MASK;
                if(EnergiMode OR MBEnergiMode /*OR !MBDrift*/)
                {
                  PanelData += ENERGY_MODE;
                  PanelCtlBits |= PC_ENERGYMODE_MASK;
                }
                if(System.Setup.Reg.Ver1020SerPanel)
                  PcRxCtl(SlaveNr, PanelData, PanelCtlBits, OutType, 0);
                else // Panelsw. < 10.20
                  PcRxMsgData16(SlaveNr, PanelData);
                SlaveDataSendt = 1;
                CommCycleNo++;
                SlaveDataModtaget = 0;
                SetLed(LED_OFF);
              }
                    
              MBDriftMaskVar = 1 << LocalSlaveNr;
              
              if( (System.Setup.Reg.MBHDriftMaskReg & MBDriftMaskVar) && ( LocalSlaveNr < 16) ) // 16 er MBHDriftMaskReg på 16 bit
              {
                if(PanelOffset[LocalSlaveNr] == 1 )
                {
                  PanelDriftVar |= MBDriftMaskVar;
                }
                else
                {
                  PanelDriftVar &= ~MBDriftMaskVar;
                }
              }
            }
          } // slut håndtering af serielle punktsugpaneler
          else
            SlaveNr = PANEL_END + 1; // næste gruppe
          break;
          
          
          
        case ALARMPANEL_START ... ALARMPANEL_END: // 76 ... 79:
          if(System.Setup.Reg.AntalSerAlarmPanel > 0)
          { // alarmpanel (SN955)
            if(!PCSetupMode AND Timeout(TIMER_PU_DELAY) AND(Timeout(TIMER_COM) OR SlaveDataModtaget))
            {
              if(SlaveDataSendt)
              {
                if(!SlaveDataModtaget)
                {
                  //if (!ComError) ComError = 1;
                  //if (!MBHoldingRegs.HoldingRegs.CommErrorAdr) MBHoldingRegs.HoldingRegs.CommErrorAdr = SlaveNr;
                  SetComError(SlaveNr);
                }
                if((SlaveNr - ALARMPANEL_START) < System.Setup.Reg.AntalSerAlarmPanel)
                {
                  //MBHoldingRegs.HoldingRegs.Dummy308[(SlaveNr-ALARMPANEL_START)] = ComBuf[0].PcRcvCtlRet.OutData[0];
                  //MBHoldingRegs.HoldingRegs.Dummy308[(SlaveNr-ALARMPANEL_START)+1] = ComBuf[0].PcRcvCtlRet.OutData[1];
                  //MBHoldingRegs.HoldingRegs.Dummy310[(SlaveNr-ALARMPANEL_START)+0] = ComBuf[0].PcRcvCtlRet.Hdr.SrcAdr;
                  //MBHoldingRegs.HoldingRegs.Dummy310[/*(SlaveNr-ALARMPANEL_START)+1*/ 0] = ComBuf[0].PcRcvCtlRet.Hdr.Cmd;
                }
                if(!DataEnd)
                  SlaveNr--;
              }
              else SlaveNr--;
              if(++SlaveNr >= (ALARMPANEL_START + System.Setup.Reg.AntalSerAlarmPanel))
              {
                SlaveNr = ALARMPANEL_END + 1; // næste gruppe
                SlaveDataSendt = 0;
                ControllerNo = 1;
                ControllerCh = 0;
                DataEnd = 0;
                PanelBufAdr = 1;
              }
              else
              {
                SetLed(LED_ON);
                InitTimer(TIMER_COM, 500);
                DataEnd = 0;

                if(SerPsugDataEnd)
                {
                  while (((MBHoldingRegs.HoldingRegs.SystemDetails[((ControllerNo - 1)*32)+(ControllerCh * 8) + 0] BITAND TYPE_MASK) == 0) OR
                    ((MBHoldingRegs.HoldingRegs.SystemDetails[((ControllerNo - 1)*32)+(ControllerCh * 8) + 0] BITAND TYPE_MASK) > 9))
                  {
                    if(++ControllerCh > 3)
                    {
                      ControllerCh = 0;
                      if(++ControllerNo > (System.Setup.Reg.AntalSerStyring + 2)) // antal serielt forbundne styringer + 2 sæt (8 stk.) kanaler på sumboks
                      {
                        ControllerNo = 1;
                        DataEnd = 1;
                        break;
                      }
                    }
                  }
                }

                AlmPanelData[0] = MBHoldingRegs.HoldingRegs.SystemDetails[((ControllerNo - 1)*32)+(ControllerCh * 8) + 0]; // type
                if(AlmPanelData[0] < 0)
                  AlmPanelData[0] = 0;
                //if (AlmPanelData[0] > 6)
                //    AlmPanelData[0] = 6;

                AlmPanelData[1] = (ControllerNo * 10) + ControllerCh + 1; // ID

                if((AlmPanelData[0] BITAND TYPE_MASK) == 8)
                { // ser. punktsug
                  if(SerPsugIdx < MAX_MBPSUGALARM)
                  {
                    if(MBHoldingRegs.HoldingRegs.SerPsugAlarm[SerPsugIdx + 1])
                      AlmPanelData[4] = 11; // flowalarm fra punktsugpanel
                    else AlmPanelData[4] = 0;
                  }
                  else AlmPanelData[4] = 0; // ingen alarmdata fra ser. punktsugpanel.
                }
                else AlmPanelData[4] = MBHoldingRegs.HoldingRegs.SystemDetails[((ControllerNo - 1)*32)+(ControllerCh * 8) + 2]; // fejlkode (ikke ser. punktsug))

                if(AlmPanelData[4] < 0)
                  AlmPanelData[4] = 0;
                if(AlmPanelData[4] > 14)
                  AlmPanelData[4] = 14;
                if((AlmPanelData[4] > 1) AND(AlmPanelData[4] < 10))
                  AlmPanelData[4] = 0;

                BagtrykAlarm = 0;
                switch (AlmPanelData[0] BITAND TYPE_MASK)
                {
                  case 1: // stinkskab
                    Line3Idx = 3;
                    switch (AlmPanelData[4])
                    {
                      case 0: case 11:
                        Line4Idx = 4;
                        break;
                      case 13:
                        Line4Idx = 4;
                        BagtrykAlarm = 1;
                        break;
                      case 12: case 14:
                        Line4Idx = 7;
                        break;
                    }
                    break;
                  case 2: // punktsug
                    Line3Idx = 3;
                    Line4Idx = 4;
                    break;
                  case 3: // kemiskab
                    Line3Idx = 4; // tom linie
                    Line4Idx = 4;
                    break;
                  case 4: // LAF
                    Line3Idx = 3;
                    Line4Idx = 3; // tom linie
                    break;
                  case 5: // trykstyring
                    Line3Idx = 4;
                    Line4Idx = 7; // ver 4.113: ændret fra 5 til 7
                    break;
                  case 6: // ATS
                    Line3Idx = 3;
                    Line4Idx = 4;
                    break;
                  case 7: // brandspjæld overvågning - anvendes ikke !
                    Line3Idx = 3;
                    Line4Idx = 4;
                    break;
                  case 8: // ser. punktsug
                    Line3Idx = 3;
                    Line4Idx = 4;
                    break;
                  case 9: // gasdetektor
                    Line3Idx = 4;
                    Line4Idx = 4;
                    break;
                  default:
                    Line3Idx = 3;
                    Line4Idx = 4;
                }

                if((AlmPanelData[0] BITAND TYPE_MASK) == 8)
                { // ser. punktsug
                  if(SerPsugIdx < 50) // NB! 955 ver. 1.1200, max antal enheder der kan vises er 30  !!!
                  {
                    if(PanelOffset[SerPsugIdx])
                      AlmPanelData[2] = 1; // punktsugpanel er tændt
                    else AlmPanelData[2] = 0;
                  }
                  else AlmPanelData[2] = 0; // ingen data fra ser. punktsugpanel.
                }
                else AlmPanelData[2] = MBHoldingRegs.HoldingRegs.SystemDetails[((ControllerNo - 1)*32)+(ControllerCh * 8) + Line3Idx];
                if(Line3Idx == 3)
                {
                  AlmPanelData[2] += 10001;
                  if(AlmPanelData[2] > 10003)
                    AlmPanelData[2] = 10003;
                }
                else if((AlmPanelData[0] BITAND TYPE_MASK) == 9) // gasdetektor
                {
                  AlmPanelData[2] += 11000;
                  if(AlmPanelData[2] > 11004)
                    AlmPanelData[2] = 11004;
                }
                if((AlmPanelData[0] BITAND TYPE_MASK) == 8)
                { // ser. punktsug
                  if(SerPsugIdx < MAX_MBPSUGALARM)
                  {
                    if((MBHoldingRegs.HoldingRegs.SerPsugAlarm[SerPsugIdx + 1]) OR !PanelOffset[SerPsugIdx])
                      AlmPanelData[3] = 0; // flowalarm fra punktsugpanel
                    else AlmPanelData[3] = 1000;
                  }
                  else AlmPanelData[3] = -1; // ingen data fra ser. punktsugpanel.
                  AlmPanelData[0] = (AlmPanelData[0] BITAND(BITINVERT TYPE_MASK)) + 2; // type ændres til 2 (punktsug))
                  if(++SerPsugIdx >= (System.Setup.Reg.AntalSerPanel - System.Setup.Reg.EnergiPanel))
                    SerPsugDataEnd = 1;
                  else SerPsugDataEnd = 0;
                }
                else AlmPanelData[3] = MBHoldingRegs.HoldingRegs.SystemDetails[((ControllerNo - 1)*32)+(ControllerCh * 8) + Line4Idx];
                if((AlmPanelData[0] BITAND TYPE_MASK) == 9) // gasdetektor
                {
                  AlmPanelData[3] += 12000;
                  if(AlmPanelData[3] > 12004)
                    AlmPanelData[3] = 12004;
                }
                else if(BagtrykAlarm)
                  AlmPanelData[3] = 0;

                AlmPanelDataAdr = PanelBufAdr;
                AlmPanelDataCnt = 5;
                PanelCtlBits = 0x00;
                if(!DataEnd)
                {
                  PcRxMltCtl(SlaveNr, AlmPanelDataAdr, AlmPanelDataCnt, &AlmPanelData, PanelCtlBits, 3);
                  CommCycleNo++;
                  SlaveDataSendt = 1;
                  SlaveDataModtaget = 0;
                  PanelBufAdr++;

                  if(SerPsugDataEnd)
                  {
                    if(++ControllerCh > 3)
                    {
                      ControllerCh = 0;
                      if(++ControllerNo > (System.Setup.Reg.AntalSerStyring + 2)) // antal serielt forbundne styringer + 2 sæt (8 stk.) kanaler på sumboks
                      {
                        ControllerNo = 1;
                        DataEnd = 1;
                      }
                    }
                  }
                }
                else
                {
                  DataEnd = 0;
                  SlaveDataSendt = 0;
                  PanelBufAdr = 1;
                  SlaveNr = ALARMPANEL_END + 1; // næste gruppe
                }
                SetLed(LED_OFF);
              }
            }
          }
          else
            SlaveNr = ALARMPANEL_END + 1; // næste gruppe
          break;
        case TRYKVISNING_START ... TRYKVISNING_END: // 80 ... 89: //Danotek
          if(System.Setup.Reg.AntalSerTrykVisning > 0) //Reg 147
          { // trykvisning (SN947 / SN952)
            if(!PCSetupMode AND Timeout(TIMER_PU_DELAY) AND(Timeout(TIMER_COM) OR SlaveDataModtaget))
            { // PC comm. ikke aktuel og ser. paneler tilsluttet
              if(SlaveDataSendt)
              {
                if(!SlaveDataModtaget)
                  SetComError(SlaveNr);
                else
                {
                  if(!PanelAfstilLydStatus)
                    PanelAfstilLydStatus = ((SlaveDataModtaget & AFSTIL_MASK) != 0) ? 1 : 0; // afstil lyd fra trykvisningspanel
                  //if (!PanelFlowalarmStatus)
                  //    PanelFlowalarmStatus = ((SlaveDataModtaget & FLOWALARM_MASK) != 0 )? 1:0;	// flowalarm fra trykvisningspanel
                  TrykSetpunktTrykvisning = SlaveReturData[1]; // Setpunkt
                }
              }
              else
                SlaveNr--;
              if(++SlaveNr >= (System.Setup.Reg.AntalSerTrykVisning + TRYKVISNING_START))
              {
                SlaveNr = TRYKVISNING_END + 1; // næste gruppe
                SlaveDataSendt = 0;
                //PanelFlowalarm = PanelFlowalarmStatus;
                //PanelFlowalarmStatus = 0;
                //PanelAfstilLyd = PanelAfstilLydStatus;
                //PanelAfstilLydStatus = 0;
                //if (!PanelAfstilLyd)
                //    InitTimer(TIMER_AFSTILTIMEOUT, 180000);	// 180 sek. (3 min.)
                //if (Timeout(TIMER_AFSTILTIMEOUT))
                //    PanelAfstilLyd = 0;
                //if (PanelAfstilLyd)
                //  {
                //    AfstilLyd = 1;
                //    AfstilBlitzLyd = 1;
                //  }
              }
              else
              {
                SetLed(LED_ON);
                InitTimer(TIMER_COM, 500);

                if((Rum1TrykSetp_Shadow == 0) && (TrykSetpunktTrykvisning < 0))
                  PanelData = -MBHoldingRegs.HoldingRegs.TrykLab; //Modbus register 202 Er skaleret med faktor 10 (100.1 pascal bliver sendt som 1001))
                else
                  PanelData = MBHoldingRegs.HoldingRegs.TrykLab;

                PanelCtlBits = 0x00;

                if(PanelAfstilLyd OR AfstilLyd OR StyringAfstilLyd)
                  PanelCtlBits |= PC_AFSTILLYD_MASK;
                if(TavsAlarm)
                  PanelCtlBits |= PC_TAVSALARM_MASK;
                if(DoorOpenR1)
                  PanelCtlBits |= PC_DOOROPEN_MASK;
                //if (EnergiMode OR MBEnergiMode /*OR !MBDrift*/)
                //  {
                //    PanelData += ENERGY_MODE;
                //    PanelCtlBits |= PC_ENERGYMODE_MASK;
                //  }                        
                PcRxCtl(SlaveNr, PanelData, PanelCtlBits, 3, 0);

                SlaveDataSendt = 1;
                CommCycleNo++;
                SlaveDataModtaget = 0;
                SetLed(LED_OFF);
              }
            }
          } // slut håndtering af serielle trykvisningspaneler
          else
            SlaveNr = TRYKVISNING_END + 1; // næste gruppe
          break;
        case TRYKREG_START ... TRYKREG_END: // 90 ... 99:
          if(System.Setup.Reg.TSAntalSP/*AntalSerTrykStyring*/ > 0)
          { // trykreguleringsenheder (SN949)
            if(!PCSetupMode AND Timeout(TIMER_PU_DELAY) AND(Timeout(TIMER_COM) OR SlaveDataModtaget))
            {
              LocalSlaveNr = SlaveNr - TRYKREG_START;
              if(SlaveDataSendt)
              {
                if(!SlaveDataModtaget)
                {
                  SetComError(SlaveNr);
                }
                if(LocalSlaveNr < System.Setup.Reg.TSAntalSP)
                {
                  SerMotorActAirStatus[(IUCode[TSSPStatus] == Uds) ? 0 : 1] += SlaveReturData[2]; // sum aktuel luftmængde [udsugning, indblæsning]
                  SerMotorSetAirStatus[(IUCode[TSSPStatus] == Uds) ? 0 : 1] += SlaveReturData[3]; // sum setpunkt luftmængde [udsugning, indblæsning]

                  if(((LocalSlaveNr * ObjNbrPrSP) + ObjNbrPrSP/*10*/) <= UnitStatus[TSSPStatus].ObjectNbr)
                  {
                    for (LocalIdx = 0; LocalIdx < 8; LocalIdx++)
                      MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[TSSPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + LocalIdx + 2] = SlaveReturData[LocalIdx];
                  }
                  //MBHoldingRegs.HoldingRegs.MotorPosRumsug = SlaveReturData[5];    // Spjældstilling A2 rumsug ( MB 209 )
                  if(!SerMotorAlarmStatus)
                    SerMotorAlarmStatus = ((SlaveReturData[0] & (int) MOTORALARM_MASK) != 0) ? 1 : 0; // alarm fra motor
                }
              }
              else SlaveNr--;
              if(++SlaveNr >= (TRYKREG_START + System.Setup.Reg.TSAntalSP))
              {
                SlaveNr = TRYKREG_END + 1; // næste gruppe
                SlaveDataSendt = 0;
              }
              else
              {
                SetLed(LED_ON);
                InitTimer(TIMER_COM, 500);
                //PanelData = MBHoldingRegs.HoldingRegs.Rum2080_0[SlaveNr-TRYKREG_START];
                if((Rum1TrykSetp_Shadow > 1) OR(Rum1TrykSetp_Shadow < -1))
                  PanelData = abs(Rum1TrykSetp_Shadow); // (reg. 125) 0..1000 / 0..100,0 Pa
                else
                  PanelData = (int) (((long) Ain[SETP1_IDX] * System.Setup.Reg.Rum2TrykSetp) / 1000); // klm. 14  (0..10V / 0..1000 / 0..100,0 Pa)

                if(PanelData < 0)
                  PanelData = 0;
                if(PanelData > 1000)
                  PanelData = 1000;
                PanelCtlBits = DoorClosed;
                PcRxCtl(SlaveNr, PanelData, PanelCtlBits, 4, 0);
                CommCycleNo++;
                SlaveDataSendt = 1;
                SlaveDataModtaget = 0;
                SetLed(LED_OFF);
              }
            }
          }
          else
            SlaveNr = TRYKREG_END + 1; // næste gruppe
          break;
        case VENTILA1_START ... VENTILA1_END: // 100..109:
          if(System.Setup.Reg.A1AntalSP > 0)
          { // 
            if(!PCSetupMode AND Timeout(TIMER_PU_DELAY) AND(Timeout(TIMER_COM) OR SlaveDataModtaget))
            {
              LocalSlaveNr = SlaveNr - VENTILA1_START;
              if(SlaveDataSendt)
              {
                if(!SlaveDataModtaget)
                {
                  SetComError(SlaveNr);
                }
                if(LocalSlaveNr < System.Setup.Reg.A1AntalSP)
                {
                  SerMotorActAirStatus[(IUCode[A1SPStatus] == Uds) ? 0 : 1] += SlaveReturData[2]; // sum aktuel luftmængde [udsugning, indblæsning]
                  SerMotorSetAirStatus[(IUCode[A1SPStatus] == Uds) ? 0 : 1] += SlaveReturData[3]; // sum setpunkt luftmængde [udsugning, indblæsning]

                  if(((LocalSlaveNr * ObjNbrPrSP) + ObjNbrPrSP/*10*/) <= UnitStatus[A1SPStatus].ObjectNbr)
                  {
                    for (LocalIdx = 0; LocalIdx < 8; LocalIdx++)
                      if(LocalIdx == 0) // min luft
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A1SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + LocalIdx + 2] = (SlaveReturData[0])/* * ((float)Setup.MinAout0/100)*/;
                      else if(LocalIdx == 1) // max luft
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A1SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + LocalIdx + 2] = (SlaveReturData[1])/* * ((float)Setup.MaxAout0/100)*/;
                      else // idx 2..8
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A1SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + LocalIdx + 2] = SlaveReturData[LocalIdx];
                  }
                  // MOD bus reg #209 bruges ikke længere her. Brugt til ny funktion
                  //MBHoldingRegs.HoldingRegs.MotorPosRumsug = SlaveReturData[4]; // Spjældstilling A2 rumsug ( MB 209 )
                  if(!SerMotorAlarmStatus)
                    SerMotorAlarmStatus = ((SlaveReturData[0] & (int) MOTORALARM_MASK) != 0) ? 1 : 0; // alarm fra motor
                }
              }
              else SlaveNr--;
              if(++SlaveNr >= (VENTILA1_START + System.Setup.Reg.A1AntalSP))
              {
                SlaveNr = VENTILA1_END + 1; // næste gruppe
                SlaveDataSendt = 0;
              }
              else
              {
                SetLed(LED_ON);
                InitTimer(TIMER_COM, 500);
                //PanelData = MBHoldingRegs.HoldingRegs.Rum2080_0[SlaveNr-TRYKREG_START];
                PanelData = (int) ((float) Aout0 * 1000 / AIO_FS10V + 0.5);
                //PanelData = 100;
                if(PanelData < 0)
                  PanelData = 0;
                if(PanelData > 1000)
                  PanelData = 1000;
                PanelCtlBits = DoorClosed;
                PcRxCtl(SlaveNr, PanelData, PanelCtlBits, 4, 0);
                CommCycleNo++;
                SlaveDataSendt = 1;
                SlaveDataModtaget = 0;
                SetLed(LED_OFF);
              }
            }
          }
          else
            SlaveNr = VENTILA1_END + 1; // næste gruppe
          break;
        case VENTILA2_START ... VENTILA2_END: // 110..119:
          if(System.Setup.Reg.A2AntalSP > 0)
          { // 
            if(!PCSetupMode AND Timeout(TIMER_PU_DELAY) AND(Timeout(TIMER_COM) OR SlaveDataModtaget))
            {
              LocalSlaveNr = SlaveNr - VENTILA2_START;
              if(SlaveDataSendt)
              {
                if(!SlaveDataModtaget)
                {
                  SetComError(SlaveNr);
                }
                if(LocalSlaveNr < System.Setup.Reg.A2AntalSP)
                {
                  SerMotorActAirStatus[(IUCode[A2SPStatus] == Uds) ? 0 : 1] += SlaveReturData[2]; // sum aktuel luftmængde [udsugning, indblæsning]
                  SerMotorSetAirStatus[(IUCode[A2SPStatus] == Uds) ? 0 : 1] += SlaveReturData[3]; // sum setpunkt luftmængde [udsugning, indblæsning]

                  if(((LocalSlaveNr * ObjNbrPrSP) + ObjNbrPrSP/*10*/) <= UnitStatus[A2SPStatus].ObjectNbr)
                  {
                    for (LocalIdx = 0; LocalIdx < 8; LocalIdx++)
                      if(LocalIdx == 0) // min luft
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A2SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + LocalIdx + 2] = (SlaveReturData[0])/* * ((float)Setup.MinAout1A/100)*/;
                      else if(LocalIdx == 1) // max luft
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A2SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + LocalIdx + 2] = (SlaveReturData[1])/* * ((float)Setup.MaxAout1A/100)*/;
                      else // idx 2..8
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A2SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + LocalIdx + 2] = SlaveReturData[LocalIdx];
                  }
                  // MOD bus reg #209 bruges ikke længere her. Brugt til ny funktion
                  // MBHoldingRegs.HoldingRegs.MotorPosRumsug = SlaveReturData[4]; // Spjældstilling A2 rumsug ( MB 209 )
                  TrykLab_SidsteSerielVaerdi = SlaveReturData[5]; // Tryk fra motor i 1/100 (LV494 sw < 330) eller 1/1000 (LV494 sw >= 330)
                  if(abs(System.Setup.Reg.Rum1LuftSetp) < 99) // reg. 126
                  {
                    TrykLab_SidsteSerielVaerdi = TrykLab_SidsteSerielVaerdi * 10; // Tryk i 1/100 -> 1/1000
                  }
                  TrykLab_SidsteSerielVaerdi += System.Setup.Reg.TrykFunk; // Forskydning fjernes, da motor sender et tryk der er forskudt
                  
//                  TrykLab_SidsteSerielVaerdi = SlaveReturData[5] + System.Setup.Reg.TrykFunk; // Tryk i lab i 1/1000 fra motor . Forskydning fjernes, da motor sender et tryk der er forskudt

                  if(!SerMotorAlarmStatus)
                    SerMotorAlarmStatus = ((SlaveReturData[0] & (int) MOTORALARM_MASK) != 0) ? 1 : 0; // alarm fra motor
                }
              }
              else SlaveNr--;
              if(++SlaveNr >= (VENTILA2_START + System.Setup.Reg.A2AntalSP))
              {
                SlaveNr = VENTILA2_END + 1; // næste gruppe
                SlaveDataSendt = 0;
              }
              else
              {
                SetLed(LED_ON);
                InitTimer(TIMER_COM, 500);

                if(System.Setup.Reg.AntalSerTrykVisning > 0)
                {
                  if((Rum1TrykSetp_Shadow > 1) OR(Rum1TrykSetp_Shadow < -1)) // 
                    PanelData = abs(Rum1TrykSetp_Shadow);
                  else
                    PanelData = abs(TrykSetpunktTrykvisning);
                }
                else
                {
                  PanelData = (int) ((float) Aout1 * 1000 / AIO_FS10V + 0.5);
                  if(PanelData < 0)
                    PanelData = 0;
                  if(PanelData > 1000)
                    PanelData = 1000;
                }
                PanelCtlBits = DoorClosed;
                PcRxCtl(SlaveNr, PanelData, PanelCtlBits, 4, 0);
                CommCycleNo++;
                SlaveDataSendt = 1;
                SlaveDataModtaget = 0;
                SetLed(LED_OFF);
              }
            }
          }
          else
            SlaveNr = VENTILA2_END + 1; // næste gruppe
          break;
        case VENTILA3_START ... VENTILA3_END: // 120... 129:
          if(System.Setup.Reg.A3AntalSP/*AntalSerTrykStyring*/ > 0)
          { // spjældstyringer (SN949)
            if(!PCSetupMode AND Timeout(TIMER_PU_DELAY) AND(Timeout(TIMER_COM) OR SlaveDataModtaget))
            {
              LocalSlaveNr = SlaveNr - VENTILA3_START;
              if(SlaveDataSendt)
              {
                if(!SlaveDataModtaget)
                {
                  SetComError(SlaveNr);
                }
                if(LocalSlaveNr < System.Setup.Reg.A3AntalSP)
                {
                  SerMotorActAirStatus[(IUCode[A3SPStatus] == Uds) ? 0 : 1] += SlaveReturData[2]; // sum aktuel luftmængde [udsugning, indblæsning]
                  SerMotorSetAirStatus[(IUCode[A3SPStatus] == Uds) ? 0 : 1] += SlaveReturData[3]; // sum setpunkt luftmængde [udsugning, indblæsning]

                  if(((LocalSlaveNr * ObjNbrPrSP) + ObjNbrPrSP/*10*/) <= UnitStatus[A3SPStatus].ObjectNbr)
                  {
                    for (LocalIdx = 0; LocalIdx < 8; LocalIdx++)
                      if(LocalIdx == 0) // min luft
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A3SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + LocalIdx + 2] = (SlaveReturData[0])/* * ((float)Setup.MinAout2/100)*/;
                      else if(LocalIdx == 1) // max luft
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A3SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + LocalIdx + 2] = (SlaveReturData[1])/* * ((float)Setup.MaxAout2/100)*/;
                      else // idx 2..8
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A3SPStatus].StartIdx + (LocalSlaveNr * ObjNbrPrSP) + LocalIdx + 2] = SlaveReturData[LocalIdx];
                  }
// MB reg "207 brugt til anden funktion 250821/JA                  MBHoldingRegs.HoldingRegs.MotorposIndblLab = SlaveReturData[5]; // Spjældstilling indblæsning ( MB 207 )
                  if(!SerMotorAlarmStatus)
                    SerMotorAlarmStatus = ((SlaveReturData[0] & (int) MOTORALARM_MASK) != 0) ? 1 : 0; // alarm fra motor
                }
              }
              else SlaveNr--;
              if(++SlaveNr >= (VENTILA3_START + System.Setup.Reg.A3AntalSP))
              {
                SlaveNr = VENTILA3_END + 1; // næste gruppe
                SlaveDataSendt = 0;
              }
              else
              {
                SetLed(LED_ON);
                InitTimer(TIMER_COM, 500);
                //PanelData = MBHoldingRegs.HoldingRegs.Rum2080_0[SlaveNr-TRYKREG_START];
                PanelData = (int) ((float) Aout2 * 1000 / AIO_FS10V + 0.5);
                //PanelData = 100;
                if(PanelData < 0)
                  PanelData = 0;
                if(PanelData > 1000)
                  PanelData = 1000;
                PanelCtlBits = DoorClosed;
                PcRxCtl(SlaveNr, PanelData, PanelCtlBits, 4, 0);
                CommCycleNo++;
                SlaveDataSendt = 1;
                SlaveDataModtaget = 0;
                SetLed(LED_OFF);
              }
            }
          }
          else
            SlaveNr = VENTILA3_END + 1; // næste gruppe
          break;
        case VENTILA4_START ... VENTILA4_END: // 130 ... 139:
          if((System.Setup.Reg.A4AntalSP > 0) AND(System.Setup.Reg.A4AntalSP > System.Setup.Reg.AntalSerStyring))
          { // spjældstyringer (SN949) på sumboks
            if(!PCSetupMode AND Timeout(TIMER_PU_DELAY) AND(Timeout(TIMER_COM) OR SlaveDataModtaget))
            {
              LocalSlaveNr = SlaveNr - VENTILA4_START;
              if(SlaveDataSendt)
              {
                if(!SlaveDataModtaget)
                {
                  SetComError(SlaveNr);
                }
                if(LocalSlaveNr < System.Setup.Reg.A4AntalSP)
                {
                  SerMotorActAirStatus[(IUCode[A4SPStatus] == Uds) ? 0 : 1] += SlaveReturData[2]; // sum aktuel luftmængde [udsugning, indblæsning]
                  SerMotorSetAirStatus[(IUCode[A4SPStatus] == Uds) ? 0 : 1] += SlaveReturData[3]; // sum setpunkt luftmængde [udsugning, indblæsning]

                  if(((LocalSlaveNr * ObjNbrPrSP) + ObjNbrPrSP/*10*/) <= UnitStatus[A4SPStatus].ObjectNbr)
                  {
                    for (LocalIdx = 0; LocalIdx < 8; LocalIdx++)
                      if(LocalIdx == 0) // min luft
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + ((LocalSlaveNr + System.Setup.Reg.AntalSerStyring) * ObjNbrPrSP) + LocalIdx + 2] = (SlaveReturData[0])/* * ((float)Setup.MinAout3/100)*/;
                      else if(LocalIdx == 1) // max luft
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + ((LocalSlaveNr + System.Setup.Reg.AntalSerStyring) * ObjNbrPrSP) + LocalIdx + 2] = (SlaveReturData[1])/* * ((float)Setup.MaxAout3/100)*/;
                      else // idx 2..8
                        MBHoldingRegs.HoldingRegs.MBReg500[UnitStatus[A4SPStatus].StartIdx + ((LocalSlaveNr + System.Setup.Reg.AntalSerStyring) * ObjNbrPrSP) + LocalIdx + 2] = SlaveReturData[LocalIdx];
                  }
                  MBHoldingRegs.HoldingRegs.MotorposUdsug = SlaveReturData[5]; // Spjældstilling udsugning ( MB 113 )
                  if(!SerMotorAlarmStatus) SerMotorAlarmStatus = ((SlaveReturData[0] & (int) MOTORALARM_MASK) != 0) ? 1 : 0; // alarm fra motor
                }
              }
              else SlaveNr--;
              if(++SlaveNr >= (VENTILA4_START + (System.Setup.Reg.A4AntalSP - System.Setup.Reg.AntalSerStyring)))
              {
                SlaveNr = 1; // forfra med første gruppe
                SlaveDataSendt = 0;
                SerMotorAlarm = SerMotorAlarmStatus;
                SerMotorAlarmStatus = 0;
                MBHoldingRegs.HoldingRegs.Dummy426 = SerMotorActAirStatus[0]; // udsugning aktuel luft
                MBHoldingRegs.HoldingRegs.Dummy427 = SerMotorActAirStatus[1]; // indblæsning aktuel luft
                SerMotorActAirStatus[0] = 0;
                SerMotorActAirStatus[1] = 0;
                MBHoldingRegs.HoldingRegs.Dummy428 = SerMotorSetAirStatus[0]; // udsugning setpunkt luft
                MBHoldingRegs.HoldingRegs.Dummy429 = SerMotorSetAirStatus[1]; // indblæsning setpunkt luft
                SerMotorSetAirStatus[0] = 0;
                SerMotorSetAirStatus[1] = 0;
                //SerStyringAlarm = SerStyringAlarmStatus;
                //SerStyringAlarmStatus = 0;
                SerStyringDrift = SerStyringDriftStatus;
                SerStyringDriftStatus = 0;
                DriftGlobal = DriftGlobalStatus;
                DriftGlobalStatus = 0;
                MBHoldingRegs.HoldingRegs.CommError = ComError;
                ComError = 0;
              }
              else
              {
                SetLed(LED_ON);
                InitTimer(TIMER_COM, 500);
                PanelData = (int) ((float) Aout3 * 1000 / AIO_FS10V + 0.5);
                if(PanelData < 0)
                  PanelData = 0;
                if(PanelData > 1000)
                  PanelData = 1000;
                PanelCtlBits = 0x00;
                PcRxCtl(SlaveNr, PanelData, PanelCtlBits, 4, 0);
                CommCycleNo++;
                SlaveDataSendt = 1;
                SlaveDataModtaget = 0;
                SetLed(LED_OFF);
              }
            }
          }
          else
          {
            SlaveNr = 1; // forfra med 1. gruppe
            SerMotorAlarm = SerMotorAlarmStatus;
            SerMotorAlarmStatus = 0;
            MBHoldingRegs.HoldingRegs.Dummy426 = SerMotorActAirStatus[0]; // udsugning aktuel luft
            MBHoldingRegs.HoldingRegs.Dummy427 = SerMotorActAirStatus[1]; // indblæsning aktuel luft
            SerMotorActAirStatus[0] = 0;
            SerMotorActAirStatus[1] = 0;
            MBHoldingRegs.HoldingRegs.Dummy428 = SerMotorSetAirStatus[0]; // udsugning setpunkt luft
            MBHoldingRegs.HoldingRegs.Dummy429 = SerMotorSetAirStatus[1]; // indblæsning setpunkt luft
            SerMotorSetAirStatus[0] = 0;
            SerMotorSetAirStatus[1] = 0;
            SerStyringAlarm = SerStyringAlarmStatus;
            SerStyringAlarmStatus = 0;
            SerStyringDrift = SerStyringDriftStatus;
            SerStyringDriftStatus = 0;
            DriftGlobal = DriftGlobalStatus;
            DriftGlobalStatus = 0;
            SerPsugIdx = 0;
            SerPsugDataEnd = 1;

            MBHoldingRegs.HoldingRegs.CommError = ComError;
            ComError = 0;
          }
          break;
        default:
          SlaveNr = 1; // forfra med 1. gruppe
          SlaveDataSendt = 0;
          SerPsugIdx = 0;
          SerPsugDataEnd = 1;
          break;
      } // switch SlaveNr

      // Opdater evt. offset og alarm for punktsugspaneler:
      Bus_MaskVar = 0x0001;
     
      if(System.Setup.Reg.AntalSerPanel > 0)
      {
        for (Idx = SerPsug949Nbr.rem; Idx < (System.Setup.Reg.AntalSerPanel + SerPsug949Nbr.rem); Idx++)
        {
          if(PanelOffset[Idx] == 1)
          {
            if(System.Setup.Reg.BusSignalMask & Bus_MaskVar)
            {
              OffsetAktiveret = 1; //done
            }
            PsugAddOffset(Idx + System.Setup.Reg.StartSerPanel - SerPsug949Nbr.rem);
             
            
            // DT-003
            //DriftLokal = 1;

          }
       
          if(Bus_MaskVar < 0x8000)
          {
            Bus_MaskVar = (Bus_MaskVar << 1);
          }
        }
        if(PanelFlowalarm)
        {
          if((System.Setup.Reg.AlarmRel == ALARMREL_FLOW) OR(System.Setup.Reg.AlarmRel == ALARMREL_FLOW_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL_INV))
            PanelAlarmRel = 1;
        }
      }
      // Opdater evt. alarm fra div. spjældmotorer:
      if(!MotorAlarm)
        MotorAlarm = SerMotorAlarm;

    } // slut mastermode funktioner




    /* Check Flowoffset og flowalarm:
    -------------------------------------------------------------------------------*/
    if(System.Setup.Reg.FlowModul8Ch)
    {
      if((System.Setup.Reg.AntalFlowOffset >= MAX_FLOWCH8) OR(System.Setup.Reg.PanelEnable == 4))
      {
        FlowOffsetStart = 0; // første flowinput anvendes også til offset
        FlowOffsetSlut = System.Setup.Reg.AntalFlowOffset;
      }
      else
      {
        FlowOffsetStart = 1; // første flowinput anvendes ikke til offset
        FlowOffsetSlut = System.Setup.Reg.AntalFlowOffset + 1;
      }
    }
    else
    {
      if((System.Setup.Reg.AntalFlowOffset >= MAX_FLOWCH) OR(System.Setup.Reg.PanelEnable == 4))
      {
        FlowOffsetStart = 0; // første flowinput anvendes også til offset
        FlowOffsetSlut = System.Setup.Reg.AntalFlowOffset;
      }
      else
      {
        FlowOffsetStart = 1; // første flowinput anvendes ikke til offset
        FlowOffsetSlut = System.Setup.Reg.AntalFlowOffset + 1;
      }
    }


    // Flowoffset: (offsetgrænse 0..9 -> 0..90)
    // Registerdata:  (eks.) 320 -> offsetgrænse: 30, alarmgrænse: 20
    // Alarm enables når flowsignal har været over offsetgrænse.
    //-----------------------------------------------------------------------
    OffsetDinAdj = FlowOffsetStart;
    if(System.Setup.Reg.OffsetDinEnable == 2)
      OffsetDinAdj = 0;

    for (Idx = 0; Idx < 8; Idx++)
      FlowOffset[Idx] = 0;
    for (Idx = FlowOffsetStart; Idx < FlowOffsetSlut; Idx++)
      if(Flow[Idx] > (((long) ((System.Setup.Reg.FlowLim[Idx] / 100) * 10) * AIO_FS) / 100))
      {
        FlowOffset[Idx] = 1;
        PSAlarmEnable[Idx - OffsetDinAdj] = 1;
      }

    //  Flowalarm:
    // Hvis gasdetektor 1 er aktiv via reg 187, sættes PSAlarmEnable[x] = 1
    // for de aktuelle indgange.
    //------------------------------------------------------------------------
    if(System.Setup.Reg.GasDetectType BITAND 0x00ff)
    { // gasdetektor 1
      PSAlarmEnable[0] = 1; // Din X2_30  advarsel
      PSAlarmEnable[1] = 1; // Din X2_31  alarm
    }
    if(System.Setup.Reg.GasDetectType BITAND 0xff00)
    { // gasdetektor 2
      PSAlarmEnable[2] = 1; // Din X2_32  advarsel
      PSAlarmEnable[3] = 1; // Din X2_33  alarm
    }

    for (Idx = FLOW_LOCAL; Idx < System.Setup.Reg.FlowNbr; Idx++)
    {
      if((Idx - OffsetDinAdj) >= 0)
        PSAlarm[Idx - OffsetDinAdj] = 0;
      FlowPart = div(System.Setup.Reg.FlowLim[Idx], 100);
      FlowLim = (int) (((long) FlowPart.rem * AIO_FS) / 100); // Flowlimit i cnt.
      if(Idx == FLOW_LOCAL)
        FlowLimSSK = FlowLim;
      if((Idx == FLOW_LOCAL) AND System.Setup.Reg.PirEnable)
        FlowLim -= FlowLimRed;
      if(Flow[Idx] < FlowLim)
        if((Idx == FLOW_LOCAL) AND(FlowOffsetStart == 1) AND(System.Setup.Reg.PanelEnable != 4) AND(System.Setup.Reg.OffsetDinEnable != 2))
          FlowAlarm = 1; // 1. flowinput anvendes til flowmåling
        else
        {
          if(PSAlarmEnable[Idx - OffsetDinAdj] /*AND ((Idx > System.Setup.Reg.AntalFlowOffset) OR (System.Setup.Reg.AntalFlowOffset == 0))*/)
          {
            PSAlarm[Idx - OffsetDinAdj] = 1; //info for MODBUS og alarmpanel
            if((Idx >= System.Setup.Reg.Blitz1FlowStart) AND(Idx < (System.Setup.Reg.Blitz1FlowStart + System.Setup.Reg.Blitz1FlowAntal)))
              PSFlowAlarm1 = 1;
            if((Idx >= System.Setup.Reg.Blitz2FlowStart) AND(Idx < (System.Setup.Reg.Blitz2FlowStart + System.Setup.Reg.Blitz2FlowAntal)))
              PSFlowAlarm2 = 1;
            if((Idx >= System.Setup.Reg.Blitz3FlowStart) AND(Idx < (System.Setup.Reg.Blitz3FlowStart + System.Setup.Reg.Blitz3FlowAntal)))
              PSFlowAlarm3 = 1;
            if((Idx >= System.Setup.Reg.Blitz4FlowStart) AND(Idx < (System.Setup.Reg.Blitz4FlowStart + System.Setup.Reg.Blitz4FlowAntal)))
              PSFlowAlarm4 = 1;
            if(System.Setup.Reg.PSAlarmBuzzer == 1)
              FlowAlarm = 1; // buzzer og relæalarm
            else if(System.Setup.Reg.PSAlarmBuzzer == 2)
            { // kun relæalarm
              if((System.Setup.Reg.AlarmRel == ALARMREL_FLOW) OR(System.Setup.Reg.AlarmRel == ALARMREL_FLOW_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_GLOBAL) OR(System.Setup.Reg.AlarmRel == ALARMREL_GLOBAL_INV))
                AlarmRel = 1;
            }
          }
        }
    }

    if((FlowAlarm) AND Timeout(TIMER_FLOWALARM) AND !TavsFlowAlarm)
    {
      if(Drift OR System.Setup.Reg.FlowAlarmUdrift)
        if(!StinkskabFejlkode) StinkskabFejlkode = SSKFC_FLOW;
      if(Drift)
      {
        Alarm = 1;
        //MotorAlarm = 1;
        if((System.Setup.Reg.AlarmRel == ALARMREL_FLOW) OR(System.Setup.Reg.AlarmRel == ALARMREL_FLOW_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL_INV))
          AlarmRel = 1;
      }
    }


    /*--------------------------------------
    Funktionsstyring:
    ---------------------------------------*/
    TrigWatchDog();
    if(Ain[LAAGE_IDX] >= System.Setup.Reg.LugePosDrift)
      Drift = 1; // skab åbnet -> Drift
    if(Drift)
    {
      if((System.Setup.Reg.LysToggle == DRIFT_NT_LYS_T) OR(System.Setup.Reg.LysToggle == DRIFT_T_LYS_T))
      {
        SetAnyRelOut(RELFUNC_DRIFT, 1);
      }

      /* Check alarm for flowmåling på skab:
      ---------------------------------------------*/
      if(FoersteDrift)
      {
        FoersteDrift = 0;
        InitTimer(TIMER_FLOWALARM, ALARM_DELAY);
      }

      /* check ændring i inputsignal (lågepos.):
      -------------------------------------------------------------*/
      if(Timeout(TIMER_INPSAMPLE))
      {
        InitTimer(TIMER_INPSAMPLE, INPUT_SAMPLETID);
        if((((Ain[LAAGE_IDX] - PrevLaagePos) > System.Setup.Reg.MaxLugeflytReg) OR
          ((PrevLaagePos - Ain[LAAGE_IDX]) > System.Setup.Reg.MaxLugeflytReg)) AND(System.Setup.Reg.AinNbr > 0))
        { /* inputsignal ændret */
          PirAktiveret = 1;
          RumPIRAktiveret = 1;
          Rampe = 0;
          LugeFlytPos = (Ain[LAAGE_IDX] > PrevLaagePos) ? 1 : 0;
          if(System.Setup.Reg.TrykSpringEnable)
            InitTimer(TIMER_REGDELAY, (long) System.Setup.Reg.TrykRegDelay * 1000);
        }
        PrevLaagePos = Ain[LAAGE_IDX];
      }

      /* Check om luftmængde skal reduceres:
         (operatør ikke tilstede)
      -----------------------------------------------*/
      TrigWatchDog();
      if(PirAktiveret)
      {
        FlowLimRed = 0;
        EcoMode = 0;
      
        InitTimer(TIMER_PIR, (long) System.Setup.Reg.PIRdelay * 1000);
        
        if(System.Setup.Reg.PirEnable /* AND (System.Setup.Reg.HighSpeedSetp == 0) AND ( DriftRelMode != DRIFT_RELX1 ) AND ( DriftRelMode != DRIFT_NRELX1 )*/)
          SetAnyRelOut(RELFUNC_PIR, 1);

        if((System.Setup.Reg.PirEnable == PIR_RED_ONOFF) OR(System.Setup.Reg.PirEnable == PIR_RED_LYSONOFF) OR(System.Setup.Reg.PirEnable == PIR_RED_ONOFF_LYD) OR(System.Setup.Reg.PirEnable == PIR_RED_LYSONOFF_LYD))
        { // mode 2, 3, 12, 13
          //Lys = 1;
          if((System.Setup.Reg.LysToggle == DRIFT_NT_LYS_T) OR(System.Setup.Reg.LysToggle == DRIFT_T_LYS_T))
          {
            SetAnyRelOut(RELFUNC_DRIFT, 1);
          }
        }
        if(!Timeout(TIMER_REDUKTIONOFF))
          TavsFlowAlarm = 1; // undertryk alarm-lyd i 10 sek. efter at reduktion er ophørt.
        else TavsFlowAlarm = 0;

      }
      
      // AK:Pir tid udløbet går ind i case
      if(Timeout(TIMER_PIR) AND !Max AND Timeout(TIMER_PIROFF) AND System.Setup.Reg.PirEnable)
      {
        TavsFlowAlarm = 0;
        //if ( (System.Setup.Reg.HighSpeedSetp == 0) AND ( DriftRelMode != DRIFT_RELX1 ) AND ( DriftRelMode != DRIFT_NRELX1 ) )
        SetAnyRelOut(RELFUNC_PIR, 0);
        
        if((System.Setup.Reg.PirEnable == PIR_RED_LYS) OR(System.Setup.Reg.PirEnable == PIR_RED_LYS_LYD))
        { // mode 2, 12
          if(!Timeout(TIMER_LYSOFF_PULS) AND(System.Setup.Reg.LysToggle == DRIFT_T_LYS_NT_LP))
            Lys = 1;
          else 
            Lys = 0;
        }
        
        if((System.Setup.Reg.PirEnable == PIR_RED_ONOFF) OR(System.Setup.Reg.PirEnable == PIR_RED_LYSONOFF) OR(System.Setup.Reg.PirEnable == PIR_RED_ONOFF_LYD) OR(System.Setup.Reg.PirEnable == PIR_RED_LYSONOFF_LYD))
        { // mode 3, 5, 13, 15
          if((System.Setup.Reg.PirEnable == PIR_RED_LYSONOFF) OR(System.Setup.Reg.PirEnable == PIR_RED_LYSONOFF_LYD))
          { // mode 3, 13
            if(!Timeout(TIMER_LYSOFF_PULS) AND (System.Setup.Reg.LysToggle == DRIFT_T_LYS_NT_LP))
            {            
              Lys = 1;
            }
            else 
            {
              Lys = 0;
            }
            
            // AK lys toggle
            if( System.Setup.Reg.OffsetLysEnable == 5 )
            {
                if( GetDin(DIO_X2_30) )
                {
                
                    if(!Timeout(TIMER_LYSOFF_PULS) AND (System.Setup.Reg.LysToggle == DRIFT_T_LYS_T))
                    {            
                      {
                        Rel24V_block = 1;
                        SetAnyRelOut(RELFUNC_OFFSET, 1);
                      }
                    }
                    else
                    {
                      Rel24V_block = 0;
                      SetAnyRelOut(RELFUNC_OFFSET, 0);           
                    }
                }
                else
                    Rel24V_block = 0;
            }
            else
            {
                Rel24V_block = 0;
            }
          }
          
          if((System.Setup.Reg.LysToggle == DRIFT_NT_LYS_T) OR(System.Setup.Reg.LysToggle == DRIFT_T_LYS_T))
          {
            SetAnyRelOut(RELFUNC_DRIFT, 0);
          }
        }

        if(Timeout(TIMER_REDUKTION))
        {
          EcoMode = 1;
          if((System.Setup.Reg.FlowRegEnable > 0) AND(System.Setup.Reg.FlowRegEnable < 10))
          { // flowreg.signal reduceres
            //FlowReduktion = PIR_REDUKTION;
            FlowReduktion = (int) (((long) System.Setup.Reg.FlowSetpunkt * System.Setup.Reg.PIRreduktion) / 100); // flowsetpunkt-reduktion i % af setpunkt
          }
          else // flowreg. ikke aktiv - lågesignal og tilsvarende flowalarmgrænse reduceres
          {
            Ain[LAAGE_IDX] -= (int) (((long) Ain[LAAGE_IDX] * System.Setup.Reg.PIRreduktion) / 100);
            //FlowLimRed = (int)(((long)System.Setup.Reg.FlowLim[FLOW_LOCAL] * System.Setup.Reg.PIRreduktion) / 100); // flowlimitreduktion i %
            //FlowLimRed = (int)(((long)FlowLimRed * AIO_FS) / 100);  // Flowlimitreduktion i cnt.
            //if (!FlowAlarm) 
            //    InitTimer(TIMER_REDUKTIONOFF, ALARM_DELAY_RED); /* for undertryk flowalarm-lyd after reduktion afsluttet */
          }
          FlowLimRed = (int) (((long) FlowLimSSK * System.Setup.Reg.PIRreduktion) / 100); // flowlimitreduktion i cnt.
          if(!FlowAlarm)
            InitTimer(TIMER_REDUKTIONOFF, ALARM_DELAY_RED); /* for undertryk flowalarm-lyd after reduktion afsluttet */
        }

        /* DOUT 'Drift' blinker + evt. lyd:
        -----------------------------------------------------------*/
        if(((System.Setup.Reg.PanelEnable == 1) OR(System.Setup.Reg.PanelEnable == 3)) AND !System.Setup.Reg.BalanceX1_33)
        {
          if(LydPuls)
            SetDout(DINOUT_DRIFT, 1);
          else
            SetDout(DINOUT_DRIFT, 0);
        }
        if(System.Setup.Reg.PirEnable BITAND(BITINVERT PIR_RED_LYDMASK) AND(Ain[LAAGE_IDX] > (AIO_FS / 12)))
        { // lyd aktiv
          if(Timeout(TIMER_INTERVAL))
          {
            if(!AutoLukAlarm)
            {
              InitTimer(TIMER_INTERVAL, INTERVAL_PULS);
              AutoLukAlarm = 1;
            }
            else
            {
              InitTimer(TIMER_INTERVAL, INTERVAL_PAUSE);
              AutoLukAlarm = 0;
            }
          }
        }
        else AutoLukAlarm = 0;

      }
      else
      { // PIR tid ikke udløbet (eller ikke PIR mode)
        AutoLukAlarm = 0;
        if(((System.Setup.Reg.PanelEnable == 1) OR(System.Setup.Reg.PanelEnable == 3)) AND !System.Setup.Reg.BalanceX1_33)
          SetDout(DINOUT_DRIFT, 1);
        InitTimer(TIMER_REDUKTION, 60000); // forsinket reduktion ved energimode
        InitTimer(TIMER_LYSOFF_PULS, System.Setup.Reg.LysSlukPuls); // pulstid ved lyssluk og lys ikke toggle
      }

      /* Regulering (flow / tryk):
          Udregning af setpunktkorrektion (lågepos.).
          udregning af fejlsignal,
          opdatering af integrator,
          begrænsning af regulator output.
      ------------------------------------------------------------*/

      TrykSetpunkt = 0;
      TrykInput = 0;
      TrykSetpunkt2 = 0;
      TrykInput2 = 0;

      TrigWatchDog();
      if(System.Setup.Reg.FlowRegEnable)
      {
        FlowRegFreeze = 0;
        if(Timeout(TIMER_SAMPLE))
        {
          InitTimer(TIMER_SAMPLE, (long) System.Setup.Reg.FlowRampeTid);
          SetpunktKorrektion = (float) System.Setup.Reg.FlowregSetKor / ((float) AIO_FS * 1000);
          SetpunktKorrektion = 1.0 + (SetpunktKorrektion * Ain[LAAGE_IDX]);
          Setpunkt = (int) ((System.Setup.Reg.FlowSetpunkt - FlowReduktion) * SetpunktKorrektion);
          if(System.Setup.Reg.FlowRegEnable < 11)
            Fejl = Setpunkt - Flow[FLOW_LOCAL]; // flowføler 0
          else
            Fejl = Setpunkt - Ain[System.Setup.Reg.FlowRegEnable - 11]; // Ain 0..9 (11..20)

          if(System.Setup.Reg.FlowRegEnable >= 11)
          { // trykregulering via ain 0..9 (dørkontakt indgang X2/32 er aktiv)
            if(!GetDin(DIO_X2_32)) //   dørkontakt X2/32
            { /* dør er åben - trykreg. fryses */
              FlowRegFreeze = 1;
              InitTimer(TIMER_DOORDELAY, (long) System.Setup.Reg.DoorDelay * 1000);
            }
            else
            { /* dør er lukket */
              if(!Timeout(TIMER_DOORDELAY))
                FlowRegFreeze = 1;
            }
          }

          if(((Fejl > System.Setup.Reg.FlowNeutralZone) OR(Fejl < -System.Setup.Reg.FlowNeutralZone)) AND !FlowRegFreeze)
          {
            if(Fejl > 0)
              Rampe += System.Setup.Reg.FlowRampePart;
            else if(Fejl < 0)
              Rampe -= System.Setup.Reg.FlowRampePart;
          }
          if(Rampe > MAX_RAMPE)
            Rampe = MAX_RAMPE;
          if(Rampe < -MAX_RAMPE)
            Rampe = -MAX_RAMPE;
          if((System.Setup.Reg.FlowRegEnable > 1) AND(System.Setup.Reg.FlowRegEnable < 11) AND(Rampe < 0))
            Rampe = 0; // mode 2 -> ingen negativ rampe.
          TrigWatchDog();
        }

        /* Check om flow / tryk er ok:     poppy
        ------------------------------------------------------*/
        if((Fejl > (System.Setup.Reg.BalanceSetp * 10)) OR
          (-Fejl > (System.Setup.Reg.BalanceSetp * 10)))
        {
          if(System.Setup.Reg.FlowRegEnable >= 11)
          {
            if(Timeout(TIMER_TRYKALARMDELAY))
            {
              TrykFejl = 1; // trykregulering via ainx
              if((System.Setup.Reg.AlarmRel == ALARMREL_TRYK) OR(System.Setup.Reg.AlarmRel == ALARMREL_TRYK_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL_INV))
                AlarmRel = 1;
            }
          }
          else
          {
            Alarm = 1; // flowregulering
            if(Timeout(TIMER_ALARMDELAY))
            {
              if(!StinkskabFejlkode) StinkskabFejlkode = SSKFC_FLOW;
              if((System.Setup.Reg.AlarmRel == ALARMREL_FLOW) OR(System.Setup.Reg.AlarmRel == ALARMREL_FLOW_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL_INV))
                AlarmRel = 1;
            }
          }
        }
        else if(System.Setup.Reg.FlowRegEnable >= 11)
        {
          TrykFejl = 0;
          InitTimer(TIMER_TRYKALARMDELAY, (long) System.Setup.Reg.TrykAlarmDelay * 1000);
        }

        if(System.Setup.Reg.FlowRegEnable >= 11)
        {
          TrykSetpunkt = Setpunkt; // modbus / alarmpanel info
          TrykInput = Setpunkt - Fejl;
        }
      }
      else Rampe = 0;

      /* Check max sug aktiveret, og udregn Aout:
               System.Setup.Reg.MAXdelay == 0 eller 1 -> ingen timeout.
               System.Setup.Reg.MAXdelay == lige tal -> alarm aktiveres ved MAX.
               System.Setup.Reg.MAXdelay == ulige tal -> alarm aktiveres ikke ved MAX.
               Så længe DIN_MAX er aktiverer, afsluttes max ikke.
      --------------------------------------------------------------------------------*/
      if(Max)
      {
        if(((System.Setup.Reg.PanelEnable == 1) OR(System.Setup.Reg.PanelEnable == 3)) AND !System.Setup.Reg.PsugOkX1_32)
          SetDout(DINOUT_MAX, 1);
        Ain[LAAGE_IDX] = AIO_FS;
        LaagePos = Ain[LAAGE_IDX];
        Rampe = 0;
        if(!(System.Setup.Reg.MAXdelay BITAND 0x0001))
        { // lige tal -> alarm
          Alarm = 1;
          if(!StinkskabFejlkode) StinkskabFejlkode = SSKFC_MAX;
        }
        if((System.Setup.Reg.MAXdelay > 1) AND(Timeout(TIMER_MAXOFF)) AND !GetDin(DIN_MAX))
          Max = 0;
      }
      else
      {
        if(((System.Setup.Reg.PanelEnable == 1) OR(System.Setup.Reg.PanelEnable == 3)) AND !System.Setup.Reg.PsugOkX1_32)
          SetDout(DINOUT_MAX, 0);
        InitTimer(TIMER_MAXOFF, (long) System.Setup.Reg.MAXdelay * 1000);
      }

      Aout3 = (int) ((Ain[LAAGE_IDX] * Setup.GainAout3) + Setup.MinAout3); // A4 (udsugning)			
      Aout3 += (int) Rampe;
      Aout3UScale = Ain[LAAGE_IDX] + (int) Rampe;
    }
    else /* IKKE DRIFT */
    {
      if((System.Setup.Reg.PanelEnable == 1) OR(System.Setup.Reg.PanelEnable == 3))
      {
        if(!System.Setup.Reg.PsugOkX1_32)
          SetDout(DINOUT_MAX, 0);
        if(!System.Setup.Reg.BalanceX1_33)
          SetDout(DINOUT_DRIFT, 0);
        SetDout(DINOUT_ALARM, (System.Setup.Reg.LugePosDrift BITAND 0x0001) ? 0 : 1);
      }
      if((System.Setup.Reg.LysToggle == DRIFT_NT_LYS_T) OR(System.Setup.Reg.LysToggle == DRIFT_T_LYS_T))
      {
        SetAnyRelOut(RELFUNC_DRIFT, 0);
      }

      if( System.Setup.Reg.A4OffMin )
        Aout3 = Setup.MinAout3;
      else
        Aout3 = 0;
      Aout3UScale = 0;

      if(System.Setup.Reg.SumBox < 2)
        Ain[LAAGE_IDX] = 0;
      InitTimer(TIMER_PIR, (long) System.Setup.Reg.PIRdelay * 1000);
      //InitTimer(TIMER_PIROFF, PIROFF_TID );
      Max = 0;
      Alarm = 0;
      FlowAlarm = 0;
      AlarmRel = 0;
      FoersteDrift = TRUE;
      Rampe = 0;
    }

    /*-------------------------------------------------------------------------------------
    Ekstern PIR (rumføler) og MODBUS PIR: ko
         Dynamisk / sikker mode (oprindelig ver.):  (timer 170 = tid i sek.)
            MB PIR inverteret: MB303 skrives = 1: updaterings timeout genstartes (reg. 170) -> energimode.
            MB PIR inverteret: MB303 skrives = 0: energimode afsluttes. 
            Hvis MB303 ikke genskrives (til 1) inden timeout: energimode afsluttes.
         Statisk / ikke sikker mode:     (Timer 170 = 0)( MBrumpir inverteret, reg. 151 = 2 )
            MB PIR inverteret: MB303 skrives = 1:  energimode.
            MB PIR inverteret: MB303 skrives = 0:  energimode afsluttes.
                                                        ( MBrumpir ikke inverteret, reg. 151 = 0 )
            MB PIR inverteret: MB303 skrives = 1:  normaldrift.
            MB PIR inverteret: MB303 skrives = 0:  energimode.
        
    --------------------------------------------------------------------------------------*/
    if(MBRumPirAktiveret)
    { // MB reg. 303 = 1
      if((System.Setup.Reg.RumPirInverteret BITAND MBPIR_MASK) != 0)
      { // MB rumpir inverteret -> person ikke tilstede (energimode))
        InitTimer(TIMER_MBRUMPIR, (long) System.Setup.Reg.MBRumPirDelay * 1000); // tid indtastes i sek.              
      }
      else
      { // MB rumpir ikke inverteret -> normal mode (person tilstede))
        RumPIRAktiveret = 1;
      }
    }
    else if(!MBRumPirAktiveret)
    { // MB reg. 303 = 0
      if(((System.Setup.Reg.RumPirInverteret BITAND MBPIR_MASK) != 0) AND(System.Setup.Reg.MBRumPirDelay == 0))
        RumPIRAktiveret = 1;
    }
    if(System.Setup.Reg.MBRumPirDelay != 0)
      MBRumPirAktiveret = 0;
    if(Timeout(TIMER_MBRUMPIR) AND((System.Setup.Reg.RumPirInverteret BITAND MBPIR_MASK) != 0) AND(System.Setup.Reg.MBRumPirDelay != 0))
      RumPIRAktiveret = 1;

    if(System.Setup.Reg.AntalSerPanel > 0)
    {
      if(RumPIRAktiveret) // X2_35  person tilstede
      {
        if(System.Setup.Reg.EnergiPanel AND(EnergiModeDelayMin >= 0))
          EnergiModeDelay = EnergiModeDelayMin;
        else
          EnergiModeDelay = System.Setup.Reg.EnergiModeDelay; // 937 reg. 120

        EnergiModeDelay *= 60000; // tid indtastes i min.
        if(EnergiModeDelay < 15000)
          EnergiModeDelay = 15000; // tid min. 15 sek.
        InitTimer(TIMER_EM_DELAY, EnergiModeDelay); // tid indtastes i min.
        EnergiMode = 0;
        SetAnyRelOut(RELFUNC_ENERGI, 0);
      }
      if(Timeout(TIMER_EM_DELAY) AND !MBEnergiMode)
      {
        EnergiMode = 1;
        AddOffset(13); // offset # 14 (OffsetScale8 / reg. 131)
        SetAnyRelOut(RELFUNC_ENERGI, 1);
      }
    }


    /* Offset - LAF, Punktsug:
       Flowinput, dørkontaktindgange og panelindgange.
    -------------------------------------------------------------------------------*/

    /* Flowinput:
    -------------------------------------------------------------*/
    for (Idx = FlowOffsetStart; Idx < FlowOffsetSlut; Idx++)
    {
      if(FlowOffset[Idx] == 1)
      {
        OffsetAktiveret = 1; //AK what to do????
        AddOffset(Idx);
      }
    }


    /* Dørkontaktindgange:   xyz
    -------------------------------------------------------------*/
    if(System.Setup.Reg.OffsetDinEnable)
    { // offsetindgange		 

      //PSAlarmEnable[5] = 1;
      //PSAlarmEnable[6] = 1;
      //PSAlarmEnable[7] = 1;
      //PSAlarmEnable[8] = 1;

      PS1On_MaskVar = FALSE;
      if((System.Setup.Reg.PanelEnable == 3) OR(System.Setup.Reg.PanelEnable == 4))
      { // toggle mode
        if( GetDin(DIO_X2_30) ) // X1_30 //old X2_30
        { 
          if(!System.Setup.Reg.PSToggle)
            PS1On = 1;
          else if(!PS1Invert)
          {
            PS1Invert = 1;
            if(System.Setup.Reg.PSToggle == 2)
              PS1On = 1;
            else
              PS1On = !PS1On;
          }

          if(PS1On)
            PS1On_MaskVar = TRUE;
        }
        else if(!System.Setup.Reg.PSToggle)
          PS1On = 0;
        else
          PS1Invert = 0;

        if(GetDin(DIN_ALARM)) // X1_31  anvendelse af alarmindgang som CTS indgang (fælles for alle PS m toggle)
        {
          if(CtsEnablePS)
          {
            PS1Bu = PS1On;
            PS2Bu = PS2On;
            PS3Bu = PS3On;
            PS4Bu = PS4On;
          }
          PS1On = 0;
          PS2On = 0;
          PS3On = 0;
          PS4On = 0;
          CtsEnablePS = 0;
        }
        else if(!CtsEnablePS)
        {
          CtsEnablePS = 1;
          PS1On = PS1Bu;
          PS2On = PS2Bu;
          PS3On = PS3Bu;
          PS4On = PS4Bu;
          if(System.Setup.Reg.CtsMode != 2)
          {
            PS1On = System.Setup.Reg.CtsMode;
            PS2On = System.Setup.Reg.CtsMode;
            PS3On = System.Setup.Reg.CtsMode;
            PS4On = System.Setup.Reg.CtsMode;
          }
        }
        if((TrykRegEnableMode.rem == 0) OR (TrykRegEnableMode.rem == 3))//DT-002
        {
          if(PS1On)
            SetDout(DOUT_PS1ON, 1); // X2_32  start punktsug
          else
            SetDout(DOUT_PS1ON, 0);
        }

        if(Timeout(TIMER_PS1TIMEOUT) AND(System.Setup.Reg.PS1timeout >= 0))
        {
          PS1On = 0;
          PS1Invert = 0;
        }
      }
      else
      { // ikke toggle mode
        if(GetDin(DIO_X2_30)) // DIN_X2_30
        {
          PS1On = 1;
          PS1On_MaskVar = TRUE;
        }
        else
          PS1On = 0;
      }

      if(PS1On) // X2_30  123456
      {
        //if ( ( DriftRelMode != DRIFT_RELX2 ) AND ( DriftRelMode != DRIFT_NRELX2 ) )
        SetAnyRelOut(RELFUNC_X2_30OFFSET, 1);

        if((System.Setup.Reg.InDigSignalMask & MASK_DIO_X2_30) && (PS1On_MaskVar == TRUE)) // AK DIN_LAF1 = DIO_X1_34
        {
          OffsetAktiveret = 1; //done
        }

        if(System.Setup.Reg.AntalPosOffset >= 1)
        {
          AddOffset(0);
        }
        else
        {
          SubtOffset(0);
        }

        if(Timeout(TIMER_PSALARMDELAY1))
        {
          if(PSAlarmEnable[0] == 0)
            OffsetPIRAktiveret = 1;
          PSAlarmEnable[0] = 1;
        }
      }
      else
      {
        //if ( ( DriftRelMode != DRIFT_RELX2 ) AND ( DriftRelMode != DRIFT_NRELX2 ) )
        SetAnyRelOut(RELFUNC_X2_30OFFSET, 0);
        PSAlarmEnable[0] = 0;
        InitTimer(TIMER_PSALARMDELAY1, (long) System.Setup.Reg.PSAlarmDelay * 1000);
        if(System.Setup.Reg.PS1timeout > 0)
          InitTimer(TIMER_PS1TIMEOUT, (long) System.Setup.Reg.PS1timeout * 60000); // tid i min.
        else InitTimer(TIMER_PS1TIMEOUT, 2000);
      }

      PS2On_MaskVar = FALSE;
      if((System.Setup.Reg.PanelEnable == 3) OR(System.Setup.Reg.PanelEnable == 4))
      { // toggle mode
        if(GetDin(DIO_X2_31)) // X2_31
        {
          if(!System.Setup.Reg.PSToggle)
            PS2On = 1;
          else if(!PS2Invert)
          {
            PS2Invert = 1;
            if(System.Setup.Reg.PSToggle == 2)
              PS2On = 1;
            else
              PS2On = !PS2On;
          }

          if(PS2On)
            PS2On_MaskVar = TRUE;
        }
        else if(!System.Setup.Reg.PSToggle)
          PS2On = 0;
        else PS2Invert = 0;

        if(PS2On)
          SetDout(DOUT_PS2ON, 1); // X2_33  start punktsug
        else
          SetDout(DOUT_PS2ON, 0);

        if(Timeout(TIMER_PS2TIMEOUT) AND(System.Setup.Reg.PS2timeout >= 0))
        {
          PS2On = 0;
          PS2Invert = 0;
        }
      }
      else
      { // ikke toggle mode
        if(GetDin(DIO_X2_31)) // X2_31
        {
          PS2On = 1;
          PS2On_MaskVar = TRUE;
        }
        else
          PS2On = 0;
      }

      if(PS2On) // X2_31
      {
        if((System.Setup.Reg.InDigSignalMask & MASK_DIO_X2_31) && (PS2On_MaskVar == TRUE)) // AK DIN_X2_DOORSW2 = DIO_X2_31 
        {
          OffsetAktiveret = 1; //done
        }
        if(System.Setup.Reg.AntalPosOffset >= 2)
        {
          AddOffset(1);
        }
        else
        {
          SubtOffset(1);
        }

        if(Timeout(TIMER_PSALARMDELAY2))
        {
          if(PSAlarmEnable[1] == 0)
            OffsetPIRAktiveret = 1;

          PSAlarmEnable[1] = 1;
        }
      }
      else
      {
        PSAlarmEnable[1] = 0;
        InitTimer(TIMER_PSALARMDELAY2, (long) System.Setup.Reg.PSAlarmDelay * 1000);
        if(System.Setup.Reg.PS2timeout > 0)
          InitTimer(TIMER_PS2TIMEOUT, (long) System.Setup.Reg.PS2timeout * 60000); // tid i min.
        else InitTimer(TIMER_PS2TIMEOUT, 2000);
      }

      if((System.Setup.Reg.PanelEnable != 3) AND(System.Setup.Reg.PanelEnable != 4))
      { // ikke punktsug udgange
        if(GetDin(DIO_X2_32))
        {
          if (System.Setup.Reg.PanelEnable == 5)
          {
            if(System.Setup.Reg.AntalPosOffset >= 3)
            {
              AddOffset(2);
            }
            else
            {
              SubtOffset(2);
            }
          }
          if( ( ( TrykRegEnableMode.rem == 0 ) OR ( TrykRegEnableMode.rem == 3 ) ) AND ( System.Setup.Reg.FlowRegEnable < 10 ) ) // X2_32 DT-002
          {
            if(System.Setup.Reg.InDigSignalMask & MASK_DIO_X2_32) //AK DIN_X2_DOORSW3 = DIO_X2_32
            {
              OffsetAktiveret = 1; //done
            }
            if(Timeout(TIMER_PSALARMDELAY3))
              PSAlarmEnable[2] = 1;
          }
        }
        else
        {
          PSAlarmEnable[2] = 0;
          InitTimer(TIMER_PSALARMDELAY3, (long) System.Setup.Reg.PSAlarmDelay * 1000);
        }
      }

      if((System.Setup.Reg.PanelEnable != 3) AND(System.Setup.Reg.PanelEnable != 4))
      { // ikke punktsug udgange
        if(GetDin(DIO_X2_33)) // X2_33 
        {
          if(System.Setup.Reg.InDigSignalMask & MASK_DIO_X2_33)//AK DIN_X2_DOORSW4 = DIO_X2_33
          {
            OffsetAktiveret = 1; //done
          }
          if(System.Setup.Reg.AntalPosOffset >= 4)
          {
            AddOffset(3);
          }
          else
          {
            SubtOffset(3);
          }

          if(Timeout(TIMER_PSALARMDELAY4))
            PSAlarmEnable[3] = 1;
        }
        else
        {
          PSAlarmEnable[3] = 0;
          InitTimer(TIMER_PSALARMDELAY4, (long) System.Setup.Reg.PSAlarmDelay * 1000);
        }
      }

      if(!System.Setup.Reg.ExtBuzzerX2_34 AND(System.Setup.Reg.Blitz4FlowAntal == 0) AND(System.Setup.Reg.TavsAlarmAktiv != 2))
      {
        if(GetDin(DINOUT_DOOROPEN))
        {
          if(System.Setup.Reg.InDigSignalMask & MASK_DIO_X2_34) //DINOUT_DOOROPEN = DIO_X2_34
          {
            OffsetAktiveret = 1; //done
          }
          if(System.Setup.Reg.AntalPosOffset >= 5)
          {
            AddOffset(4);
          }
          else
          {
            SubtOffset(4);
          }

          if(Timeout(TIMER_PSALARMDELAY5))
            PSAlarmEnable[4] = 1;
        }
        else
        {
          PSAlarmEnable[4] = 0;
          InitTimer(TIMER_PSALARMDELAY5, (long) System.Setup.Reg.PSAlarmDelay * 1000);
        }
      }
    }
    else // dørkontaktindgange - PS flowalarm enables
    {
      // alarm enables for alle flowfølere, der ikke anvendes til flowoffset:
      //------------------------------------------------------------------------
      for (Idx = System.Setup.Reg.AntalFlowOffset; Idx <= 8; Idx++)
        PSAlarmEnable[Idx] = 1;
    }


    /* Alternativ brug (offset) af panel-indgange:
    (System.Setup.Reg.PanelEnable != 0) -> X1 kort monteret.   1234567
    ------------------------------------------------------------------------------------------------------*/
    //PSAlarmEnable[5] = 0;
    //PSAlarmEnable[6] = 0;
    //PSAlarmEnable[7] = 0;
    //PSAlarmEnable[8] = 0;
    PS3On_MaskVar = FALSE;
    if(System.Setup.Reg.PanelEnable == 4)
    { // toggle mode
      if(GetDin(DIN_LAF1)) // X1_34 
      {
        if(!System.Setup.Reg.PSToggle)
          PS3On = 1;
        else if(!PS3Invert)
        {
          PS3Invert = 1;
          if(System.Setup.Reg.PSToggle == 2)
            PS3On = 1;
          else
            PS3On = !PS3On;
        }

        if(PS3On)
          PS3On_MaskVar = TRUE;
      }
      else
      {
        if(!System.Setup.Reg.PSToggle)
          PS3On = 0;
        else
          PS3Invert = 0;
        //InitTimer(TIMER_PS3TIMEOUT, (long)System.Setup.Reg.PS3timeout * 1000);		     
      }

      if(PS3On)
        SetDout(DOUT_PS3ON, 1); // X1_36  start punktsug
      else
        SetDout(DOUT_PS3ON, 0);

      if(Timeout(TIMER_PS3TIMEOUT) AND(System.Setup.Reg.PS3timeout >= 0))
      {
        PS3On = 0;
        PS3Invert = 0;
      }
      if(PS3On) // X1_34  
      {
        //SetDout(DOUT_PS3ON, 1);	// X1_36  start punktsug
        if((System.Setup.Reg.InDigSignalMask & MASK_DIO_X1_34) && (PS3On_MaskVar == TRUE)) // AK DIN_LAF1 = DIO_X1_34
        {
          OffsetAktiveret = 1; //done
        }
        if(System.Setup.Reg.AntalPosOffset >= 1)
          AddOffset(2);
        else
          SubtOffset(2);

        if(Timeout(TIMER_PSALARMDELAY3))
          PSAlarmEnable[2] = 1;
      }
      else
      {
        //SetDout(DOUT_PS3ON, 0);	// X1_36  stop punktsug
        PSAlarmEnable[2] = 0;
        InitTimer(TIMER_PSALARMDELAY3, (long) System.Setup.Reg.PSAlarmDelay * 1000);

        if(System.Setup.Reg.PS3timeout > 0)
          InitTimer(TIMER_PS3TIMEOUT, (long) System.Setup.Reg.PS3timeout * 60000); // tid i min.
        else
          InitTimer(TIMER_PS3TIMEOUT, 2000);
      }
    }
    else
    { // ikke toggle mode
      // AK: OffsetLysEnable er i mode --> 1 eller 3
      if((System.Setup.Reg.OffsetLysEnable BITAND 0x0001) AND(System.Setup.Reg.PanelEnable != 0)) // X1_34 lysindgang
        if(GetDin(DIN_LAF1)) // X1_34 lysindgang
        {
          PSAlarmEnable[5] = 1;
          if((!System.Setup.Reg.DoutEnable) && (System.Setup.Reg.InDigSignalMask & MASK_DIO_X1_34)) //AK DIN_LAF1 = DIO_X1_34
          {
            OffsetAktiveret = 1; //done
          }
          if(System.Setup.Reg.AntalPosOffset >= 6)
            AddOffset(5);
          else
            SubtOffset(5);
        }
        else 
            PSAlarmEnable[5] = 0;
    }


    PS4On_MaskVar = FALSE; // AK needed for handling mask register
    if(System.Setup.Reg.PanelEnable == 4)
    { // toggle mode
      if(GetDin(DIN_LAF2)) //X2_31 old X1_35
      {
        if(!System.Setup.Reg.PSToggle)
        {
          PS4On = 1;
        }
        else if(!PS4Invert)
        {
          PS4Invert = 1;
          if(System.Setup.Reg.PSToggle == 2)
            PS4On = 1;
          else
            PS4On = !PS4On;
        }

        if(PS4On)
          PS4On_MaskVar = TRUE;
      }
      else
      {
        if(!System.Setup.Reg.PSToggle)
          PS4On = 0;
        else
          PS4Invert = 0;
        //InitTimer(TIMER_PS4TIMEOUT, (long)System.Setup.Reg.PS4timeout * 1000);
      }

      if(PS4On)
        SetDout(DOUT_PS4ON, 1); // X1_37  start punktsug
      else
        SetDout(DOUT_PS4ON, 0);

      if(Timeout(TIMER_PS4TIMEOUT) AND(System.Setup.Reg.PS4timeout >= 0))
      {
        PS4On = 0;
        PS4Invert = 0;
      }

      if(PS4On) // X1_35  
      {
        //SetDout(DOUT_PS4ON, 1);	// X1_37  start punktsug
        if((System.Setup.Reg.InDigSignalMask & MASK_DIO_X1_35) && (PS4On_MaskVar == TRUE)) // AK DIN_LAF2 = DIO_X1_35
        {
          OffsetAktiveret = 1; //done
        }

        if(System.Setup.Reg.AntalPosOffset >= 1)
          AddOffset(3);
        else
          SubtOffset(3);

        if(Timeout(TIMER_PSALARMDELAY4))
          PSAlarmEnable[3] = 1;
      }
      else
      {
        //SetDout(DOUT_PS4ON, 0);	// X1_37  stop punktsug
        PSAlarmEnable[3] = 0;
        InitTimer(TIMER_PSALARMDELAY4, (long) System.Setup.Reg.PSAlarmDelay * 1000);

        if(System.Setup.Reg.PS4timeout > 0)
          InitTimer(TIMER_PS4TIMEOUT, (long) System.Setup.Reg.PS4timeout * 60000); // tid i min.
        else
          InitTimer(TIMER_PS4TIMEOUT, 2000);
      }
    }
    else
    { // ikke toggle mode
      if(System.Setup.Reg.PanelEnable == 2) // X2_35  afstil indgang
        if(GetDin(DIN_LAF2))
        {
          PSAlarmEnable[6] = 1;
          if(System.Setup.Reg.InDigSignalMask & MASK_DIO_X1_35) // AK DIN_LAF2 = DIO_X1_35
          {
            OffsetAktiveret = 1; //done
          }

          if(System.Setup.Reg.AntalPosOffset >= 7)
            AddOffset(6);
          else
            SubtOffset(6);
        }
        else PSAlarmEnable[6] = 0;
    }

    if(System.Setup.Reg.PanelEnable == 2) // X2_36
      if(GetDin(DIN_LAF3))
      {
        PSAlarmEnable[7] = 1;
        if(System.Setup.Reg.InDigSignalMask & MASK_DIO_X1_34) // AK DIN_LAF3 = DIO_X1_36
        {
          OffsetAktiveret = 1; //done
        }
        if(System.Setup.Reg.AntalPosOffset >= 8)
          AddOffset(7);
        else
          SubtOffset(7);
      }
      else PSAlarmEnable[7] = 0;


    if(System.Setup.Reg.PanelEnable == 2) // X2_37 
      if(GetDin(DIN_LAF4))
      {
        PSAlarmEnable[8] = 1;
        if(System.Setup.Reg.InDigSignalMask & MASK_DIO_X1_37) // AK DIN_LAF3 = DIO_X1_36
        {
          OffsetAktiveret = 1; //done
        }

        if(System.Setup.Reg.AntalPosOffset >= 9)
          AddOffset(8);
        else
          SubtOffset(8);
      }
      else PSAlarmEnable[8] = 0;


    /* Alternativ brug (offsetindgange) af 4 stk. panel-udgange og
       ekstern alarmindgang (X1_30..X1_33): 6789
    -----------------------------------------------------------------*/
    if((System.Setup.Reg.PanelEnable == 2))
    {
      if(GetDin(DINOUT_ALARM))
      {
        PSAlarmEnable[9] = 1;
        if(System.Setup.Reg.InDigSignalMask & MASK_DIO_X1_30) // AK DINOUT_ALARM = DIO_X1_30
        {
          OffsetAktiveret = 1; //done
        }
        if(System.Setup.Reg.AntalPosOffset >= 10)
        {
          AddOffset(9);
        }
        else
        {
          SubtOffset(9);
        }
      }
      else PSAlarmEnable[9] = 0;

      if(GetDin(DIN_ALARM))
      {
        PSAlarmEnable[10] = 1;
        if(System.Setup.Reg.InDigSignalMask & MASK_DIO_X1_31) // AK DIN_ALARM = DIO_X1_31
        {
          OffsetAktiveret = 1; //done
        }
        if(System.Setup.Reg.AntalPosOffset >= 11)
        {
          AddOffset(10);
        }
        else
        {
          SubtOffset(10);
        }
      }
      else PSAlarmEnable[10] = 0;

      if(GetDin(DINOUT_MAX))
      {
        PSAlarmEnable[11] = 1;
        if(System.Setup.Reg.InDigSignalMask & MASK_DIO_X1_32) // AK DINOUT_MAX = DIO_X1_32
        {
          OffsetAktiveret = 1; //done
        }
        if(System.Setup.Reg.AntalPosOffset >= 12)
        {
          AddOffset(11);
        }
        else
        {
          SubtOffset(11);
        }
      }
      else PSAlarmEnable[11] = 0;

      if(GetDin(DINOUT_DRIFT)AND !System.Setup.Reg.BalanceX1_33)
      {
        PSAlarmEnable[12] = 1;
        if(System.Setup.Reg.InDigSignalMask & MASK_DIO_X1_33) // AK DINOUT_DRIFT = DIO_X1_33
        {
          OffsetAktiveret = 1; //done
        }
        if(System.Setup.Reg.AntalPosOffset >= 13)
        {
          AddOffset(12);
        }
        else
        {
          SubtOffset(12);
        }
      }
      else PSAlarmEnable[12] = 0;
    } /* slut alternativ anvendelse af paneludgange */


    /* Trykregulering via eksterne SN923.

       Analog output til SN923tryk:
       0..5V:     Tryksetpunkt.
       5..10V:    Styresignal (luftmængde)
          System.Setup.Reg.TrykRegEnable (reg. 29) == 0:  ingen regulering
          System.Setup.Reg.TrykRegEnable (reg. 29) == 1;  regulering med setpunktspring og alle dørkontakter.
          System.Setup.Reg.TrykRegEnable (reg. 29) == 2;  regulering med setpunktspring og en dørkontakt (DIN_X2_DOORSW3 X2/32).
          System.Setup.Reg.TrykRegEnable (reg. 29) == 3:  regulering uden setpunktspring og dørkontakter.
          System.Setup.Reg.TrykRegEnable (reg. 29) + 10, 20... -> MBfortegn styres af DIN_X2_30, 31.. ( 1/aktiv DIN -> negativ setpunkt og tryk).
            Mode (m/u dørkontakter m.v. :  TrykRegEnableMode.rem;
            Digital indgang for sign control:   TrykRegEnableMode.quot;

         Fortegn af 'Rum1TrykSetp_Shadow' (reg. 125 ) bestemmer fortegn af Trykinput og Tryksetpunkt
         for Modbus og alarmpanel.
         Hvis 'Rum1TrykSetp_Shadow' (reg. 125 ) er i området -1..+1 anvendes analog input (klm. 14) som setpunkt.

         System.Setup.Reg.Rum2TrykSetp (reg. 127): skalering af setpunktindgang, klm. 14 (1000 -> 10V)
         System.Setup.Reg.Rum2LuftSetp (reg. 128): skalering af trykindgang, klm. 13 (1000 -> 10V)

         Rum2:
         Fortegn af 'System.Setup.Reg.Rum1LuftSetp' (reg. 126 ) bestemmer fortegn af Trykinput2 og Tryksetpunkt2
            -1..+1 :  fortegn af Trykinput2 og Tryksetpunkt2, Tryksignal fra motor via input fra 938/klm 13
            -10..+10: fortegn af Trykinput2 og Tryksetpunkt2, Tryksignal fra motor serielt via MBreg. 202
    ----------------------------------------------------------------------------------------------------------------------*/

    if(System.Setup.Reg.TrykRegEnable)
    {
      if((Rum1TrykSetp_Shadow > 1) OR(Rum1TrykSetp_Shadow < -1))
        TrykSetpunkt = abs(Rum1TrykSetp_Shadow); // (reg. 125) 0..1000 / 0..100,0 Pa

        // Danotek :
        //---------------------------------------------------------------------------------
      else if(System.Setup.Reg.AntalSerTrykVisning) // reg. 147
        TrykSetpunkt = abs(TrykSetpunktTrykvisning);
      else
        TrykSetpunkt = (int) (((long) Ain[SETP1_IDX] * System.Setup.Reg.Rum2TrykSetp) / 1000); // klm. 14  (0..10V / 0..1000 / 0..100,0 Pa)

      if(abs(System.Setup.Reg.Rum1LuftSetp) < 10) // reg. 126
        TrykInput = (int) (((long) Ain[TRYK1_IDX] * System.Setup.Reg.Rum2LuftSetp) / 1000); // klm. 13  (0..10V / 0..1000 / 0..100,0 Pa)
      else
        TrykInput = TrykLab_SidsteSerielVaerdi;
// JA_TRYKOFFSET        TrykInput = abs(MBHoldingRegs.HoldingRegs.TrykLab); // Tryk i lab ( MB 202 )

      TrykSetpunkt2 = Ain[SETP2_IDX]; // klm. 16  (0..10V / 0..1000 / 0..100,0 Pa)
      TrykInput2 = Ain[TRYK2_IDX]; // klm. 15  (0..10V / 0..1000 / 0..100,0 Pa)

      /* Trykregulering # 1 (m. analog output A2):
      ------------------------------------------------------------------*/
      if(!Timeout(TIMER_REGDELAY) AND ((TrykRegEnableMode.rem <= 2) OR (TrykRegEnableMode.rem == 4)))//DT-002
      { /* styresignal */
        if(System.Setup.Reg.TrykSpringEnable == 1)
        { // motor følger lugesignal
          if(System.Setup.Reg.TrykSpringPos)
            Aout1 = Ain[LAAGE_IDX];
          else Aout1 = AIO_FS - Ain[LAAGE_IDX];
          Aout1 /= 2;
          Aout1 = (int) ((Aout1 * Setup.GainAout1B) + Setup.MinAout1B); // A2  (trykreg.)
          Aout1 += AOUT1_OFFSET;
        }
        else if(System.Setup.Reg.TrykSpringEnable == 2)
        { // tryksetpunkt korrigeres med offset
          if(LugeFlytPos)
            Aout1 = TrykSetpunkt - System.Setup.Reg.LugeFlytSpring;
          else Aout1 = TrykSetpunkt + System.Setup.Reg.LugeFlytSpring;
          Aout1 = (int) ((Aout1 * Setup.GainAout1A) + Setup.MinAout1A); // A2  (trykreg.)
          if(Aout1 > (AOUT1_OFFSET - AOUT1_SAFE))
            Aout1 = AOUT1_OFFSET - AOUT1_SAFE;
        }
        else Aout1 = 0;
      }
      else
      { /* setpunktsignal */
        if(DoorOpenR1 AND ((TrykRegEnableMode.rem <= 2) OR (TrykRegEnableMode.rem == 4)))//DT-002
        { /* dør er åben - trykreg. låses */
          Aout1 = TrykInput;
          InitTimer(TIMER_DOORDELAY, (long) System.Setup.Reg.DoorDelay * 1000);
        }
        else
        { /* dør er lukket */
          if(!Timeout(TIMER_DOORDELAY))
            Aout1 = TrykInput;
          else Aout1 = TrykSetpunkt;
        }
        Aout1 = (int) ((Aout1 * Setup.GainAout1A) + Setup.MinAout1A); // A2  (trykreg.)
        if(System.Setup.Reg.TrykSpringEnable)
        {
          if(Aout1 > (AOUT1_OFFSET - AOUT1_SAFE))
            Aout1 = AOUT1_OFFSET - AOUT1_SAFE;
        }

        /* Check om tryk er ok (balance):     pop
        ------------------------------------------------------*/
        if((TrykInput - TrykSetpunkt) > (System.Setup.Reg.BalanceSetp * 10) OR
          (TrykSetpunkt - TrykInput) > (System.Setup.Reg.BalanceSetp * 10))
        {
          if(Timeout(TIMER_TRYKALARMDELAY))
          {
            if(System.Setup.Reg.BalanceX1_33)
              SetDout(DINOUT_DRIFT, 0);
            //if (Drift) Alarm = 1;
            //MBHoldingRegs.HoldingRegs.TrykRum1Ok = 0;
            TrykFejl = 1;
            if((System.Setup.Reg.AlarmRel == ALARMREL_TRYK) OR(System.Setup.Reg.AlarmRel == ALARMREL_TRYK_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL_INV))
              AlarmRel = 1;
          }
        }
        else
        {
          if(System.Setup.Reg.BalanceX1_33)
            SetDout(DINOUT_DRIFT, 1);
          //MBHoldingRegs.HoldingRegs.TrykRum1Ok = 1;
          TrykFejl = 0;
          InitTimer(TIMER_TRYKALARMDELAY, (long) System.Setup.Reg.TrykAlarmDelay * 1000);
        }
      }


      /* Trykregulering # 2 (m.. analog output A1):
      ------------------------------------------------------------------*/
      if(!System.Setup.Reg.OffsetDinEnable AND !System.Setup.Reg.ExtBuzzerX2_34 AND(System.Setup.Reg.Blitz4FlowAntal == 0) AND(System.Setup.Reg.TavsAlarmAktiv != 2))
      { // din = dørkontaktindgange
        if(DoorOpenR2)
        { /* dør er åben - trykreg. låses */
          if(System.Setup.Reg.DoutEnable)
          {
            if(!GetDin(DIO_X2_32))
              SetDout(DINOUT_DOOROPEN, 1);
            else SetDout(DINOUT_DOOROPEN, 0);
          }
          else
          {
            SetDout(DINOUT_DOOROPEN, 1);
            InitTimer(TIMER_DOORDELAY2, (long) System.Setup.Reg.DoorDelay * 1000);
          }
        }
        else
        { /* dør er lukket */
          if(!Timeout(TIMER_DOORDELAY2))
            SetDout(DINOUT_DOOROPEN, 1);
          else SetDout(DINOUT_DOOROPEN, 0);
        }
      }

      TrykInput -= System.Setup.Reg.TrykFunk; // Offset for visning via MODBUS reg 202 (og alarmpanel)
      TrykSetpunkt -= System.Setup.Reg.TrykFunk; // Offset for visning via MODBUS reg 204 (og alarmpanel)
      if((TrykRegEnableMode.quot >= 1) AND (TrykRegEnableMode.quot <= 8))
      { // fortegn bestemmes af digital indgang (X2/30...)
        if(GetDin(DIO_X2_30 + TrykRegEnableMode.quot - 1))
        {
          TrykInput = -TrykInput;
          TrykSetpunkt = -TrykSetpunkt;
          TrykInput2 = -TrykInput2;
          TrykSetpunkt2 = -TrykSetpunkt2;
        }
      }
      else
      { // fortegn bestemmes af reg. 125 og 126
        if(Rum1TrykSetp_Shadow < 0) // reg. 125
        { // korrekt fortegn for modbusregistre 202 og 204
          TrykInput = -TrykInput;
          TrykSetpunkt = -TrykSetpunkt;
        }
        if(System.Setup.Reg.Rum1LuftSetp < 0) // reg. 126
        { // korrekt fortegn for modbusregistre 203 og 205
          TrykInput2 = -TrykInput2;
          TrykSetpunkt2 = -TrykSetpunkt2;
        }
      }
    }


    /*----------------------------------
    Opdatering af udgange:
    Alarmlyd/lys.
    -----------------------------------*/
    TrigWatchDog();

    /* Check Lys ON/OFF:
    -------------------------------*/
    if ( ( System.Setup.Reg.Relay1Follow % 10 ) == REL1_LIGHTMODE )
    {
      if ( Lys )
      {
        if ( System.Setup.Reg.Relay1Follow < 10 )
        {
          SetRelOut( REL_LYS, 1 );
        }
        else
        {
          SetRelOut( REL_LYS, 0 );
        }
      }
      else 
      {
        if ( System.Setup.Reg.Relay1Follow < 10 )
        {
          SetRelOut( REL_LYS, 0 );
        }
        else
        {
          SetRelOut( REL_LYS, 1 );
        }
      }
    }

    /* Flag for lys og lyd pulser:
    -----------------------------------------*/
    if(Timeout(TIMER_LYDPULS))
    {
      if(!LydPuls)
      {
        LydPuls = 1;
        if(!AutoLukAlarm)
          InitTimer(TIMER_LYDPULS, LYD_PULS);
        else InitTimer(TIMER_LYDPULS, LYD_PULS_KORT);
      }
      else
      {
        LydPuls = 0;
        if(!AutoLukAlarm)
          InitTimer(TIMER_LYDPULS, LYD_PULS);
        else InitTimer(TIMER_LYDPULS, LYD_PAUSE);
      }
    }



    /* Analoge udgange:
    ---------------------------------------------------------------------------------*/
    /* Summering: ( idx0..3, Idx8..9)
    ----------------------------------*/
    AinNbr = System.Setup.Reg.AinNbr;
    if((System.Setup.Reg.A1Rumsug != 0) OR(System.Setup.Reg.A2Rumsug != 0))
    { // rumsug aktiv
      AinNbr -= 1;
      if(AinNbr < 1)
        AinNbr = 1;
    }

    //AinSum = 0;		// total sum - anvendes ikke mere
    for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
      AoSum[AoIdx] = 0;

    for (Idx = 0; Idx < System.Setup.Reg.AinNbr; Idx++)
    { // summering af lokale analoge indgange:
      if(System.Setup.Reg.SumBox == 0)
      {
        if(Idx >= ANTALIDX_GRP1)
          AinForSum = Ain[Idx + OFFSETIDX_GRP2];
        else AinForSum = Ain[Idx];
      }
      else AinForSum = Ain[Idx];

      //AinSum += AinForSum;
      for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
      {
        if((Idx >= System.Setup.Reg.AoutSumStart[AoIdx]) AND(Idx <= (System.Setup.Reg.AoutSumStart[AoIdx] + System.Setup.Reg.AoutSumAntal[AoIdx] - 1)))
          AoSum[AoIdx] += AinForSum;
      }
    }
    MBAoSum = 0;
    for (Idx = 0; Idx <= System.Setup.Reg.AntalSerStyring; Idx++) // antal serielle styringer + master (sumboks)
    { // summering af luftmængder fra eksterne / serielt forbundne styringer hvis ch 1 != 0 (ikke tom):
      if(MBHoldingRegs.HoldingRegs.SystemDetails[(Idx * 32) + 0] != 0) // kanal 1,  type
        AinForSum = MBHoldingRegs.HoldingRegs.SystemDetails[(Idx * 32) + 5]; // kanal 1, luftmængde
      else AinForSum = 0;

      for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
      { // eksterne styringer har nr. 10...35  i register System.Setup.Reg.AoutSumStart[1..4]
        if(((Idx + 10) >= System.Setup.Reg.AoutSumStart[AoIdx]) AND((Idx + 10) <= (System.Setup.Reg.AoutSumStart[AoIdx] + System.Setup.Reg.AoutSumAntal[AoIdx] - 1)))
          AoSum[AoIdx] += AinForSum;
      }
      MBAoSum += AinForSum;
    }
    if(MasterMode)
      MBHoldingRegs.HoldingRegs.LuftIndblaesning = AoSum[2];

    //if ( (AinSum > Setup.SumScale.Max) AND (System.Setup.Reg.SumAlarmBlitz == 1) )	   
    //      BlitzAlarm = 1;

    if(System.Setup.Reg.SumBox == 0)
    {
      for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
        if(System.Setup.Reg.AoutSumAntal[AoIdx] > 0)
          AoSum[AoIdx] = AoSum[AoIdx] / System.Setup.Reg.AoutSumAntal[AoIdx];
    }
    else
    {
      for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
        AoSum[AoIdx] = (int) (((AoSum[AoIdx] - Setup.SumScale[AoIdx].Min) * Setup.SumScale[AoIdx].Gain) + 0.5);
    }
    if(AoSum[2] > AIN_ALARM) // A3 sum
    {
      if((System.Setup.Reg.SumAlarmBlitz == 1) OR(System.Setup.Reg.SumAlarmBlitz == 3))
        BlitzAlarm = 1;
      if((System.Setup.Reg.SumAlarmBlitz == 2) OR(System.Setup.Reg.SumAlarmBlitz == 3))
      {
        Alarm = 1;
        //TrykFejl = 1;
      }
    }

    for (AoIdx = 0; AoIdx < AOUT_NBR; AoIdx++)
    {
      if(AoSum[AoIdx] > AIO_FS)
        AoSum[AoIdx] = AIO_FS;
      if(AoSum[AoIdx] < 0)
        AoSum[AoIdx] = 0;
    }

    /* Rumsug A1 eller A2:
  ------------------------------------------------------------------------------------------------*/
    if((System.Setup.Reg.A1Rumsug != 0) OR(System.Setup.Reg.A2Rumsug != 0))
    {
      //AoSum[2] *= System.Setup.Reg.AoutSumAntal[2];
      RumSugForA3 = (int) (Ain[System.Setup.Reg.AinNbr - 1] * ((float) System.Setup.Reg.RumsugScale / System.Setup.Reg.IblScale)); // rumsug andel
      //MBHoldingRegs.HoldingRegs.SerPsugAlarm[20] = RumSugForA3; // test only !!!!!
      StinkSkabForA3 = (int) (AoSum[2] * ((float) System.Setup.Reg.StinkSkabScale / System.Setup.Reg.IblScale)); // stinkskabe andel
      //MBHoldingRegs.HoldingRegs.SerPsugAlarm[21] = StinkSkabForA3; // test only !!!!!

      if((System.Setup.Reg.A2Rumsug != 2) AND(System.Setup.Reg.A2Rumsug != 12) AND(System.Setup.Reg.A2Rumsug != 14) AND(System.Setup.Reg.A2Rumsug != 24) AND
        (System.Setup.Reg.A1Rumsug != 2) AND(System.Setup.Reg.A1Rumsug != 12) AND(System.Setup.Reg.A1Rumsug != 14) AND(System.Setup.Reg.A1Rumsug != 24))
      { // rumsug mode 1 (eller 11 eller 13 eller 23)
        RumsugKorrA3 = StinkSkabForA3 - RumsugKorrA3;
        //MBHoldingRegs.HoldingRegs.SerPsugAlarm[22] = RumsugKorrA3; // test only !!!!!
        RumsugKorr = (int) (AoSum[2] * ((float) System.Setup.Reg.StinkSkabScale / System.Setup.Reg.RumsugScale)); // sum af udsuget luft fra stinkskabe (excl. rumsug)
        //MBHoldingRegs.HoldingRegs.SerPsugAlarm[23] = RumsugKorr; // test only !!!!!
      }
      else
      { // rumsug mode 2 (eller 12 eller 14 eller 24)
        RumsugKorrA3 = -RumsugKorrA3;
        RumsugKorr = 0;
      }

      /*  Hvis temp. indgang for rumsug er <= min. (intet kølekrav) må rumsug reduceres
        hvis stinkskabe åbnes.
        Når rumsug er helt lukket adderes resten til indblæsningen (A3).
      ---------------------------------------------------------------------------------------*/
      //if (Ain[System.Setup.Reg.AinNbr-1] < System.Setup.Reg.MinAinRumsug)
      //	{
      //    	RumsugKorr = AoSum[2] - Ain[System.Setup.Reg.AinNbr-1];	// sum af udsuget luft fra stinkskabe (excl. rumsug)
      //	}
      if(RumsugKorr < 0)
        RumsugKorr = 0;
    }

    /* Skalering:
    --------------------*/
    if(System.Setup.Reg.SumBox >= 3)
    {
      Aout3 = (int) ((AoSum[3] * Setup.GainAout3) + Setup.MinAout3); // A4 (udsugning)			
      Aout3UScale = AoSum[3] + OffsetA4;
      ;
    }

    /* 	Hvis rumsugsfunktion er valgt fratrækkes stinkskabenes indblæsningskrav
      således at A3 (indblæsning) ikke ændres så længe udsugningen via rumsuget kan reduceres.
    -------------------------------------------------------------------------------------------------------------------*/
    if((System.Setup.Reg.A1Rumsug != 0)OR(System.Setup.Reg.A2Rumsug != 0))
    {
      Aout2 = (int) (((RumSugForA3 + StinkSkabForA3 - RumsugKorrA3) * Setup.GainAout2) + Setup.MinAout2 - OffsetA3); // A3   (indblæsning)
      Aout2UScale = (int) (RumSugForA3 + StinkSkabForA3 - RumsugKorrA3);
      A3Overskud = (int) ((Setup.MaxAout2 - Aout2) * ((float) System.Setup.Reg.IblScale / System.Setup.Reg.RumsugScale));
      if(A3Overskud < 0)
      { // A3 (indblæsning i max))
        Aout2 = Setup.MaxAout2;
        Aout2UScale = 1000;
      }
      A3Overskud /= Setup.GainAout2;
      if((System.Setup.Reg.A2Rumsug != 2) AND(System.Setup.Reg.A2Rumsug != 12) AND(System.Setup.Reg.A2Rumsug != 14) AND(System.Setup.Reg.A2Rumsug != 24) AND
        (System.Setup.Reg.A1Rumsug != 2) AND(System.Setup.Reg.A1Rumsug != 12) AND(System.Setup.Reg.A1Rumsug != 14) AND(System.Setup.Reg.A1Rumsug != 24))
        A3Overskud = 0; // mode 1, 11, 13 eller 23
      RumsugKorr -= A3Overskud;
      if(RumsugKorr < 0)
        RumsugKorr = 0;
    }
    else
    {
      if(System.Setup.Reg.SumBox < 2) // Danotek 3
      { // Danotek 3
        Aout2 = (int) ((Aout3UScale * Setup.GainAout2) + Setup.MinAout2); // A4 signal -> A3 (+ A3 skalering)   // Danotek 3
        Aout2UScale = (int) ((float) Aout3UScale * System.Setup.Reg.StinkskabAndel / 1000 + OffsetA3 + 0.5); // Danotek 3
      } // Danotek 3
      else
      {
        Aout2 = (int) ((AoSum[2] * Setup.GainAout2) + Setup.MinAout2);
        Aout2UScale = (int) ((float) AoSum[2] * System.Setup.Reg.StinkskabAndel / 1000 + OffsetA3 + 0.5);
      }
    }
    Aout2UScale = (int) ((float) Aout2UScale * 1000 / System.Setup.Reg.EnergipanelMax + 0.5);


    if(System.Setup.Reg.A1Rumsug != 0)
    { // A1 rumsug
      //Aout0 = Ain[System.Setup.Reg.AinNbr-1] - (RumsugKorr + OffsetA3);  // A1 (rumsug) fratrækkes 'overskud fra A3'
      //RumsugKorrA3 = (int)(-Aout0 * ((float)System.Setup.Reg.RumsugScale / System.Setup.Reg.IblScale));
      //Aout0 = (int)((Aout0 * Setup.GainAout0) + Setup.MinAout0);
      Aout0 = (int) (((Ain[System.Setup.Reg.AinNbr - 1] - RumsugKorr) * Setup.GainAout0) + Setup.MinAout0) - ((float) OffsetA3 * System.Setup.Reg.StinkskabAndel / 1000); // A1 (rumsug) fratrækkes 'overskud fra A3'
      RumsugKorrA3 = (int) (((-Aout0 + System.Setup.Reg.A1MinOut) / Setup.GainAout0) * ((float) System.Setup.Reg.RumsugScale / System.Setup.Reg.IblScale));

      if(RumsugKorrA3 < 0)
        RumsugKorrA3 = 0;

      if(Aout0 < System.Setup.Reg.A1MinOut)
        Aout0 = System.Setup.Reg.A1MinOut;
    }
    else
    {
      if(System.Setup.Reg.FlowInputA1 == 0)
        Aout0 = AoSum[0];
      else
      { //  Flow input #X til A1
        Aout0 = (int) ((Flow[System.Setup.Reg.FlowInputA1 - 1] - System.Setup.Reg.FlowInputA1Min) * (float) System.Setup.Reg.FlowInputA1Max / 1000);
        if(Aout0 < 0)
          Aout0 = 0;
        if(Aout0 > 1000)
          Aout0 = 1000;
      }
      Aout0 = (int) ((Aout0 * Setup.GainAout0) + Setup.MinAout0); // A1   (CTS)
    }
    //}

    if(!System.Setup.Reg.TrykRegEnable)
    {
      if(System.Setup.Reg.A2Rumsug != 0)
      { // A2 rumsug
        Aout1 = (int) (((Ain[System.Setup.Reg.AinNbr - 1] - RumsugKorr) * Setup.GainAout1A) + Setup.MinAout1A) - ((float) OffsetA3 * System.Setup.Reg.StinkskabAndel / 1000); // A2 (rumsug) fratrækkes 'overskud fra A3'
        RumsugKorrA3 = (int) (((-Aout1 + System.Setup.Reg.A2MinOut) / Setup.GainAout1A) * ((float) System.Setup.Reg.RumsugScale / System.Setup.Reg.IblScale));


        if(RumsugKorrA3 < 0)
          RumsugKorrA3 = 0;

        if(Aout1 < System.Setup.Reg.A2MinOut)
          Aout1 = System.Setup.Reg.A2MinOut;
        //MBHoldingRegs.HoldingRegs.SerPsugAlarm[24] = RumsugKorrA3; // test only !!!!!
      }
      else
        Aout1 = (int) ((AoSum[1] * Setup.GainAout1A) + Setup.MinAout1A); // A2
    }

    /* A3 offsetkorrektion via MODBUS.
     Korrektionsværdiområde: -1000..+1000 / -100,0..+100,0%
     --------------------------------------------------------------------------------*/
    if(Timeout(TIMER_A3_MBTIMEOUT))
      MBHoldingRegs.HoldingRegs.A3OffsetAdd = 0;
    else
    {
      if(MBHoldingRegs.HoldingRegs.A3OffsetAdd >= 0)
      { // adder A3 MB tillæg (hvis der er plads)
        OffsetA3Temp = (int) (((long) System.Setup.Reg.MBA3OffsetMax * MBHoldingRegs.HoldingRegs.A3OffsetAdd) / 1000);
        if((OffsetA3 + OffsetA3Temp) <= System.Setup.Reg.MBA3OffsetMax)
          OffsetA3 += OffsetA3Temp;
        else if((System.Setup.Reg.MBA3OffsetMax - OffsetA3) >= 0)
          OffsetA3 += System.Setup.Reg.MBA3OffsetMax - OffsetA3;
      }
      else // korrektion negativ
      { // fratræk A3 MB tillæg (hvis der er plads).
        OffsetA3Temp = (int) (((long) System.Setup.Reg.MBA3OffsetMin * MBHoldingRegs.HoldingRegs.A3OffsetAdd) / 1000);
        if((OffsetA3 + OffsetA3Temp) >= -System.Setup.Reg.MBA3OffsetMin)
          OffsetA3 += OffsetA3Temp;
        else if((System.Setup.Reg.MBA3OffsetMin + OffsetA3) >= 0)
          OffsetA3 -= System.Setup.Reg.MBA3OffsetMin + OffsetA3;
      }
    }
    /* Offset rampe:    xyz
    --------------------------------------------------------*/
    if(Timeout(TIMER_OFFSETSAMPLE))
    {
      InitTimer(TIMER_OFFSETSAMPLE, OFFSET_SAMPLETIME);
      if(OffsetA1 > RampeA1)
      {
        RampeA1 += (float) abs(System.Setup.Reg.OffsetA1) * OffsetSamplePart;
        if(RampeA1 > OffsetA1)
          RampeA1 = OffsetA1;
      }
      else if(OffsetA1 < RampeA1)
      {
        RampeA1 -= (float) abs(System.Setup.Reg.OffsetA1) * OffsetSamplePartLuk;
        if(RampeA1 < OffsetA1)
          RampeA1 = OffsetA1;
      }

      if(OffsetA2 > RampeA2)
      {
        RampeA2 += (float) abs(System.Setup.Reg.OffsetA2) * OffsetSamplePart;
        if(RampeA2 > OffsetA2)
          RampeA2 = OffsetA2;
      }
      else if(OffsetA2 < RampeA2)
      {
        RampeA2 -= (float) abs(System.Setup.Reg.OffsetA2) * OffsetSamplePartLuk;
        if(RampeA2 < OffsetA2)
          RampeA2 = OffsetA2;
      }

      if(OffsetA3 > RampeA3)
      {
        RampeA3 += (float) abs(System.Setup.Reg.OffsetA3) * OffsetSamplePart;
        if(RampeA3 > OffsetA3)
          RampeA3 = OffsetA3;
      }
      else if(OffsetA3 < RampeA3)
      {
        RampeA3 -= (float) abs(System.Setup.Reg.OffsetA3) * OffsetSamplePartLuk;
        if(RampeA3 < OffsetA3)
          RampeA3 = OffsetA3;
      }

      if(OffsetA4 > RampeA4)
      {
        RampeA4 += (float) abs(System.Setup.Reg.OffsetA4) * OffsetSamplePart;
        if(RampeA4 > OffsetA4)
          RampeA4 = OffsetA4;
      }
      else if(OffsetA4 < RampeA4)
      {
        RampeA4 -= (float) abs(System.Setup.Reg.OffsetA4) * OffsetSamplePartLuk;
        if(RampeA4 < OffsetA4)
          RampeA4 = OffsetA4;
      }
    }

    /* Offset:
    --------------------*/
    Aout0 += (int) RampeA1;
    Aout1 += (int) RampeA2;
    Aout2 += (int) RampeA3;
    Aout3 += (int) RampeA4;
    if(!Drift)
      Aout2 += System.Setup.Reg.OffsetA3Off;
    if(Aout2 > (Setup.MaxAout2 * 1.1))
    {
      if((System.Setup.Reg.SumAlarmBlitz == 1) OR(System.Setup.Reg.SumAlarmBlitz == 3))
        BlitzAlarm = 1;
      if((System.Setup.Reg.SumAlarmBlitz == 2) OR(System.Setup.Reg.SumAlarmBlitz == 3))
      {
        Alarm = 1;
      }
    }

    // Skævvridning af luftmængde via MB reg #207
    if ( MBHoldingRegs.HoldingRegs.SkaevLuftMaengde > 0 )
    {
      // Tilføj luftmængde til A3
      Aout2 = Aout2 + 100l * MBHoldingRegs.HoldingRegs.SkaevLuftMaengde / System.Setup.Reg.OffsetAirPrV; // DAC tick 100 pr V
    }
    else if ( MBHoldingRegs.HoldingRegs.SkaevLuftMaengde < 0 )
    {
      // Tilføj luftmængde til A1. NB mod bus er negativ, men skal lægges til positivt
      Aout0 = Aout0 - 100l * MBHoldingRegs.HoldingRegs.SkaevLuftMaengde / System.Setup.Reg.OffsetAirPrV;
    }

    /* Begrænsning:
    --------------------*/
    if(MotorAlarm AND System.Setup.Reg.A1AlarmEnable AND(System.Setup.Reg.FlowInputA1 == 0))
      Aout0 = System.Setup.Reg.A1AlarmNiveau;

    if(Aout0 > AIO_FS)
      Aout0 = AIO_FS;
    if(Aout0 < System.Setup.Reg.A1MinOut)
      Aout0 = System.Setup.Reg.A1MinOut;
    if(Aout1 > AIO_FS)
      Aout1 = AIO_FS;
    if(Aout1 < System.Setup.Reg.A2MinOut)
      Aout1 = System.Setup.Reg.A2MinOut;

    if(System.Setup.Reg.A3OutMax)
      {
      if(Aout2 > System.Setup.Reg.A3OutMax)
        Aout2 = System.Setup.Reg.A3OutMax;
      }
    if(Aout2 > AIO_FS)
      Aout2 = AIO_FS;
    if(Aout2 < 0)
      Aout2 = 0;
    
    if(Aout3 > AIO_FS)
      Aout3 = AIO_FS;
    if ( Drift )
      {
      if(Aout3 < System.Setup.Reg.MinOutUdsug)
        {
        Rampe += (System.Setup.Reg.MinOutUdsug - Aout3);
        Aout3 = System.Setup.Reg.MinOutUdsug;
        }
      }
    else
      {
      if ( System.Setup.Reg.A4OffMin == 2 ) // Set output til 0 i reg50 = 2, når man ikke er i drift
        {
        Aout3 = 0;
        }
      }
    if(Aout3 > System.Setup.Reg.MaxFlowregRampe)
      {
      Rampe -= (Aout3 - System.Setup.Reg.MaxFlowregRampe);
      }

    if((MBDrift == 0) AND(System.Setup.Reg.MBAoutMin != 0))
      {
      Aout0 = Aout1 = Aout2 = Aout3 = System.Setup.Reg.MBAoutMin;
      }

    SetAout(Aout3, AOUT_MOTOR); // A4 (udsugning - skab)
    SetAout(Aout2, AOUT_VOL); // A3 (indblæsning)
    SetAout(Aout1, AOUT_SETP); // A2 (trykreg. m.v.)
    SetAout(Aout0, AOUT_CTS); // A1 (CTS)
    TrigWatchDog();



    /* Alarm digital udg. og Buzzer:
    -----------------------------------------*/
    if(Alarm OR AutoLukAlarm OR(StinkskabFejlkode == SSKFC_FLOW))
    {
      if(Timeout(TIMER_ALARMDELAY))
      {
        if(LydPuls)
        {
          if((System.Setup.Reg.PanelEnable == 1) OR(System.Setup.Reg.PanelEnable == 3))
            SetDout(DINOUT_ALARM, 1);
          if((AlarmLyd) AND(!AfstilLyd) AND !TavsAlarm)
          {
            BUZZER = 1;
            IOMODE_BUZZER_OPT = 0; /* output */
            BUZZER_OPT = 1;
            if(/*!System.Setup.Reg.OffsetDinEnable AND*/ System.Setup.Reg.ExtBuzzerX2_34 AND(System.Setup.Reg.Blitz4FlowAntal == 0) AND(System.Setup.Reg.TavsAlarmAktiv != 2))
              SetDout(DINOUT_DOOROPEN, 1);
          }
        }
        else
        {
          if((System.Setup.Reg.PanelEnable == 1) OR(System.Setup.Reg.PanelEnable == 3))
            SetDout(DINOUT_ALARM, 0);
          BUZZER = 0;
          IOMODE_BUZZER_OPT = 1; /* input */
          BUZZER_OPT = 0;
          if(/*!System.Setup.Reg.OffsetDinEnable AND*/ System.Setup.Reg.ExtBuzzerX2_34 AND(System.Setup.Reg.Blitz4FlowAntal == 0) AND(System.Setup.Reg.TavsAlarmAktiv != 2))
            SetDout(DINOUT_DOOROPEN, 0);
        }
      }
    }
    else
    {
      if((System.Setup.Reg.PanelEnable == 1) OR(System.Setup.Reg.PanelEnable == 3))
      {
        if(Drift)
          SetDout(DINOUT_ALARM, 0);
        else SetDout(DINOUT_ALARM, (System.Setup.Reg.LugePosDrift BITAND 0x0001) ? 0 : 1);
      }
      BUZZER = 0;
      IOMODE_BUZZER_OPT = 1; /* input */
      BUZZER_OPT = 0;
      if(/*!System.Setup.Reg.OffsetDinEnable AND*/ System.Setup.Reg.ExtBuzzerX2_34 AND(System.Setup.Reg.Blitz4FlowAntal == 0) AND(System.Setup.Reg.TavsAlarmAktiv != 2))
        SetDout(DINOUT_DOOROPEN, 0);
      AfstilLyd = 0;
      InitTimer(TIMER_ALARMDELAY, (long) System.Setup.Reg.AlarmDelay * 1000);
    }


    /* Alarmrelæ, offsetrelæ:
    --------------------------------------*/
    //if ( ( (System.Setup.Reg.LysToggle == DRIFT_NT_LYS_T) OR (System.Setup.Reg.LysToggle == DRIFT_T_LYS_T) ) /*AND (DriftRelMode != DRIFT_REL2) AND (DriftRelMode != DRIFT_NREL2)*/ AND 
    //     (System.Setup.Reg.PirEnable != PIR_RED_ONOFF) AND (System.Setup.Reg.PirEnable != PIR_RED_LYSONOFF) AND (System.Setup.Reg.PirEnable != PIR_RED_ONOFF_LYD) AND (System.Setup.Reg.PirEnable != PIR_RED_LYSONOFF_LYD) )
    {
      //if ( (System.Setup.Reg.AlarmRel == ALARMREL_OFFSET) OR (System.Setup.Reg.AlarmRel == ALARMREL_OFFSET_INV) )
      { // offsetrelæ
        if((OffsetAktiveret /*AND (System.Setup.Reg.AlarmRel == ALARMREL_OFFSET)) OR (!OffsetAktiveret AND (System.Setup.Reg.AlarmRel == ALARMREL_OFFSET_INV)*/))
          
        {
          SetAnyRelOut(RELFUNC_OFFSET, 1);
        }
        else 
        {
          if(Rel24V_block == 0)
          {
            SetAnyRelOut(RELFUNC_OFFSET, 0);
          }
        }
      }
      //else  // alarmrelæ
      {
        if(PanelAlarmRel)
          AlarmRel = 1;
        if(MBHoldingRegs.HoldingRegs.AlarmLab AND((System.Setup.Reg.AlarmRel == ALARMREL_GLOBAL) OR(System.Setup.Reg.AlarmRel == ALARMREL_GLOBAL_INV)))
          AlarmRel = 1;
        if((AlarmRel AND((System.Setup.Reg.AlarmRel == ALARMREL_TRYK) OR(System.Setup.Reg.AlarmRel == ALARMREL_FLOW) OR(System.Setup.Reg.AlarmRel == ALARMREL_EXT) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL) OR(System.Setup.Reg.AlarmRel == ALARMREL_GLOBAL))) OR
          (!AlarmRel AND((System.Setup.Reg.AlarmRel == ALARMREL_TRYK_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_FLOW_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_EXT_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_ALL_INV) OR(System.Setup.Reg.AlarmRel == ALARMREL_GLOBAL_INV))))
          SetAnyRelOut(RELFUNC_ALARM, 0);
        else SetAnyRelOut(RELFUNC_ALARM, 1);
      }
    }


    /* Check PS flowalarm - blitz 1:
    ------------------------------------------------------*/
    if(PSFlowAlarm1 OR BlitzAlarm OR((FlowAlarm OR MotorAlarm) AND System.Setup.Reg.FlowAlarmBlitz))
    {
      if(System.Setup.Reg.Blitz1Mode == BM_ON)
        SetDout(DOUT_BLITZ, 1);
      else if(System.Setup.Reg.Blitz1Mode == BM_OFF)
        SetDout(DOUT_BLITZ, 0);
      else if(System.Setup.Reg.Blitz1Mode == BM_BLINK)
      {
        if(LydPuls) SetDout(DOUT_BLITZ, 1);
        else SetDout(DOUT_BLITZ, 0);
      }
    }
    else
    {
      if(System.Setup.Reg.Blitz1Mode == BM_ON)
        SetDout(DOUT_BLITZ, 0);
      else if(System.Setup.Reg.Blitz1Mode == BM_OFF)
        SetDout(DOUT_BLITZ, 1);
      else if(System.Setup.Reg.Blitz1Mode == BM_BLINK)
        SetDout(DOUT_BLITZ, 0);
      if(!AfstilLyd)
        AfstilBlitzLyd = 0;
    }

    /* Check PS flowalarm - blitz 2:
    ------------------------------------------------------*/
    if(PSFlowAlarm2)
    {
      if(System.Setup.Reg.Blitz2Mode == BM_ON)
        SetDout(DOUT_BLITZ2, 1);
      else if(System.Setup.Reg.Blitz2Mode == BM_OFF)
        SetDout(DOUT_BLITZ2, 0);
      else if(System.Setup.Reg.Blitz2Mode == BM_BLINK)
      {
        if(LydPuls) SetDout(DOUT_BLITZ2, 1);
        else SetDout(DOUT_BLITZ2, 0);
      }
    }
    else
    {
      if(System.Setup.Reg.Blitz2Mode == BM_ON)
        SetDout(DOUT_BLITZ2, 0);
      else if(System.Setup.Reg.Blitz2Mode == BM_OFF)
        SetDout(DOUT_BLITZ2, 1);
      else if(System.Setup.Reg.Blitz2Mode == BM_BLINK)
        SetDout(DOUT_BLITZ2, 0);
    }


    /* Check PS flowalarm - blitz 3:
    ------------------------------------------------------*/
    if(System.Setup.Reg.Blitz3FlowAntal > 0)
    {
      if(PSFlowAlarm3)
      {
        if(System.Setup.Reg.Blitz3Mode == BM_ON)
          SetDout(DOUT_BLITZ3, 1);
        else if(System.Setup.Reg.Blitz3Mode == BM_OFF)
          SetDout(DOUT_BLITZ3, 0);
        else if(System.Setup.Reg.Blitz3Mode == BM_BLINK)
        {
          if(LydPuls) SetDout(DOUT_BLITZ3, 1);
          else SetDout(DOUT_BLITZ3, 0);
        }
      }
      else
      {
        if(System.Setup.Reg.Blitz3Mode == BM_ON)
          SetDout(DOUT_BLITZ3, 0);
        else if(System.Setup.Reg.Blitz3Mode == BM_OFF)
          SetDout(DOUT_BLITZ3, 1);
        else if(System.Setup.Reg.Blitz3Mode == BM_BLINK)
          SetDout(DOUT_BLITZ3, 0);
      }
    }

    /* Check PS flowalarm - blitz 4:
    ------------------------------------------------------*/
    if(System.Setup.Reg.Blitz4FlowAntal > 0)
    {
      if(PSFlowAlarm4)
      {
        if(System.Setup.Reg.Blitz4Mode == BM_ON)
          SetDout(DOUT_BLITZ4, 1);
        else if(System.Setup.Reg.Blitz4Mode == BM_OFF)
          SetDout(DOUT_BLITZ4, 0);
        else if(System.Setup.Reg.Blitz4Mode == BM_BLINK)
        {
          if(LydPuls) SetDout(DOUT_BLITZ4, 1);
          else SetDout(DOUT_BLITZ4, 0);
        }
      }
      else
      {
        if(System.Setup.Reg.Blitz4Mode == BM_ON)
          SetDout(DOUT_BLITZ4, 0);
        else if(System.Setup.Reg.Blitz4Mode == BM_OFF)
          SetDout(DOUT_BLITZ4, 1);
        else if(System.Setup.Reg.Blitz4Mode == BM_BLINK)
          SetDout(DOUT_BLITZ4, 0);
      }
    }



    /* Blitzlyd:
    ----------------------------------------------*/
    if(TavsAlarm OR AfstilBlitzLyd OR AfstilLyd)
    {
      if(System.Setup.Reg.DoutEnable)
      {
        if(!GetDin(DIO_X2_32))
          SetDout(DOUT_TAVSBLITZ, 1);
        else SetDout(DOUT_TAVSBLITZ, 0);
      }
      else if(System.Setup.Reg.Blitz2FlowAntal == 0) // blitz 2 ikke aktiv
        SetDout(DOUT_TAVSBLITZ, 1);
    }
    else if(System.Setup.Reg.Blitz2FlowAntal == 0)
      SetDout(DOUT_TAVSBLITZ, 0);


    // Denne funktion er fjernet, for at give plads til styring af relæ via MOD bus
    /* Opdater relæ for lav/høj hastighed (A4)
    ----------------------------------------------*/
//    if((System.Setup.Reg.HighSpeedSetp != 0) /*AND ( DriftRelMode != DRIFT_RELX1 ) AND ( DriftRelMode != DRIFT_NRELX1 )*/)
/*    {
      if(Aout3UScale >= System.Setup.Reg.HighSpeedSetp)
        SetAnyRelOut(RELFUNC_HSPEED, 1);
      else if(Aout3UScale < (System.Setup.Reg.HighSpeedSetp - 20)) // hysterese: 2,0 %
        SetAnyRelOut(RELFUNC_HSPEED, 0);
    }*/

    // Relæ styres via MOD bus reg #209
    if ( MBHoldingRegs.HoldingRegs.SetRelayFromModBus != 0 )
      {
      SetAnyRelOut(RELFUNC_MODBUS, 1);
      }
    else
      {
      SetAnyRelOut(RELFUNC_MODBUS, 0);
      }
            


    /*--------------------------------------------------
    Kalibreringsfunktioner:
    ---------------------------------------------------*/
    if((2 > 3)/*PgmTast*/ AND !LydPuls)
    {
      DOUT_TXEN = 0; /* disable RS485 transmitter */
      IOMODE_TXEN = 1; /* input */
      IOMODE_TXEN_MB = 1; /* input */
      IOMODE_BUZZER_OPT = 1; /* input */
      Mode = (Mode1) ? 1 : 0;
      Mode |= (Mode2) ? 2 : 0;
      Mode |= (Mode4) ? 4 : 0;
      while (OpTast OR NedTast)
        TrigWatchDog(); /* afvent OP/NED taster deaktiveret */
      /*set_bit( TstLed );*/
      switch (Mode)
      {
        case 0:
          break;

        case 1:
          break;

        case 2:
          break;

        case 3:
          break;

        case 4:
          break;

        case 5:
          break;

        case 6:
          break;

        case 7:
          break;

        default:;
      }

      /*clear_bit( TstLed );*/
      /*clear_bit( OkLed );*/
      InitTimer(TIMER_FLOWALARM, 2000);
      while (!Timeout(TIMER_FLOWALARM))
        TrigWatchDog();
      IOMODE_BUZZER_OPT = 0; /* output */

    }



  } /* end hovedsl?jfe - master modul */
}



