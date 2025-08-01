  /*----------------------------------------------------------------------------*/
/* 包括头文件声明                                                             */
/*----------------------------------------------------------------------------*/
#include <windows.h>//Master include file for Windows applications
#include "cvi_db.h"
#include "inifile.h"
#include <ansi_c.h>//ANSI Standard C Library
#include <cvirte.h>//CVI Run-Time Engine DLL
#include <userint.h>//LabWindows/CVI User Interface Library
#include <utility.h>//LabWindows/CVI Utility Library
#include "common.icd"//公用的接口控制文档

/*----------------------------------------------------------------------------*/
/* 内部变量定义                                                               */
/*--------------e--------------------------------------------------------------*/
 CORRECTDATA  CalData; 
CORRECTDATA  g_tempCalData;
 SYSTEM_SETUP pSystemSetup[MAX_INSTRS_NUM];  
/*----------------------------------------------------------------------------*/
/* 内部函数声明                                                               */
/*----------------------------------------------------------------------------*/
void ShowSystemErrorMsg(int nStatusCode,int nClassCode,char *pMsg);//显示系统出错信息
void GetInstrRemoteCommandMsg(SYSTEM_SETUP systemsetup,char *pMsg);//取得仪器设备的程控接口命令串
int  ReleaseTDDllsBasedOnSystemSetup(SYSTEM_SETUP *g_SysSetup,char *pErrMsg);
int  LoadTDDllsBasedOnSystemSetup(SYSTEM_SETUP *g_SysSetup,int nInstrType,char *ProjectDir,char *pErrMsg);
int  InitializeOneDevice(SYSTEM_SETUP *g_SysSetup,int nNum,char *pErrMsg);
int LoadRemoteTestTDFromDllFile(char* pFilename,HMODULE *pDllModule);
/*----------------------------------------------------------------------------*/
/* 内部函数定义开始                                                           */
/*----------------------------------------------------------------------------*/
//////////////////////////////////////////////////////////////////////矢量网络分析仪 Begin of AutoCodes(16:04:27 06-08-2007)

//函数功能：初始化矢量网络分析仪所有专用函数句柄:不带共用函数
int InitVectorDllFunctions(HINSTANCE hDll)
{
  VectorInit = (DLL_VectorInit) GetProcAddress(hDll,"VectorInit");//得到函数句柄
  if(VectorInit == NULL){
    return -1;
    };
  VectorReset = (DLL_VectorReset) GetProcAddress(hDll,"VectorReset");//得到函数句柄
  if(VectorReset == NULL){
    return -1;
    };
  VectorLoadSyscal = (DLL_VectorLoadSyscal) GetProcAddress(hDll,"VectorLoadSyscal");//得到函数句柄
  if(VectorLoadSyscal == NULL){
    return -1;
    };
	
  VectorConfigMeasType = (DLL_VectorConfigMeasType) GetProcAddress(hDll,"VectorConfigMeasType");//得到函数句柄
  if(VectorConfigMeasType == NULL){
    return -1;
    };
  VectorSourceOutputState = (DLL_VectorSourceOutputState) GetProcAddress(hDll,"VectorSourceOutputState");//得到函数句柄
  if(VectorSourceOutputState == NULL){
    return -1;
    };
  VectorConfigScaleRef = (DLL_VectorConfigScaleRef) GetProcAddress(hDll,"VectorConfigScaleRef");//得到函数句柄
  if(VectorConfigScaleRef == NULL){
    return -1;
    };
  VectorConfigAutoscaleStatus = (DLL_VectorConfigAutoscaleStatus) GetProcAddress(hDll,"VectorConfigAutoscaleStatus");//得到函数句柄
  if(VectorConfigAutoscaleStatus == NULL){
    return -1;
    };

  VectorQuerySweepTime = (DLL_VectorQuerySweepTime) GetProcAddress(hDll,"VectorQuerySweepTime");//得到函数句柄
  if(VectorQuerySweepTime == NULL){
    return -1;
    };

  VectorQueryPower = (DLL_VectorQueryPower) GetProcAddress(hDll,"VectorQueryPower");//得到函数句柄
  if(VectorQueryPower == NULL){
    return -1;
    };
  VectorQueryPoints = (DLL_VectorQueryPoints) GetProcAddress(hDll,"VectorQueryPoints");//得到函数句柄
  if(VectorQueryPoints == NULL){
    return -1;
    };
    VectorPlaceMarkerToFreq = (DLL_VectorPlaceMarkerToFreq) GetProcAddress(hDll,"VectorPlaceMarkerToFreq");//得到函数句柄
  if(VectorPlaceMarkerToFreq == NULL){
    return -1;
    };
  VectorSearchMarkerType = (DLL_VectorSearchMarkerType) GetProcAddress(hDll,"VectorSearchMarkerType");//得到函数句柄
  if(VectorSearchMarkerType == NULL){
    return -1;
    };

  VectorSetFormatType = (DLL_VectorSetFormatType) GetProcAddress(hDll,"VectorSetFormatType");//得到函数句柄
  if(VectorSetFormatType == NULL){
    return -1;
    };
  VectorSetSweepMode = (DLL_VectorSetSweepMode) GetProcAddress(hDll,"VectorSetSweepMode");//得到函数句柄
  if(VectorSetSweepMode == NULL){
    return -1;
    };
  VectorPerformSweep = (DLL_VectorPerformSweep) GetProcAddress(hDll,"VectorPerformSweep");//得到函数句柄
  if(VectorPerformSweep == NULL){
    return -1;
    };
  VectorQueryMarkerYValue = (DLL_VectorQueryMarkerYValue) GetProcAddress(hDll,"VectorQueryMarkerYValue");//得到函数句柄
  if(VectorQueryMarkerYValue == NULL){
    return -1;
    };
  VectorQueryMarkerXValue = (DLL_VectorQueryMarkerXValue) GetProcAddress(hDll,"VectorQueryMarkerXValue");//得到函数句柄
  if(VectorQueryMarkerXValue == NULL){
    return -1;
    };
  VectorQueryData = (DLL_VectorQueryData) GetProcAddress(hDll,"VectorQueryData");//得到函数句柄
  if(VectorQueryData == NULL){
    return -1;
    };
  VectorQueryFreqStartStop = (DLL_VectorQueryFreqStartStop) GetProcAddress(hDll,"VectorQueryFreqStartStop");//得到函数句柄
  if(VectorQueryFreqStartStop == NULL){
    return -1;
    };
  VectorPlaceMarkerToPower = (DLL_VectorPlaceMarkerToPower) GetProcAddress(hDll,"VectorPlaceMarkerToPower");//得到函数句柄
  if(VectorPlaceMarkerToPower == NULL){
    return -1;
    };
  VectorSetMarkerOff = (DLL_VectorSetMarkerOff) GetProcAddress(hDll,"VectorSetMarkerOff");//得到函数句柄
  if(VectorSetMarkerOff == NULL){
    return -1;
    };
 VectorSetMarkerRefPower = (DLL_VectorSetMarkerRefPower) GetProcAddress(hDll,"VectorSetMarkerRefPower");//得到函数句柄
  if(VectorSetMarkerRefPower == NULL){
    return -1;
    };
  VectorQueryRefY = (DLL_VectorQueryRefY) GetProcAddress(hDll,"VectorQueryRefY");//得到函数句柄
  if(VectorQueryRefY == NULL){
    return -1;
    };
  VectorQueryPhaseOffset = (DLL_VectorQueryPhaseOffset) GetProcAddress(hDll,"VectorQueryPhaseOffset");//得到函数句柄
  if(VectorQueryPhaseOffset == NULL){
    return -1;
    };
  VectorQueryIMFrequences = (DLL_VectorQueryIMFrequences) GetProcAddress(hDll,"VectorQueryIMFrequences");//得到函数句柄
  if(VectorQueryIMFrequences == NULL){
    return -1;
    };
  VectorQueryIMPowers = (DLL_VectorQueryIMPowers) GetProcAddress(hDll,"VectorQueryIMPowers");//得到函数句柄
  if(VectorQueryIMPowers == NULL){
    return -1;
    };	
  VectorSetIMPower = (DLL_VectorSetIMPower) GetProcAddress(hDll,"VectorSetIMPower");//得到函数句柄
  if(VectorSetIMPower == NULL){
    return -1;
    };	
  VectorSetIMMeasType = (DLL_VectorSetIMMeasType) GetProcAddress(hDll,"VectorSetIMMeasType");//得到函数句柄
  if(VectorSetIMMeasType == NULL){
    return -1;
    };
  VectorQueryAvgSate = (DLL_VectorQueryAvgSate) GetProcAddress(hDll,"VectorQueryAvgSate");//得到函数句柄
  if(VectorQueryAvgSate == NULL){
    return -1;
    };

  VectorAvgState = (DLL_VectorAvgState) GetProcAddress(hDll,"VectorAvgState");//得到函数句柄
  if(VectorAvgState == NULL){
    return -1;
    };
	
  VectorQueryYAxisData = (DLL_VectorQueryYAxisData) GetProcAddress(hDll,"VectorQueryYAxisData");//得到函数句柄
  if(VectorQueryYAxisData == NULL){
    return -1;
    };	
  VectorClose = (DLL_VectorClose) GetProcAddress(hDll,"VectorClose");//得到函数句柄
  if(VectorClose == NULL){
    return -1;
    };

  set_Vector_Debugflag = (DLL_set_Vector_Debugflag) GetProcAddress(hDll,"set_Vector_Debugflag");//得到函数句柄
  if(set_Vector_Debugflag == NULL){
    return -1;
    };

  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL){
    return -1;
    };

  get_Version_infos = (DLL_get_Version_infos) GetProcAddress(hDll,"get_Version_infos");//得到函数句柄
  if(get_Version_infos == NULL){
  return -1;
  };

  VectorQueryConfigInfo = (DLL_VectorQueryConfigInfo) GetProcAddress(hDll,"VectorQueryConfigInfo");//得到函数句柄
  if(VectorQueryConfigInfo == NULL){
  return -1;
  };
  return 0;
}
//////////////////////////////////////////////////////////////////////矢量网络分析仪 End of AutoCodes(16:04:27 06-08-2007)


//////////////////////////////////////////////////////////////////////标量网络分析仪 Begin of AutoCodes(31-03-2008)

//函数功能：初始化标量网络分析仪所有专用函数句柄:不带共用函数
int InitNetworkDllFunctions(HINSTANCE hDll)
{
  ScaNetworkInit = (DLL_ScaNetworkInit) GetProcAddress(hDll,"ScaNetworkInit");//得到函数句柄
  if(ScaNetworkInit == NULL){
    return -1;
    };
  ScaNetworkConfigPoints = (DLL_ScaNetworkConfigPoints) GetProcAddress(hDll,"ScaNetworkConfigPoints");//得到函数句柄
  if(ScaNetworkConfigPoints == NULL){
    return -1;
    };
  ScaNetworkLoadSyscal = (DLL_ScaNetworkLoadSyscal) GetProcAddress(hDll,"ScaNetworkLoadSyscal");//得到函数句柄
  if(ScaNetworkLoadSyscal == NULL){
    return -1;
    };
  ScaNetworkQueryData = (DLL_ScaNetworkQueryData) GetProcAddress(hDll,"ScaNetworkQueryData");//得到函数句柄
  if(ScaNetworkQueryData == NULL){
    return -1;
    };
  
  ScaNetworkClose = (DLL_ScaNetworkClose) GetProcAddress(hDll,"ScaNetworkClose");//得到函数句柄
  if(ScaNetworkClose == NULL){
    return -1;
    };
  set_ScaNetwork_Debugflag = (DLL_set_ScaNetwork_Debugflag) GetProcAddress(hDll,"set_ScaNetwork_Debugflag");//得到函数句柄
  if(set_ScaNetwork_Debugflag == NULL){
    return -1;
    };
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////标量网络分析仪 End of AutoCodes(31-03-2008)

//////////////////////////////////////////////////////////////////////开关网络组合 Begin of AutoCodes(14:56:22 26-07-2005)

//函数功能：初始化开关网络组合所有专用函数句柄:不带共用函数
int InitSwitchDllFunctions(HINSTANCE hDll)
{
  SwitchInit = (DLL_SwitchInit) GetProcAddress(hDll,"SwitchInit");//得到函数句柄
  if(SwitchInit == NULL){
    return -1;
    };
  SwitchReset = (DLL_SwitchReset) GetProcAddress(hDll,"SwitchReset");//得到函数句柄
  if(SwitchReset == NULL){
    return -1;
    };
  SwitchConnect = (DLL_SwitchConnect) GetProcAddress(hDll,"SwitchConnect");//得到函数句柄
  if(SwitchConnect == NULL){
    return -1;
    };
  SwitchDisconnect = (DLL_SwitchDisconnect) GetProcAddress(hDll,"SwitchDisconnect");//得到函数句柄
  if(SwitchDisconnect == NULL){
    return -1;
    };
  SwitchClose = (DLL_SwitchClose) GetProcAddress(hDll,"SwitchClose");//得到函数句柄
  if(SwitchClose == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////开关网络组合 End of AutoCodes(14:56:22 26-07-2005)

//////////////////////////////////////////////////////////////////////状态控制器 Begin of AutoCodes(16:15:18 28-07-2005)

//函数功能：初始化状态控制器所有专用函数句柄:不带共用函数
int InitStatusDllFunctions(HINSTANCE hDll)
{
  StatusInit = (DLL_StatusInit) GetProcAddress(hDll,"StatusInit");//得到函数句柄
  if(StatusInit == NULL){
    return -1;
    };
  StatusReset = (DLL_StatusReset) GetProcAddress(hDll,"StatusReset");//得到函数句柄
  if(StatusReset == NULL){
    return -1;
    };
  StatusConfigSwitchStatus = (DLL_StatusConfigSwitchStatus) GetProcAddress(hDll,"StatusConfigSwitchStatus");//得到函数句柄
  if(StatusConfigSwitchStatus == NULL){
    return -1;
    };
  StatusConfigChannel = (DLL_StatusConfigChannel) GetProcAddress(hDll,"StatusConfigChannel");//得到函数句柄
  if(StatusConfigChannel == NULL){
    return -1;
    };
  StatusClose = (DLL_StatusClose) GetProcAddress(hDll,"StatusClose");//得到函数句柄
  if(StatusClose == NULL){
    return -1;
    };
  set_Status_Debugflag = (DLL_set_Status_Debugflag) GetProcAddress(hDll,"set_Status_Debugflag");//得到函数句柄
  if(set_Status_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////状态控制器 End of AutoCodes(16:15:18 28-07-2005)

//////////////////////////////////////////////////////////////////////数字万用表 Begin of AutoCodes(08:08:33 13-07-2005)

//函数功能：初始化数字万用表所有专用函数句柄:不带共用函数
int InitMultimeterDllFunctions(HINSTANCE hDll)
{
  MultimeterInit = (DLL_MultimeterInit) GetProcAddress(hDll,"MultimeterInit");//得到函数句柄
  if(MultimeterInit == NULL){
    return -1;
    };
  MultimeterReset = (DLL_MultimeterReset) GetProcAddress(hDll,"MultimeterReset");//得到函数句柄
  if(MultimeterReset == NULL){
    return -1;
    };
  MultimeterConfigMeasType = (DLL_MultimeterConfigMeasType) GetProcAddress(hDll,"MultimeterConfigMeasType");//得到函数句柄
  if(MultimeterConfigMeasType == NULL){
    return -1;
    };
  MultimeterQueryMeasValue = (DLL_MultimeterQueryMeasValue) GetProcAddress(hDll,"MultimeterQueryMeasValue");//得到函数句柄
  if(MultimeterQueryMeasValue == NULL){
    return -1;
    };
  MultimeterClose = (DLL_MultimeterClose) GetProcAddress(hDll,"MultimeterClose");//得到函数句柄
  if(MultimeterClose == NULL){
    return -1;
    };
  set_Multimeter_Debugflag = (DLL_set_Multimeter_Debugflag) GetProcAddress(hDll,"set_Multimeter_Debugflag");//得到函数句柄
  if(set_Multimeter_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////数字万用表 End of AutoCodes(08:08:33 13-07-2005)

//////////////////////////////////////////////////////////////////////调制域分析仪 Begin of AutoCodes(09:54:08 12-07-2005)

//函数功能：初始化调制域分析仪所有专用函数句柄:不带共用函数
int InitModulatorDllFunctions(HINSTANCE hDll)
{
  ModulatorInit = (DLL_ModulatorInit) GetProcAddress(hDll,"ModulatorInit");//得到函数句柄
  if(ModulatorInit == NULL){
    return -1;
    };
  ModulatorReset = (DLL_ModulatorReset) GetProcAddress(hDll,"ModulatorReset");//得到函数句柄
  if(ModulatorReset == NULL){
    return -1;
    };
  ModulatorConfigSaveRecall = (DLL_ModulatorConfigSaveRecall) GetProcAddress(hDll,"ModulatorConfigSaveRecall");//得到函数句柄
  if(ModulatorConfigSaveRecall == NULL){
    return -1;
    };
  ModulatorQueryTimeData = (DLL_ModulatorQueryTimeData) GetProcAddress(hDll,"ModulatorQueryTimeData");//得到函数句柄
  if(ModulatorQueryTimeData == NULL){
    return -1;
    };
  ModulatorQueryFreqInterval = (DLL_ModulatorQueryFreqInterval) GetProcAddress(hDll,"ModulatorQueryFreqInterval");//得到函数句柄
  if(ModulatorQueryFreqInterval == NULL){
    return -1;
    };
  ModulatorClose = (DLL_ModulatorClose) GetProcAddress(hDll,"ModulatorClose");//得到函数句柄
  if(ModulatorClose == NULL){
    return -1;
    };
  set_Modulator_Debugflag = (DLL_set_Modulator_Debugflag) GetProcAddress(hDll,"set_Modulator_Debugflag");//得到函数句柄
  if(set_Modulator_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////调制域分析仪 End of AutoCodes(09:54:08 12-07-2005)

//////////////////////////////////////////////////////////////////////音频分析仪 Begin of AutoCodes(09:44:17 22-02-2005)

//函数功能：初始化音频分析仪所有专用函数句柄:不带共用函数
int InitAudioDllFunctions(HINSTANCE hDll)
{
  AudioInit = (DLL_AudioInit) GetProcAddress(hDll,"AudioInit");//得到函数句柄
  if(AudioInit == NULL){
    return -1;
    };
  AudioReset = (DLL_AudioReset) GetProcAddress(hDll,"AudioReset");//得到函数句柄
  if(AudioReset == NULL){
    return -1;
    };
  AudioConfigSourceActiveChannel = (DLL_AudioConfigSourceActiveChannel) GetProcAddress(hDll,"AudioConfigSourceActiveChannel");//得到函数句柄
  if(AudioConfigSourceActiveChannel == NULL){
    return -1;
    };
  AudioConfigSourceOutput = (DLL_AudioConfigSourceOutput) GetProcAddress(hDll,"AudioConfigSourceOutput");//得到函数句柄
  if(AudioConfigSourceOutput == NULL){
    return -1;
    };
  AudioConfigInputActiveChannel = (DLL_AudioConfigInputActiveChannel) GetProcAddress(hDll,"AudioConfigInputActiveChannel");//得到函数句柄
  if(AudioConfigInputActiveChannel == NULL){
    return -1;
    };
  AudioConfigSource = (DLL_AudioConfigSource) GetProcAddress(hDll,"AudioConfigSource");//得到函数句柄
  if(AudioConfigSource == NULL){
    return -1;
    };
  AudioConfigMeasType = (DLL_AudioConfigMeasType) GetProcAddress(hDll,"AudioConfigMeasType");//得到函数句柄
  if(AudioConfigMeasType == NULL){
    return -1;
    };
  AudioQueryMeasValue = (DLL_AudioQueryMeasValue) GetProcAddress(hDll,"AudioQueryMeasValue");//得到函数句柄
  if(AudioQueryMeasValue == NULL){
    return -1;
    };
  AudioClose = (DLL_AudioClose) GetProcAddress(hDll,"AudioClose");//得到函数句柄
  if(AudioClose == NULL){
    return -1;
    };
  set_Audio_Debugflag = (DLL_set_Audio_Debugflag) GetProcAddress(hDll,"set_Audio_Debugflag");//得到函数句柄
  if(set_Audio_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////音频分析仪 End of AutoCodes(09:44:17 22-02-2005)

//////////////////////////////////////////////////////////////////////逻辑分析仪 Begin of AutoCodes(08:19:50 13-07-2005)

//函数功能：初始化逻辑分析仪所有专用函数句柄:不带共用函数
int InitLogicAnaDllFunctions(HINSTANCE hDll)
{
  LogicAnaInit = (DLL_LogicAnaInit) GetProcAddress(hDll,"LogicAnaInit");//得到函数句柄
  if(LogicAnaInit == NULL){
    return -1;
    };
  LogicAnaReset = (DLL_LogicAnaReset) GetProcAddress(hDll,"LogicAnaReset");//得到函数句柄
  if(LogicAnaReset == NULL){
    return -1;
    };
  LogicAnaConfigSampleClock = (DLL_LogicAnaConfigSampleClock) GetProcAddress(hDll,"LogicAnaConfigSampleClock");//得到函数句柄
  if(LogicAnaConfigSampleClock == NULL){
    return -1;
    };
  LogicAnaConfigSampleDepth = (DLL_LogicAnaConfigSampleDepth) GetProcAddress(hDll,"LogicAnaConfigSampleDepth");//得到函数句柄
  if(LogicAnaConfigSampleDepth == NULL){
    return -1;
    };
  LogicAnaConfigInternalClockSampleFreq = (DLL_LogicAnaConfigInternalClockSampleFreq) GetProcAddress(hDll,"LogicAnaConfigInternalClockSampleFreq");//得到函数句柄
  if(LogicAnaConfigInternalClockSampleFreq == NULL){
    return -1;
    };
  LogicAnaConfigGlitchStatus = (DLL_LogicAnaConfigGlitchStatus) GetProcAddress(hDll,"LogicAnaConfigGlitchStatus");//得到函数句柄
  if(LogicAnaConfigGlitchStatus == NULL){
    return -1;
    };
  LogicAnaConfigGateVoltage = (DLL_LogicAnaConfigGateVoltage) GetProcAddress(hDll,"LogicAnaConfigGateVoltage");//得到函数句柄
  if(LogicAnaConfigGateVoltage == NULL){
    return -1;
    };
  LogicAnaConfigDelay = (DLL_LogicAnaConfigDelay) GetProcAddress(hDll,"LogicAnaConfigDelay");//得到函数句柄
  if(LogicAnaConfigDelay == NULL){
    return -1;
    };
  LogicAnaConfigTrigger = (DLL_LogicAnaConfigTrigger) GetProcAddress(hDll,"LogicAnaConfigTrigger");//得到函数句柄
  if(LogicAnaConfigTrigger == NULL){
    return -1;
    };
  LogicAnaPerformRunStop = (DLL_LogicAnaPerformRunStop) GetProcAddress(hDll,"LogicAnaPerformRunStop");//得到函数句柄
  if(LogicAnaPerformRunStop == NULL){
    return -1;
    };
  LogicAnaQueryData = (DLL_LogicAnaQueryData) GetProcAddress(hDll,"LogicAnaQueryData");//得到函数句柄
  if(LogicAnaQueryData == NULL){
    return -1;
    };
  LogicAnaClose = (DLL_LogicAnaClose) GetProcAddress(hDll,"LogicAnaClose");//得到函数句柄
  if(LogicAnaClose == NULL){
    return -1;
    };
  set_LogicAna_Debugflag = (DLL_set_LogicAna_Debugflag) GetProcAddress(hDll,"set_LogicAna_Debugflag");//得到函数句柄
  if(set_LogicAna_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////逻辑分析仪 End of AutoCodes(08:19:50 13-07-2005)

//////////////////////////////////////////////////////////////////////信号源1 Begin of AutoCodes(10:34:33 10-02-2006)

//函数功能：初始化信号源1所有专用函数句柄:不带共用函数
int InitRFSource1DllFunctions(HINSTANCE hDll)
{
  RFSource1Init = (DLL_RFSource1Init) GetProcAddress(hDll,"SourceInit");//得到函数句柄
  if(RFSource1Init == NULL){
	  MessagePopup("","1");
    return -1;
    };
  RFSource1Reset = (DLL_RFSource1Reset) GetProcAddress(hDll,"SourceReset");//得到函数句柄
  if(RFSource1Reset == NULL){
    return -1;
    };
  RFSource1Close = (DLL_RFSource1Close) GetProcAddress(hDll,"SourceClose");//得到函数句柄
  if(RFSource1Close == NULL){
    return -1;
    };
  RFSource1ConfigFixedFreq = (DLL_RFSource1ConfigFixedFreq) GetProcAddress(hDll,"SourceConfigFixedFreq");//得到函数句柄
  if(RFSource1ConfigFixedFreq == NULL){
    return -1;
    };
  RFSource1ConfigPowerLevel = (DLL_RFSource1ConfigPowerLevel) GetProcAddress(hDll,"SourceConfigPowerLevel");//得到函数句柄
  if(RFSource1ConfigPowerLevel == NULL){
    return -1;
    };
	RFSourceConfigAnalogSweep = (DLL_RFSourceConfigAnalogSweep) GetProcAddress(hDll,"SourceConfigAnalogSweep");//得到函数句柄
  if(RFSourceConfigAnalogSweep == NULL){
    return -1;
    };
  RFSource1ConfigRFOutputStatus = (DLL_RFSource1ConfigRFOutputStatus) GetProcAddress(hDll,"SourceConfigRFOutputStatus");//得到函数句柄
  if(RFSource1ConfigRFOutputStatus == NULL){
    return -1;
    };
  RFSource1ConfigOutputModulationStatus = (DLL_RFSource1ConfigOutputModulationStatus) GetProcAddress(hDll,"SourceConfigOutputModulationStatus");//得到函数句柄
  if(RFSource1ConfigOutputModulationStatus == NULL){
    return -1;
    };
  RFSource1ConfigFMStatus = (DLL_RFSource1ConfigFMStatus) GetProcAddress(hDll,"SourceConfigFMStatus");//得到函数句柄
  if(RFSource1ConfigFMStatus == NULL){
    return -1;
    };
  RFSource1ConfigFMSource = (DLL_RFSource1ConfigFMSource) GetProcAddress(hDll,"SourceConfigFMSource");//得到函数句柄
  if(RFSource1ConfigFMSource == NULL){
    return -1;
    };
  RFSource1ConfigFMDeviation = (DLL_RFSource1ConfigFMDeviation) GetProcAddress(hDll,"SourceConfigFMDeviation");//得到函数句柄
  if(RFSource1ConfigFMDeviation == NULL){
    return -1;
    };
  RFSource1ConfigFMInternalFrequency = (DLL_RFSource1ConfigFMInternalFrequency) GetProcAddress(hDll,"SourceConfigFMInternalFrequency");//得到函数句柄
  if(RFSource1ConfigFMInternalFrequency == NULL){
    return -1;
    };
  RFSource1ConfigAudioStatus = (DLL_RFSource1ConfigAudioStatus) GetProcAddress(hDll,"SourceConfigAudioStatus");//得到函数句柄
  if(RFSource1ConfigAudioStatus == NULL){
    return -1;
    };
  RFSource1ConfigAudioFrequency = (DLL_RFSource1ConfigAudioFrequency) GetProcAddress(hDll,"SourceConfigAudioFrequency");//得到函数句柄
  if(RFSource1ConfigAudioFrequency == NULL){
    return -1;
    };
  RFSource1ConfigAudioAmplitude = (DLL_RFSource1ConfigAudioAmplitude) GetProcAddress(hDll,"SourceConfigAudioAmplitude");//得到函数句柄
  if(RFSource1ConfigAudioAmplitude == NULL){
    return -1;
    };
  RFSource1ConfigLFOutputStatus = (DLL_RFSource1ConfigLFOutputStatus) GetProcAddress(hDll,"SourceConfigLFOutputStatus");//得到函数句柄
  if(RFSource1ConfigLFOutputStatus == NULL){
    return -1;
    };
  RFSource1ConfigLFOutputFrequency = (DLL_RFSource1ConfigLFOutputFrequency) GetProcAddress(hDll,"SourceConfigLFOutputFrequency");//得到函数句柄
  if(RFSource1ConfigLFOutputFrequency == NULL){
    return -1;
    };
  RFSource1ConfigLFOutputAmplitude = (DLL_RFSource1ConfigLFOutputAmplitude) GetProcAddress(hDll,"SourceConfigLFOutputAmplitude");//得到函数句柄
  if(RFSource1ConfigLFOutputAmplitude == NULL){
    return -1;
    };
  RFSource1ConfigPulsStatus = (DLL_RFSource1ConfigPulsStatus) GetProcAddress(hDll,"SourceConfigPulsStatus");//得到函数句柄
  if(RFSource1ConfigPulsStatus == NULL){
    return -1;
    };
  RFSource1ConfigPulsPeriod = (DLL_RFSource1ConfigPulsPeriod) GetProcAddress(hDll,"SourceConfigPulsPeriod");//得到函数句柄
  if(RFSource1ConfigPulsPeriod == NULL){
    return -1;
    };
  RFSource1ConfigPulsWidth = (DLL_RFSource1ConfigPulsWidth) GetProcAddress(hDll,"SourceConfigPulsWidth");//得到函数句柄
  if(RFSource1ConfigPulsWidth == NULL){
    return -1;
    };
	RFSourceConfigPulseMSourceType = (DLL_RFSourceConfigPulseMSourceType) GetProcAddress(hDll,"SourceConfigPulseMSourceType");//得到函数句柄
  if(RFSourceConfigPulseMSourceType == NULL){
    return -1;
    };//20080403
  RFSource1ConfigActiveChannel = (DLL_RFSource1ConfigActiveChannel) GetProcAddress(hDll,"SourceConfigActiveChannel");//得到函数句柄
  if(RFSource1ConfigActiveChannel == NULL){
    return -1;
    };
  RFSource1ConfigAnalogSweep = (DLL_RFSource1ConfigAnalogSweep) GetProcAddress(hDll,"SourceConfigAnalogSweep");//得到函数句柄
  if(RFSource1ConfigAnalogSweep == NULL){
    return -1;
    };
  RFSource1ConfigSweepMode = (DLL_RFSource1ConfigSweepMode) GetProcAddress(hDll,"SourceConfigSweepMode");//得到函数句柄
  if(RFSource1ConfigSweepMode == NULL){
    return -1;
    };
	RFSourceConfigSweepType = (DLL_RFSourceConfigSweepType) GetProcAddress(hDll,"SourceConfigSweepType");//得到函数句柄
  if(RFSourceConfigSweepType == NULL){
    return -1;
    };//20080403
  RFSource1PerformSweep = (DLL_RFSource1PerformSweep) GetProcAddress(hDll,"SourcePerformSweep");//得到函数句柄
  if(RFSource1PerformSweep == NULL){
    return -1;
    };
	RFSource1PerformSweepTime = (DLL_RFSource1PerformSweepTime) GetProcAddress(hDll,"SourcePerformSweepTime");//得到函数句柄
  if(RFSource1PerformSweepTime == NULL){
    return -1;
    };
  SourceSetTonSource = (DLL_SourceSetTonSource) GetProcAddress(hDll,"SourceSetTonSource");//得到函数句柄
  if(SourceSetTonSource == NULL){
    return -1;
    };
  SourceSetTonSourceOnOff = (DLL_SourceSetTonSourceOnOff) GetProcAddress(hDll,"SourceSetTonSourceOnOff");//得到函数句柄
  if(SourceSetTonSourceOnOff == NULL){
    return -1;
    };
  SourceConfigSweepInfo = (DLL_SourceConfigSweepInfo) GetProcAddress(hDll,"SourceConfigSweepInfo");//得到函数句柄
  if(SourceConfigSweepInfo == NULL){
   return -1;
   };
  set_RFSource1_Debugflag = (DLL_set_RFSource1_Debugflag) GetProcAddress(hDll,"set_Source_Debugflag");//得到函数句柄
  if(set_RFSource1_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////信号源1 End of AutoCodes(10:34:33 10-02-2006)
//////////////////////////////////////////////////////////////////////信号源2 Begin of AutoCodes(10:34:33 10-02-2006)

//函数功能：初始化信号源2所有专用函数句柄:不带共用函数
int InitRFSource2DllFunctions(HINSTANCE hDll)
{
  RFSource2Init = (DLL_RFSource2Init) GetProcAddress(hDll,"SourceInit");//得到函数句柄
  if(RFSource2Init == NULL){
    return -1;
    };
  RFSource2Reset = (DLL_RFSource2Reset) GetProcAddress(hDll,"SourceReset");//得到函数句柄
  if(RFSource2Reset == NULL){
    return -1;
    };
  RFSource2Close = (DLL_RFSource2Close) GetProcAddress(hDll,"SourceClose");//得到函数句柄
  if(RFSource2Close == NULL){
    return -1;
    };
  RFSource2ConfigFixedFreq = (DLL_RFSource2ConfigFixedFreq) GetProcAddress(hDll,"SourceConfigFixedFreq");//得到函数句柄
  if(RFSource2ConfigFixedFreq == NULL){
    return -1;
    };
  RFSource2ConfigPowerLevel = (DLL_RFSource2ConfigPowerLevel) GetProcAddress(hDll,"SourceConfigPowerLevel");//得到函数句柄
  if(RFSource2ConfigPowerLevel == NULL){
    return -1;
    };
  RFSource2ConfigRFOutputStatus = (DLL_RFSource2ConfigRFOutputStatus) GetProcAddress(hDll,"SourceConfigRFOutputStatus");//得到函数句柄
  if(RFSource2ConfigRFOutputStatus == NULL){
    return -1;
    };
  RFSource2ConfigOutputModulationStatus = (DLL_RFSource2ConfigOutputModulationStatus) GetProcAddress(hDll,"SourceConfigOutputModulationStatus");//得到函数句柄
  if(RFSource2ConfigOutputModulationStatus == NULL){
    return -1;
    };
  RFSource2ConfigFMStatus = (DLL_RFSource2ConfigFMStatus) GetProcAddress(hDll,"SourceConfigFMStatus");//得到函数句柄
  if(RFSource2ConfigFMStatus == NULL){
    return -1;
    };
  RFSource2ConfigFMSource = (DLL_RFSource2ConfigFMSource) GetProcAddress(hDll,"SourceConfigFMSource");//得到函数句柄
  if(RFSource2ConfigFMSource == NULL){
    return -1;
    };
  RFSource2ConfigFMDeviation = (DLL_RFSource2ConfigFMDeviation) GetProcAddress(hDll,"SourceConfigFMDeviation");//得到函数句柄
  if(RFSource2ConfigFMDeviation == NULL){
    return -1;
    };
  RFSource2ConfigFMInternalFrequency = (DLL_RFSource2ConfigFMInternalFrequency) GetProcAddress(hDll,"SourceConfigFMInternalFrequency");//得到函数句柄
  if(RFSource2ConfigFMInternalFrequency == NULL){
    return -1;
    };
  RFSource2ConfigAudioStatus = (DLL_RFSource2ConfigAudioStatus) GetProcAddress(hDll,"SourceConfigAudioStatus");//得到函数句柄
  if(RFSource2ConfigAudioStatus == NULL){
    return -1;
    };
  RFSource2ConfigAudioFrequency = (DLL_RFSource2ConfigAudioFrequency) GetProcAddress(hDll,"SourceConfigAudioFrequency");//得到函数句柄
  if(RFSource2ConfigAudioFrequency == NULL){
    return -1;
    };
  RFSource2ConfigAudioAmplitude = (DLL_RFSource2ConfigAudioAmplitude) GetProcAddress(hDll,"SourceConfigAudioAmplitude");//得到函数句柄
  if(RFSource2ConfigAudioAmplitude == NULL){
    return -1;
    };
  RFSource2ConfigLFOutputStatus = (DLL_RFSource2ConfigLFOutputStatus) GetProcAddress(hDll,"SourceConfigLFOutputStatus");//得到函数句柄
  if(RFSource2ConfigLFOutputStatus == NULL){
    return -1;
    };
  RFSource2ConfigLFOutputFrequency = (DLL_RFSource2ConfigLFOutputFrequency) GetProcAddress(hDll,"SourceConfigLFOutputFrequency");//得到函数句柄
  if(RFSource2ConfigLFOutputFrequency == NULL){
    return -1;
    };
  RFSource2ConfigLFOutputAmplitude = (DLL_RFSource2ConfigLFOutputAmplitude) GetProcAddress(hDll,"SourceConfigLFOutputAmplitude");//得到函数句柄
  if(RFSource2ConfigLFOutputAmplitude == NULL){
    return -1;
    };
  RFSource2ConfigPulsStatus = (DLL_RFSource2ConfigPulsStatus) GetProcAddress(hDll,"SourceConfigPulsStatus");//得到函数句柄
  if(RFSource2ConfigPulsStatus == NULL){
    return -1;
    };
  RFSource2ConfigPulsPeriod = (DLL_RFSource2ConfigPulsPeriod) GetProcAddress(hDll,"SourceConfigPulsPeriod");//得到函数句柄
  if(RFSource2ConfigPulsPeriod == NULL){
    return -1;
    };
  RFSource2ConfigPulsWidth = (DLL_RFSource2ConfigPulsWidth) GetProcAddress(hDll,"SourceConfigPulsWidth");//得到函数句柄
  if(RFSource2ConfigPulsWidth == NULL){
    return -1;
    };
  RFSource2ConfigActiveChannel = (DLL_RFSource2ConfigActiveChannel) GetProcAddress(hDll,"SourceConfigActiveChannel");//得到函数句柄
  if(RFSource2ConfigActiveChannel == NULL){
    return -1;
    };
  RFSource2ConfigAnalogSweep = (DLL_RFSource2ConfigAnalogSweep) GetProcAddress(hDll,"SourceConfigAnalogSweep");//得到函数句柄
  if(RFSource2ConfigAnalogSweep == NULL){
    return -1;
    };
  RFSource2ConfigSweepMode = (DLL_RFSource2ConfigSweepMode) GetProcAddress(hDll,"SourceConfigSweepMode");//得到函数句柄
  if(RFSource2ConfigSweepMode == NULL){
    return -1;
    };
  RFSource2PerformSweep = (DLL_RFSource2PerformSweep) GetProcAddress(hDll,"SourcePerformSweep");//得到函数句柄
  if(RFSource2PerformSweep == NULL){
    return -1;
    };
  set_RFSource2_Debugflag = (DLL_set_RFSource2_Debugflag) GetProcAddress(hDll,"set_Source_Debugflag");//得到函数句柄
  if(set_RFSource2_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////信号源2 End of AutoCodes(10:34:33 10-02-2006)
//////////////////////////////////////////////////////////////////////信号源3 Begin of AutoCodes(10:34:33 10-02-2006)

//函数功能：初始化信号源3所有专用函数句柄:不带共用函数
int InitRFSource3DllFunctions(HINSTANCE hDll)
{
  RFSource3Init = (DLL_RFSource3Init) GetProcAddress(hDll,"SourceInit");//得到函数句柄
  if(RFSource3Init == NULL){
    return -1;
    };
  RFSource3Reset = (DLL_RFSource3Reset) GetProcAddress(hDll,"SourceReset");//得到函数句柄
  if(RFSource3Reset == NULL){
    return -1;
    };
  RFSource3Close = (DLL_RFSource3Close) GetProcAddress(hDll,"SourceClose");//得到函数句柄
  if(RFSource3Close == NULL){
    return -1;
    };
  RFSource3ConfigFixedFreq = (DLL_RFSource3ConfigFixedFreq) GetProcAddress(hDll,"SourceConfigFixedFreq");//得到函数句柄
  if(RFSource3ConfigFixedFreq == NULL){
    return -1;
    };
  RFSource3ConfigPowerLevel = (DLL_RFSource3ConfigPowerLevel) GetProcAddress(hDll,"SourceConfigPowerLevel");//得到函数句柄
  if(RFSource3ConfigPowerLevel == NULL){
    return -1;
    };
  RFSource3ConfigRFOutputStatus = (DLL_RFSource3ConfigRFOutputStatus) GetProcAddress(hDll,"SourceConfigRFOutputStatus");//得到函数句柄
  if(RFSource3ConfigRFOutputStatus == NULL){
    return -1;
    };
  RFSource3ConfigOutputModulationStatus = (DLL_RFSource3ConfigOutputModulationStatus) GetProcAddress(hDll,"SourceConfigOutputModulationStatus");//得到函数句柄
  if(RFSource3ConfigOutputModulationStatus == NULL){
    return -1;
    };
  RFSource3ConfigFMStatus = (DLL_RFSource3ConfigFMStatus) GetProcAddress(hDll,"SourceConfigFMStatus");//得到函数句柄
  if(RFSource3ConfigFMStatus == NULL){
    return -1;
    };
  RFSource3ConfigFMSource = (DLL_RFSource3ConfigFMSource) GetProcAddress(hDll,"SourceConfigFMSource");//得到函数句柄
  if(RFSource3ConfigFMSource == NULL){
    return -1;
    };
  RFSource3ConfigFMDeviation = (DLL_RFSource3ConfigFMDeviation) GetProcAddress(hDll,"SourceConfigFMDeviation");//得到函数句柄
  if(RFSource3ConfigFMDeviation == NULL){
    return -1;
    };
  RFSource3ConfigFMInternalFrequency = (DLL_RFSource3ConfigFMInternalFrequency) GetProcAddress(hDll,"SourceConfigFMInternalFrequency");//得到函数句柄
  if(RFSource3ConfigFMInternalFrequency == NULL){
    return -1;
    };
  RFSource3ConfigAudioStatus = (DLL_RFSource3ConfigAudioStatus) GetProcAddress(hDll,"SourceConfigAudioStatus");//得到函数句柄
  if(RFSource3ConfigAudioStatus == NULL){
    return -1;
    };
  RFSource3ConfigAudioFrequency = (DLL_RFSource3ConfigAudioFrequency) GetProcAddress(hDll,"SourceConfigAudioFrequency");//得到函数句柄
  if(RFSource3ConfigAudioFrequency == NULL){
    return -1;
    };
  RFSource3ConfigAudioAmplitude = (DLL_RFSource3ConfigAudioAmplitude) GetProcAddress(hDll,"SourceConfigAudioAmplitude");//得到函数句柄
  if(RFSource3ConfigAudioAmplitude == NULL){
    return -1;
    };
  RFSource3ConfigLFOutputStatus = (DLL_RFSource3ConfigLFOutputStatus) GetProcAddress(hDll,"SourceConfigLFOutputStatus");//得到函数句柄
  if(RFSource3ConfigLFOutputStatus == NULL){
    return -1;
    };
  RFSource3ConfigLFOutputFrequency = (DLL_RFSource3ConfigLFOutputFrequency) GetProcAddress(hDll,"SourceConfigLFOutputFrequency");//得到函数句柄
  if(RFSource3ConfigLFOutputFrequency == NULL){
    return -1;
    };
  RFSource3ConfigLFOutputAmplitude = (DLL_RFSource3ConfigLFOutputAmplitude) GetProcAddress(hDll,"SourceConfigLFOutputAmplitude");//得到函数句柄
  if(RFSource3ConfigLFOutputAmplitude == NULL){
    return -1;
    };
  RFSource3ConfigPulsStatus = (DLL_RFSource3ConfigPulsStatus) GetProcAddress(hDll,"SourceConfigPulsStatus");//得到函数句柄
  if(RFSource3ConfigPulsStatus == NULL){
    return -1;
    };
  RFSource3ConfigPulsPeriod = (DLL_RFSource3ConfigPulsPeriod) GetProcAddress(hDll,"SourceConfigPulsPeriod");//得到函数句柄
  if(RFSource3ConfigPulsPeriod == NULL){
    return -1;
    };
  RFSource3ConfigPulsWidth = (DLL_RFSource3ConfigPulsWidth) GetProcAddress(hDll,"SourceConfigPulsWidth");//得到函数句柄
  if(RFSource3ConfigPulsWidth == NULL){
    return -1;
    };
  RFSource3ConfigActiveChannel = (DLL_RFSource3ConfigActiveChannel) GetProcAddress(hDll,"SourceConfigActiveChannel");//得到函数句柄
  if(RFSource3ConfigActiveChannel == NULL){
    return -1;
    };
  RFSource3ConfigAnalogSweep = (DLL_RFSource3ConfigAnalogSweep) GetProcAddress(hDll,"SourceConfigAnalogSweep");//得到函数句柄
  if(RFSource3ConfigAnalogSweep == NULL){
    return -1;
    };
  RFSource3ConfigSweepMode = (DLL_RFSource3ConfigSweepMode) GetProcAddress(hDll,"SourceConfigSweepMode");//得到函数句柄
  if(RFSource3ConfigSweepMode == NULL){
    return -1;
    };
  RFSource3PerformSweep = (DLL_RFSource3PerformSweep) GetProcAddress(hDll,"SourcePerformSweep");//得到函数句柄
  if(RFSource3PerformSweep == NULL){
    return -1;
    };
  set_RFSource3_Debugflag = (DLL_set_RFSource3_Debugflag) GetProcAddress(hDll,"set_Source_Debugflag");//得到函数句柄
  if(set_RFSource3_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//函数功能：初始化波形发生器所有专用函数句柄:不带共用函数
int InitWaveformDllFunctions(HINSTANCE hDll)
{
  WaveformInit = (DLL_WaveformInit) GetProcAddress(hDll,"WaveformInit");//得到函数句柄
  if(WaveformInit == NULL){
    return -1;
    };
  WaveformReset = (DLL_WaveformReset) GetProcAddress(hDll,"WaveformReset");//得到函数句柄
  if(WaveformReset == NULL){
    return -1;
    };
  WaveformConfigActiveChannel = (DLL_WaveformConfigActiveChannel) GetProcAddress(hDll,"WaveformConfigActiveChannel");//得到函数句柄
  if(WaveformConfigActiveChannel == NULL){
    return -1;
    };
  WaveformConfigOutputStatus = (DLL_WaveformConfigOutputStatus) GetProcAddress(hDll,"WaveformConfigOutputStatus");//得到函数句柄
  if(WaveformConfigOutputStatus == NULL){
    return -1;
    };
  WaveformConfigApplySatus = (DLL_WaveformConfigApplySatus) GetProcAddress(hDll,"WaveformConfigApplySatus");//得到函数句柄
  if(WaveformConfigApplySatus == NULL){
    return -1;
    };
  WaveformConfigWaveMode = (DLL_WaveformConfigWaveMode) GetProcAddress(hDll,"WaveformConfigWaveMode");//得到函数句柄
  if(WaveformConfigWaveMode == NULL){
    return -1;
    };
  WaveformConfigPulse = (DLL_WaveformConfigPulse) GetProcAddress(hDll,"WaveformConfigPulse");//得到函数句柄
  if(WaveformConfigPulse == NULL){
    return -1;
    };
  WaveformConfigSine = (DLL_WaveformConfigSine) GetProcAddress(hDll,"WaveformConfigSine");//得到函数句柄
  if(WaveformConfigSine == NULL){
    return -1;
    };
  WaveformConfigSquare = (DLL_WaveformConfigSquare) GetProcAddress(hDll,"WaveformConfigSquare");//得到函数句柄
  if(WaveformConfigSquare == NULL){
    return -1;
    };
  WaveformConfigTrigger = (DLL_WaveformConfigTrigger) GetProcAddress(hDll,"WaveformConfigTrigger");//得到函数句柄
  if(WaveformConfigTrigger == NULL){
    return -1;
    };
  WaveformConfigTriggerMode = (DLL_WaveformConfigTriggerMode) GetProcAddress(hDll,"WaveformConfigTriggerMode");//得到函数句柄
  if(WaveformConfigTriggerMode == NULL){
    return -1;
    };
  WaveformQueryActiveChannel = (DLL_WaveformQueryActiveChannel) GetProcAddress(hDll,"WaveformQueryActiveChannel");//得到函数句柄
  if(WaveformQueryActiveChannel == NULL){
    return -1;
    };
  WaveformClose = (DLL_WaveformClose) GetProcAddress(hDll,"WaveformClose");//得到函数句柄
  if(WaveformClose == NULL){
    return -1;
    };
  set_Waveform_Debugflag = (DLL_set_Waveform_Debugflag) GetProcAddress(hDll,"set_Waveform_Debugflag");//得到函数句柄
  if(set_Waveform_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////功率计 Begin of AutoCodes(14:47:06 30-06-2006)
//函数功能：初始化功率计所有专用函数句柄:不带共用函数
int InitPowermeterDllFunctions(HINSTANCE hDll)
{
  PowermeterInit = (DLL_PowermeterInit) GetProcAddress(hDll,"PowermeterInit");//得到函数句柄
  if(PowermeterInit == NULL){
    return -1;
    };
  PowermeterReset = (DLL_PowermeterReset) GetProcAddress(hDll,"PowermeterReset");//得到函数句柄
  if(PowermeterReset == NULL){
    return -1;
    };
  PowermeterConfigActiveChannel = (DLL_PowermeterConfigActiveChannel) GetProcAddress(hDll,"PowermeterConfigActiveChannel");//得到函数句柄
  if(PowermeterConfigActiveChannel == NULL){
    return -1;
    };
  PowermeterConfigChannel = (DLL_PowermeterConfigChannel) GetProcAddress(hDll,"PowermeterConfigChannel");//得到函数句柄
  if(PowermeterConfigChannel == NULL){
    return -1;
    };
  PowermeterConfigMeasUnit = (DLL_PowermeterConfigMeasUnit) GetProcAddress(hDll,"PowermeterConfigMeasUnit");//得到函数句柄
  if(PowermeterConfigMeasUnit == NULL){
    return -1;
    };
  PowermeterConfigAveragingGene = (DLL_PowermeterConfigAveragingGene) GetProcAddress(hDll,"PowermeterConfigAveragingGene");//得到函数句柄
  if(PowermeterConfigAveragingGene == NULL){
    return -1;
    };
  PowermeterConfigAverageMethod = (DLL_PowermeterConfigAverageMethod) GetProcAddress(hDll,"PowermeterConfigAverageMethod");//得到函数句柄
  if(PowermeterConfigAverageMethod == NULL){
    return -1;
    };
  PowermeterConfigFreqGene = (DLL_PowermeterConfigFreqGene) GetProcAddress(hDll,"PowermeterConfigFreqGene");//得到函数句柄
  if(PowermeterConfigFreqGene == NULL){
    return -1;
    };
  PowermeterConfigCalSource = (DLL_PowermeterConfigCalSource) GetProcAddress(hDll,"PowermeterConfigCalSource");//得到函数句柄
  if(PowermeterConfigCalSource == NULL){
    return -1;
    };
  PowermeterConfigPeakSensor = (DLL_PowermeterConfigPeakSensor) GetProcAddress(hDll,"PowermeterConfigPeakSensor");//得到函数句柄
  if(PowermeterConfigPeakSensor == NULL){
    return -1;
    };
  PowermeterPerformSensorCal = (DLL_PowermeterPerformSensorCal) GetProcAddress(hDll,"PowermeterPerformSensorCal");//得到函数句柄
  if(PowermeterPerformSensorCal == NULL){
    return -1;
    };
  PowermeterPerformSensorZero = (DLL_PowermeterPerformSensorZero) GetProcAddress(hDll,"PowermeterPerformSensorZero");//得到函数句柄
  if(PowermeterPerformSensorZero == NULL){
    return -1;
    };
  PowermeterQueryMeasValue = (DLL_PowermeterQueryMeasValue) GetProcAddress(hDll,"PowermeterQueryMeasValue");//得到函数句柄
  if(PowermeterQueryMeasValue == NULL){
    return -1;
    };
  PowermeterClose = (DLL_PowermeterClose) GetProcAddress(hDll,"PowermeterClose");//得到函数句柄
  if(PowermeterClose == NULL){
    return -1;
    };
  set_Powermeter_Debugflag = (DLL_set_Powermeter_Debugflag) GetProcAddress(hDll,"set_Powermeter_Debugflag");//得到函数句柄
  if(set_Powermeter_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////功率计 End of AutoCodes(14:47:06 30-06-2006)

//////////////////////////////////////////////////////////////////////脉冲信号发生器 Begin of AutoCodes(16:17:39 25-01-2006)

//函数功能：初始化脉冲信号发生器所有专用函数句柄:不带共用函数
int InitGeneratorDllFunctions(HINSTANCE hDll)
{
  GeneratorInit = (DLL_GeneratorInit) GetProcAddress(hDll,"GeneratorInit");//得到函数句柄
  if(GeneratorInit == NULL){
    return -1;
    };
  GeneratorReset = (DLL_GeneratorReset) GetProcAddress(hDll,"GeneratorReset");//得到函数句柄
  if(GeneratorReset == NULL){
    return -1;
    };
  GeneratorConfigActiveChannel = (DLL_GeneratorConfigActiveChannel) GetProcAddress(hDll,"GeneratorConfigActiveChannel");//得到函数句柄
  if(GeneratorConfigActiveChannel == NULL){
    return -1;
    };
  GeneratorConfigOutputStatus = (DLL_GeneratorConfigOutputStatus) GetProcAddress(hDll,"GeneratorConfigOutputStatus");//得到函数句柄
  if(GeneratorConfigOutputStatus == NULL){
    return -1;
    };
  GeneratorConfigSignal = (DLL_GeneratorConfigSignal) GetProcAddress(hDll,"GeneratorConfigSignal");//得到函数句柄
  if(GeneratorConfigSignal == NULL){
    return -1;
    };
  GeneratorClose = (DLL_GeneratorClose) GetProcAddress(hDll,"GeneratorClose");//得到函数句柄
  if(GeneratorClose == NULL){
    return -1;
    };
  set_Generator_Debugflag = (DLL_set_Generator_Debugflag) GetProcAddress(hDll,"set_Generator_Debugflag");//得到函数句柄
  if(set_Generator_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////脉冲信号发生器 End of AutoCodes(16:17:39 25-01-2006)

//////////////////////////////////////////////////////////////////////频谱分析仪 Begin of AutoCodes(09:31:44 12-07-2005)

//函数功能：初始化频谱分析仪所有专用函数句柄:不带共用函数
int InitSpectrumDllFunctions(HINSTANCE hDll)
{
  SpectrumInit = (DLL_SpectrumInit) GetProcAddress(hDll,"SpectrumInit");//得到函数句柄
  if(SpectrumInit == NULL){
    return -1;
    };
  SpectrumReset = (DLL_SpectrumReset) GetProcAddress(hDll,"SpectrumReset");//得到函数句柄
  if(SpectrumReset == NULL){
    return -1;
    };
  SpectrumConfigStartFreq = (DLL_SpectrumConfigStartFreq) GetProcAddress(hDll,"SpectrumConfigStartFreq");//得到函数句柄
  if(SpectrumConfigStartFreq == NULL){
    return -1;
    };
  SpectrumConfigStopFreq = (DLL_SpectrumConfigStopFreq) GetProcAddress(hDll,"SpectrumConfigStopFreq");//得到函数句柄
  if(SpectrumConfigStopFreq == NULL){
    return -1;
    };
  SpectrumConfigCenterFreq = (DLL_SpectrumConfigCenterFreq) GetProcAddress(hDll,"SpectrumConfigCenterFreq");//得到函数句柄
  if(SpectrumConfigCenterFreq == NULL){
    return -1;
    };
  SpectrumConfigSpanFreq = (DLL_SpectrumConfigSpanFreq) GetProcAddress(hDll,"SpectrumConfigSpanFreq");//得到函数句柄
  if(SpectrumConfigSpanFreq == NULL){
    return -1;
    };
  SpectrumConfigRefLevelAmplitScale = (DLL_SpectrumConfigRefLevelAmplitScale) GetProcAddress(hDll,"SpectrumConfigRefLevelAmplitScale");//得到函数句柄
  if(SpectrumConfigRefLevelAmplitScale == NULL){
    return -1;
    };
  SpectrumConfigSweepMode = (DLL_SpectrumConfigSweepMode) GetProcAddress(hDll,"SpectrumConfigSweepMode");//得到函数句柄
  if(SpectrumConfigSweepMode == NULL){
    return -1;
    };
  SpectrumConfigResolutionBandwidth = (DLL_SpectrumConfigResolutionBandwidth) GetProcAddress(hDll,"SpectrumConfigResolutionBandwidth");//得到函数句柄
  if(SpectrumConfigResolutionBandwidth == NULL){
    return -1;
    };
  SpectrumConfigVideoBandwidth = (DLL_SpectrumConfigVideoBandwidth) GetProcAddress(hDll,"SpectrumConfigVideoBandwidth");//得到函数句柄
  if(SpectrumConfigVideoBandwidth == NULL){
    return -1;
    };
  SpectrumConfigDetectionMode = (DLL_SpectrumConfigDetectionMode) GetProcAddress(hDll,"SpectrumConfigDetectionMode");//得到函数句柄
  if(SpectrumConfigDetectionMode == NULL){
    return -1;
    };
  SpectrumPlaceNormalMarker = (DLL_SpectrumPlaceNormalMarker) GetProcAddress(hDll,"SpectrumPlaceNormalMarker");//得到函数句柄
  if(SpectrumPlaceNormalMarker == NULL){
    return -1;
    };
  SpectrumPlaceHighestPeakMarker = (DLL_SpectrumPlaceHighestPeakMarker) GetProcAddress(hDll,"SpectrumPlaceHighestPeakMarker");//得到函数句柄
  if(SpectrumPlaceHighestPeakMarker == NULL){
    return -1;
    };
  SpectrumPlaceNextHighestPeakMarker = (DLL_SpectrumPlaceNextHighestPeakMarker) GetProcAddress(hDll,"SpectrumPlaceNextHighestPeakMarker");//得到函数句柄
  if(SpectrumPlaceNextHighestPeakMarker == NULL){
    return -1;
    };
  SpectrumPlaceNextRightHighestPeak = (DLL_SpectrumPlaceNextRightHighestPeak) GetProcAddress(hDll,"SpectrumPlaceNextRightHighestPeak");//得到函数句柄
  if(SpectrumPlaceNextRightHighestPeak == NULL){
    return -1;
    };
  SpectrumPlaceNextLeftHighestPeak = (DLL_SpectrumPlaceNextLeftHighestPeak) GetProcAddress(hDll,"SpectrumPlaceNextLeftHighestPeak");//得到函数句柄
  if(SpectrumPlaceNextLeftHighestPeak == NULL){
    return -1;
    };
  SpectrumPerformTrace = (DLL_SpectrumPerformTrace) GetProcAddress(hDll,"SpectrumPerformTrace");//得到函数句柄
  if(SpectrumPerformTrace == NULL){
    return -1;
    };
  SpectrumPerformSweep = (DLL_SpectrumPerformSweep) GetProcAddress(hDll,"SpectrumPerformSweep");//得到函数句柄
  if(SpectrumPerformSweep == NULL){
    return -1;
    };
  SpectrumQueryMarkerAmplitValue = (DLL_SpectrumQueryMarkerAmplitValue) GetProcAddress(hDll,"SpectrumQueryMarkerAmplitValue");//得到函数句柄
  if(SpectrumQueryMarkerAmplitValue == NULL){
    return -1;
    };
  SpectrumQueryMarkerFreqValue = (DLL_SpectrumQueryMarkerFreqValue) GetProcAddress(hDll,"SpectrumQueryMarkerFreqValue");//得到函数句柄
  if(SpectrumQueryMarkerFreqValue == NULL){
    return -1;
    };
  SpectrumQueryMarkerBandwidth = (DLL_SpectrumQueryMarkerBandwidth) GetProcAddress(hDll,"SpectrumQueryMarkerBandwidth");//得到函数句柄
  if(SpectrumQueryMarkerBandwidth == NULL){
    return -1;
    };
  SpectrumQueryTraceValue = (DLL_SpectrumQueryTraceValue) GetProcAddress(hDll,"SpectrumQueryTraceValue");//得到函数句柄
  if(SpectrumQueryTraceValue == NULL){
    return -1;
    };
  SpectrumQuerySweepTimeValue = (DLL_SpectrumQuerySweepTimeValue) GetProcAddress(hDll,"SpectrumQuerySweepTimeValue");//得到函数句柄
  if(SpectrumQuerySweepTimeValue == NULL){
    return -1;
    };
  SpectrumQuerySweepTime = (DLL_SpectrumQuerySweepTime) GetProcAddress(hDll,"SpectrumQuerySweepTime");//得到函数句柄
  if(SpectrumQuerySweepTime == NULL){
    return -1;
    };	
  SpectrumQuerySetDateValue = (DLL_SpectrumQuerySetDateValue) GetProcAddress(hDll,"SpectrumQuerySetDateValue");//得到函数句柄
  if(SpectrumQuerySetDateValue == NULL){
    return -1;
    };
  SpectrumClose = (DLL_SpectrumClose) GetProcAddress(hDll,"SpectrumClose");//得到函数句柄
  if(SpectrumClose == NULL){
    return -1;
    };
  set_Spectrum_Debugflag = (DLL_set_Spectrum_Debugflag) GetProcAddress(hDll,"set_Spectrum_Debugflag");//得到函数句柄
  if(set_Spectrum_Debugflag == NULL){
    return -1;
    };
  
   SpectrumSetMeasMode = (DLL_SpectrumSetMeasMode) GetProcAddress(hDll,"SpectrumSetMeasMode");//得到函数句柄
  if(SpectrumSetMeasMode == NULL){
    return -1;
    };
  SpectrumSetMeasSAMode = (DLL_SpectrumSetMeasSAMode) GetProcAddress(hDll,"SpectrumSetMeasSAMode");//得到函数句柄
  if(SpectrumSetMeasSAMode == NULL){
    return -1;
    };
  SpectrumConfigNoiseFigureTraceType = (DLL_SpectrumConfigNoiseFigureTraceType) GetProcAddress(hDll,"SpectrumConfigNoiseFigureTraceType");//得到函数句柄
  if(SpectrumConfigNoiseFigureTraceType == NULL){
    return -1;
    };

  SpectrumConfigNoiseFigureSweepFreq = (DLL_SpectrumConfigNoiseFigureSweepFreq) GetProcAddress(hDll,"SpectrumConfigNoiseFigureSweepFreq");//得到函数句柄
  if(SpectrumConfigNoiseFigureSweepFreq == NULL){
    return -1;
    };
  SpectrumQueryNoiseFigureTraceValue = (DLL_SpectrumQueryNoiseFigureTraceValue) GetProcAddress(hDll,"SpectrumQueryNoiseFigureTraceValue");//得到函数句柄
  if(SpectrumQueryNoiseFigureTraceValue == NULL){
    return -1;
    };
    SpectrumSetCalAutoState = (DLL_SpectrumSetCalAutoState) GetProcAddress(hDll,"SpectrumSetCalAutoState");//得到函数句柄
  if(SpectrumSetCalAutoState == NULL){
    return -1;
    };
   SpectrumConfigureLogPlotMeasurement = (DLL_SpectrumConfigureLogPlotMeasurement) GetProcAddress(hDll,"SpectrumConfigureLogPlotMeasurement");//得到函数句柄
   if(SpectrumConfigureLogPlotMeasurement == NULL){
    return -1;
    };

  SpectrumConfigPhaseNoiseCarrierFrequency = (DLL_SpectrumConfigPhaseNoiseCarrierFrequency) GetProcAddress(hDll,"SpectrumConfigPhaseNoiseCarrierFrequency");//得到函数句柄
  if(SpectrumConfigPhaseNoiseCarrierFrequency == NULL){
    return -1;
    };
  SpectrumConfigPhaseNoiseSweepOffFrequency = (DLL_SpectrumConfigPhaseNoiseSweepOffFrequency) GetProcAddress(hDll,"SpectrumConfigPhaseNoiseSweepOffFrequency");//得到函数句柄
  if(SpectrumConfigPhaseNoiseSweepOffFrequency == NULL){
    return -1;
    };
  
  SpectrumQueryPhaseNoiseTraceValue = (DLL_SpectrumQueryPhaseNoiseTraceValue) GetProcAddress(hDll,"SpectrumQueryPhaseNoiseTraceValue");//得到函数句柄
  if(SpectrumQueryPhaseNoiseTraceValue == NULL){
    return -1;
    };

  SpectrumQueryNoiseLoadSyscal = (DLL_SpectrumQueryNoiseLoadSyscal) GetProcAddress(hDll,"SpectrumQueryNoiseLoadSyscal");//得到函数句柄
  if(SpectrumQueryNoiseLoadSyscal == NULL){
    return -1;
    };
  SpectrumQueryNoiseFigureGainTraceValue = (DLL_SpectrumQueryNoiseFigureGainTraceValue) GetProcAddress(hDll,"SpectrumQueryNoiseFigureGainTraceValue");//得到函数句柄
  if(SpectrumQueryNoiseFigureGainTraceValue == NULL){
    return -1;
    };
	
  SpectrumSetTrigModeAndDelayTime = (DLL_SpectrumSetTrigModeAndDelayTime) GetProcAddress(hDll,"SpectrumSetTrigModeAndDelayTime");//得到函数句柄
  if(SpectrumSetTrigModeAndDelayTime == NULL){
   return -1;
   }; 
  SpectrumQureyTOI = (DLL_SpectrumQureyTOI) GetProcAddress(hDll,"SpectrumQureyTOI");//得到函数句柄
  if(SpectrumQureyTOI == NULL){
   return -1;
   };  
  SpectrumQueryNoiseFigureConfig = (DLL_SpectrumQueryNoiseFigureConfig) GetProcAddress(hDll,"SpectrumQueryNoiseFigureConfig");//得到函数句柄
  if(SpectrumQueryNoiseFigureGainTraceValue == NULL){
    return -1;
    };
  SpectrumQueryAttenValue = (DLL_SpectrumQueryAttenValue) GetProcAddress(hDll,"SpectrumQueryAttenValue");//得到函数句柄
  if(SpectrumQueryAttenValue == NULL){
    return -1;
    };
  return 0;
}
//指令发生器控制接口
int InitDutCtrlDllFunctions(HINSTANCE hDll)
{
  DutCtrlInit = (DLL_DutCtrlInit) GetProcAddress(hDll,"DutCtrlInit");//得到函数句柄
  if(DutCtrlInit == NULL){
    return -1;
    };
  DutCtrlReset = (DLL_DutCtrlReset) GetProcAddress(hDll,"DutCtrlReset");//得到函数句柄
  if(DutCtrlReset == NULL){
    return -1;
    };
  DutCtrlConfigChannel = (DLL_DutCtrlConfigChannel) GetProcAddress(hDll,"DutCtrlConfigChannel");//得到函数句柄
  if(DutCtrlConfigChannel == NULL){
    return -1;
    };
  DutCtrlClose = (DLL_DutCtrlClose) GetProcAddress(hDll,"DutCtrlClose");//得到函数句柄
  if(DutCtrlClose == NULL){
    return -1;
    };
  getDutCtrlChannelNums = (DLL_getDutCtrlChannelNums) GetProcAddress(hDll,"getDutCtrlChannelNums");//得到函数句柄
  if(getDutCtrlChannelNums == NULL){
    return -1;
    };
  set_DutCtrl_Debugflag = (DLL_set_DutCtrl_Debugflag) GetProcAddress(hDll,"set_DutCtrl_Debugflag");//得到函数句柄
  if(set_DutCtrl_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//函数功能：初始化数字IO所有专用函数句柄:不带共用函数
int InitDataIODllFunctions(HINSTANCE hDll)
{
  DataIOInit = (DLL_DataIOInit) GetProcAddress(hDll,"DataIOInit");//得到函数句柄
  if(DataIOInit == NULL){
    return -1;
    };
  DataIOReset = (DLL_DataIOReset) GetProcAddress(hDll,"DataIOReset");//得到函数句柄
  if(DataIOReset == NULL){
    return -1;
    };
  DataIOConfigPort = (DLL_DataIOConfigPort) GetProcAddress(hDll,"DataIOConfigPort");//得到函数句柄
  if(DataIOConfigPort == NULL){
    return -1;
    };
  DataIOConfigTriggerIn = (DLL_DataIOConfigTriggerIn) GetProcAddress(hDll,"DataIOConfigTriggerIn");//得到函数句柄
  if(DataIOConfigTriggerIn == NULL){
    return -1;
    };
  DataIOConfigTriggerOut = (DLL_DataIOConfigTriggerOut) GetProcAddress(hDll,"DataIOConfigTriggerOut");//得到函数句柄
  if(DataIOConfigTriggerOut == NULL){
    return -1;
    };
  DataIOConfigRegister = (DLL_DataIOConfigRegister) GetProcAddress(hDll,"DataIOConfigRegister");//得到函数句柄
  if(DataIOConfigRegister == NULL){
    return -1;
    };
  DataIOConfigInterrupt = (DLL_DataIOConfigInterrupt) GetProcAddress(hDll,"DataIOConfigInterrupt");//得到函数句柄
  if(DataIOConfigInterrupt == NULL){
    return -1;
    };
  DataIOPerformWritePort = (DLL_DataIOPerformWritePort) GetProcAddress(hDll,"DataIOPerformWritePort");//得到函数句柄
  if(DataIOPerformWritePort == NULL){
    return -1;
    };
  DataIOPerformReadPort = (DLL_DataIOPerformReadPort) GetProcAddress(hDll,"DataIOPerformReadPort");//得到函数句柄
  if(DataIOPerformReadPort == NULL){
    return -1;
    };
  DataIOQueryDirectIO = (DLL_DataIOQueryDirectIO) GetProcAddress(hDll,"DataIOQueryDirectIO");//得到函数句柄
  if(DataIOQueryDirectIO == NULL){
    return -1;
    };
  DataIOQueryPort = (DLL_DataIOQueryPort) GetProcAddress(hDll,"DataIOQueryPort");//得到函数句柄
  if(DataIOQueryPort == NULL){
    return -1;
    };
  DataIOQueryInterrupt = (DLL_DataIOQueryInterrupt) GetProcAddress(hDll,"DataIOQueryInterrupt");//得到函数句柄
  if(DataIOQueryInterrupt == NULL){
    return -1;
    };
  DataIOQueryRegister = (DLL_DataIOQueryRegister) GetProcAddress(hDll,"DataIOQueryRegister");//得到函数句柄
  if(DataIOQueryRegister == NULL){
    return -1;
    };
  DataIOQueryTriggerOut = (DLL_DataIOQueryTriggerOut) GetProcAddress(hDll,"DataIOQueryTriggerOut");//得到函数句柄
  if(DataIOQueryTriggerOut == NULL){
    return -1;
    };
  DataIOQueryTriggerIn = (DLL_DataIOQueryTriggerIn) GetProcAddress(hDll,"DataIOQueryTriggerIn");//得到函数句柄
  if(DataIOQueryTriggerIn == NULL){
    return -1;
    };
  DataIOClose = (DLL_DataIOClose) GetProcAddress(hDll,"DataIOClose");//得到函数句柄
  if(DataIOClose == NULL){
    return -1;
    };
  set_DataIO_Debugflag = (DLL_set_DataIO_Debugflag) GetProcAddress(hDll,"set_DataIO_Debugflag");//得到函数句柄
  if(set_DataIO_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////数字IO End of AutoCodes(17:12:10 15-06-2006)


//////////////////////////////////////////////////////////////////////频率计 Begin of AutoCodes(14:44:18 24-05-2006)

//函数功能：初始化频率计所有专用函数句柄:不带共用函数
int InitCymometerDllFunctions(HINSTANCE hDll)
{
  CymometerInit = (DLL_CymometerInit) GetProcAddress(hDll,"CymometerInit");//得到函数句柄
  if(CymometerInit == NULL){
    return -1;
    };
  CymometerReset = (DLL_CymometerReset) GetProcAddress(hDll,"CymometerReset");//得到函数句柄
  if(CymometerReset == NULL){
    return -1;
    };
  CymometerConfigActiveChannel = (DLL_CymometerConfigActiveChannel) GetProcAddress(hDll,"CymometerConfigActiveChannel");//得到函数句柄
  if(CymometerConfigActiveChannel == NULL){
    return -1;
    };
  CymometerConfigAveraging = (DLL_CymometerConfigAveraging) GetProcAddress(hDll,"CymometerConfigAveraging");//得到函数句柄
  if(CymometerConfigAveraging == NULL){
    return -1;
    };
  CymometerConfigGateTime = (DLL_CymometerConfigGateTime) GetProcAddress(hDll,"CymometerConfigGateTime");//得到函数句柄
  if(CymometerConfigGateTime == NULL){
    return -1;
    };
  CymometerConfigResolution = (DLL_CymometerConfigResolution) GetProcAddress(hDll,"CymometerConfigResolution");//得到函数句柄
  if(CymometerConfigResolution == NULL){
    return -1;
    };
  CymometerConfigChannelImpedance = (DLL_CymometerConfigChannelImpedance) GetProcAddress(hDll,"CymometerConfigChannelImpedance");//得到函数句柄
  if(CymometerConfigChannelImpedance == NULL){
    return -1;
    };
  CymometerQueryFreqValue = (DLL_CymometerQueryFreqValue) GetProcAddress(hDll,"CymometerQueryFreqValue");//得到函数句柄
  if(CymometerQueryFreqValue == NULL){
    return -1;
    };
  CymometerClose = (DLL_CymometerClose) GetProcAddress(hDll,"CymometerClose");//得到函数句柄
  if(CymometerClose == NULL){
    return -1;
    };
  set_Cymometer_Debugflag = (DLL_set_Cymometer_Debugflag) GetProcAddress(hDll,"set_Cymometer_Debugflag");//得到函数句柄
  if(set_Cymometer_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////频率计 End of AutoCodes(14:44:18 24-05-2006)


//////////////////////////////////////////////////////////////////////数字示波器 Begin of AutoCodes(10:40:59 31-05-2006)

//函数功能：初始化数字示波器所有专用函数句柄:不带共用函数
int InitOscillographDllFunctions(HINSTANCE hDll)
{
  OscillographInit = (DLL_OscillographInit) GetProcAddress(hDll,"OscillographInit");//得到函数句柄
  if(OscillographInit == NULL){
    return -1;
    };
  OscillographReset = (DLL_OscillographReset) GetProcAddress(hDll,"OscillographReset");//得到函数句柄
  if(OscillographReset == NULL){
    return -1;
    };
  OscillographConfigActiveChannel = (DLL_OscillographConfigActiveChannel) GetProcAddress(hDll,"OscillographConfigActiveChannel");//得到函数句柄
  if(OscillographConfigActiveChannel == NULL){
    return -1;
    };
  OscillographConfigChannelStatus = (DLL_OscillographConfigChannelStatus) GetProcAddress(hDll,"OscillographConfigChannelStatus");//得到函数句柄
  if(OscillographConfigChannelStatus == NULL){
    return -1;
    };
  OscillographConfigAutoSet = (DLL_OscillographConfigAutoSet) GetProcAddress(hDll,"OscillographConfigAutoSet");//得到函数句柄
  if(OscillographConfigAutoSet == NULL){
    return -1;
    };
  OscillographConfigMeasureType = (DLL_OscillographConfigMeasureType) GetProcAddress(hDll,"OscillographConfigMeasureType");//得到函数句柄
  if(OscillographConfigMeasureType == NULL){
    return -1;
    };
  OscillographConfigVertical = (DLL_OscillographConfigVertical) GetProcAddress(hDll,"OscillographConfigVertical");//得到函数句柄
  if(OscillographConfigVertical == NULL){
    return -1;
    };
  OscillographConfigHorizontal = (DLL_OscillographConfigHorizontal) GetProcAddress(hDll,"OscillographConfigHorizontal");//得到函数句柄
  if(OscillographConfigHorizontal == NULL){
    return -1;
    };
  OscillographConfigTriggerClass = (DLL_OscillographConfigTriggerClass) GetProcAddress(hDll,"OscillographConfigTriggerClass");//得到函数句柄
  if(OscillographConfigTriggerClass == NULL){
    return -1;
    };
  OscillographConfigEdgeTriggerSource = (DLL_OscillographConfigEdgeTriggerSource) GetProcAddress(hDll,"OscillographConfigEdgeTriggerSource");//得到函数句柄
  if(OscillographConfigEdgeTriggerSource == NULL){
    return -1;
    };
  OscillographConfigEdgeTriggerSlope = (DLL_OscillographConfigEdgeTriggerSlope) GetProcAddress(hDll,"OscillographConfigEdgeTriggerSlope");//得到函数句柄
  if(OscillographConfigEdgeTriggerSlope == NULL){
    return -1;
    };
  OscillographConfigEdgeTriggerMode = (DLL_OscillographConfigEdgeTriggerMode) GetProcAddress(hDll,"OscillographConfigEdgeTriggerMode");//得到函数句柄
  if(OscillographConfigEdgeTriggerMode == NULL){
    return -1;
    };
  OscillographConfigAcquireMode = (DLL_OscillographConfigAcquireMode) GetProcAddress(hDll,"OscillographConfigAcquireMode");//得到函数句柄
  if(OscillographConfigAcquireMode == NULL){
    return -1;
    };
  OscillographConfigRunStopSingle = (DLL_OscillographConfigRunStopSingle) GetProcAddress(hDll,"OscillographConfigRunStopSingle");//得到函数句柄
  if(OscillographConfigRunStopSingle == NULL){
    return -1;
    };
  OscillographQueryValue = (DLL_OscillographQueryValue) GetProcAddress(hDll,"OscillographQueryValue");//得到函数句柄
  if(OscillographQueryValue == NULL){
    return -1;
    };
	OscillographQueryListValue = (DLL_OscillographQueryListValue) GetProcAddress(hDll,"OscillographQueryListValue");//得到函数句柄
  if(OscillographQueryListValue == NULL){
    return -1;
    };//add20070913
  OscillographClose = (DLL_OscillographClose) GetProcAddress(hDll,"OscillographClose");//得到函数句柄
  if(OscillographClose == NULL){
    return -1;
    };
  set_Oscillograph_Debugflag = (DLL_set_Oscillograph_Debugflag) GetProcAddress(hDll,"set_Oscillograph_Debugflag");//得到函数句柄
  if(set_Oscillograph_Debugflag == NULL){
    return -1;
    };
  OscillographConfigEdgeTriggerCouple = (DLL_OscillographConfigEdgeTriggerCouple) GetProcAddress(hDll,"OscillographConfigEdgeTriggerCouple");//得到函数句柄
  if(OscillographConfigEdgeTriggerCouple == NULL){
    return -1;
    };
  OscillographCalibrate = (DLL_OscillographCalibrate) GetProcAddress(hDll,"OscillographCalibrate");//得到函数句柄
  if(OscillographCalibrate == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////数字示波器 End of AutoCodes(10:40:59 31-05-2006)

//////////////////////////////////////////////////////////////////////协议分析仪 Begin of AutoCodes(20:10:04 21-11-2005)

//函数功能：初始化协议分析仪所有专用函数句柄:不带共用函数
int InitProtocolDllFunctions(HINSTANCE hDll)
{
  ProtocolInit = (DLL_ProtocolInit) GetProcAddress(hDll,"ProtocolInit");//得到函数句柄
  if(ProtocolInit == NULL){
    return -1;
    };
  ProtocolReset = (DLL_ProtocolReset) GetProcAddress(hDll,"ProtocolReset");//得到函数句柄
  if(ProtocolReset == NULL){
    return -1;
    };
  ProtocolSelftest = (DLL_ProtocolSelftest) GetProcAddress(hDll,"ProtocolSelftest");//得到函数句柄
  if(ProtocolSelftest == NULL){
    return -1;
    };
  ProtocolConfig = (DLL_ProtocolConfig) GetProcAddress(hDll,"ProtocolConfig");//得到函数句柄
  if(ProtocolConfig == NULL){
    return -1;
    };
  ProtocolCaptureBegin = (DLL_ProtocolCaptureBegin) GetProcAddress(hDll,"ProtocolCaptureBegin");//得到函数句柄
  if(ProtocolCaptureBegin == NULL){
    return -1;
    };
  ProtocolCaptureStop = (DLL_ProtocolCaptureStop) GetProcAddress(hDll,"ProtocolCaptureStop");//得到函数句柄
  if(ProtocolCaptureStop == NULL){
    return -1;
    };
  ProtocolReadData = (DLL_ProtocolReadData) GetProcAddress(hDll,"ProtocolReadData");//得到函数句柄
  if(ProtocolReadData == NULL){
    return -1;
    };
  ProtocolClose = (DLL_ProtocolClose) GetProcAddress(hDll,"ProtocolClose");//得到函数句柄
  if(ProtocolClose == NULL){
    return -1;
    };
  set_Protocol_Debugflag = (DLL_set_Protocol_Debugflag) GetProcAddress(hDll,"set_Protocol_Debugflag");//得到函数句柄
  if(set_Protocol_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////协议分析仪 End of AutoCodes(20:10:04 21-11-2005)

//////////////////////////////////////////////////////////////////////模块化电源 Begin of AutoCodes(07:35:02 15-06-2006)

//函数功能：初始化模块化电源所有专用函数句柄:不带共用函数

int InitDCPowerDllFunctions(HINSTANCE hDll)
{
  DCModuleInit = (DLL_DCModuleInit) GetProcAddress(hDll,"DCModuleInit");//得到函数句柄
  if(DCModuleInit == NULL){
    return -1;
    };
  DCModuleReset = (DLL_DCModuleReset) GetProcAddress(hDll,"DCModuleReset");//得到函数句柄
  if(DCModuleReset == NULL){
    return -1;
    };
	DCModuleCloseRm = (DLL_DCModuleCloseRm) GetProcAddress(hDll,"DCModuleCloseRm");//得到函数句柄
  if(DCModuleCloseRm == NULL){
    return -1;
    };
  DCModuleConfigActiveChannel = (DLL_DCModuleConfigActiveChannel) GetProcAddress(hDll,"DCModuleConfigActiveChannel");//得到函数句柄
  if(DCModuleConfigActiveChannel == NULL){
    return -1;
    };
  DCModuleConfigOutputStatus = (DLL_DCModuleConfigOutputStatus) GetProcAddress(hDll,"DCModuleConfigOutputStatus");//得到函数句柄
  if(DCModuleConfigOutputStatus == NULL){
    return -1;
    };
  DCModuleConfigVoltage = (DLL_DCModuleConfigVoltage) GetProcAddress(hDll,"DCModuleConfigVoltage");//得到函数句柄
  if(DCModuleConfigVoltage == NULL){
    return -1;
    };
  DCModuleConfigCurrent = (DLL_DCModuleConfigCurrent) GetProcAddress(hDll,"DCModuleConfigCurrent");//得到函数句柄
  if(DCModuleConfigCurrent == NULL){
    return -1;
    };
  DCModuleConfigProtVolt = (DLL_DCModuleConfigProtVolt) GetProcAddress(hDll,"DCModuleConfigProtVolt");//得到函数句柄
  if(DCModuleConfigProtVolt == NULL){
    return -1;
    };
  DCModuleConfigProtCurrStatus = (DLL_DCModuleConfigProtCurrStatus) GetProcAddress(hDll,"DCModuleConfigProtCurrStatus");//得到函数句柄
  if(DCModuleConfigProtCurrStatus == NULL){
    return -1;
    };
  DCModuleConfigProtClear = (DLL_DCModuleConfigProtClear) GetProcAddress(hDll,"DCModuleConfigProtClear");//得到函数句柄
  if(DCModuleConfigProtClear == NULL){
    return -1;
    };
  DCModuleQueryData = (DLL_DCModuleQueryData) GetProcAddress(hDll,"DCModuleQueryData");//得到函数句柄
  if(DCModuleQueryData == NULL){
    return -1;
    };
  DCModuleClose = (DLL_DCModuleClose) GetProcAddress(hDll,"DCModuleClose");//得到函数句柄
  if(DCModuleClose == NULL){
    return -1;
    };
  set_DCModule_Debugflag = (DLL_set_DCModule_Debugflag) GetProcAddress(hDll,"set_DCModule_Debugflag");//得到函数句柄
  if(set_DCModule_Debugflag == NULL){
    return -1;
    };
  return 0;
}			  
//函数功能：初始化模块化电源所有专用函数句柄:不带共用函数

int InitDCModuleDllFunctions(HINSTANCE hDll)
{
  OpenInspect = (DLL_OpenInspect) GetProcAddress(hDll,"OpenInspect");//得到函数句柄
  if(OpenInspect == NULL){
    return -1;
    };
  CloseInspect = (DLL_CloseInspect) GetProcAddress(hDll,"CloseInspect");//得到函数句柄
  if(CloseInspect == NULL){
    return -1;
    };
	SetOutputState = (DLL_SetOutputState) GetProcAddress(hDll,"SetOutputState");//得到函数句柄
  if(SetOutputState == NULL){
    return -1;
    };
  SetnMainOrSecondState = (DLL_SetnMainOrSecondState) GetProcAddress(hDll,"SetnMainOrSecondState");//得到函数句柄
  if(SetnMainOrSecondState == NULL){
    return -1;
    };
  ReadMultCurrDataFromInspect = (DLL_ReadMultCurrDataFromInspect) GetProcAddress(hDll,"ReadMultCurrDataFromInspect");//得到函数句柄
  if(ReadMultCurrDataFromInspect == NULL){
    return -1;
    };
  ReadOneMultVoltDataFromInspect = (DLL_ReadOneMultVoltDataFromInspect) GetProcAddress(hDll,"ReadOneMultVoltDataFromInspect");//得到函数句柄
  if(ReadOneMultVoltDataFromInspect == NULL){
    return -1;
    };
  ReadOneVoltDataFromInspect = (DLL_ReadOneVoltDataFromInspect) GetProcAddress(hDll,"ReadOneVoltDataFromInspect");//得到函数句柄
  if(ReadOneVoltDataFromInspect == NULL){
    return -1;
    };
   SetnnAttenValue = (DLL_SetnnAttenValue) GetProcAddress(hDll,"SetnnAttenValue");//得到函数句柄
  if(SetnnAttenValue == NULL){
    return -1;
    };
  /*
  DCModuleConfigProtVolt = (DLL_DCModuleConfigProtVolt) GetProcAddress(hDll,"DCModuleConfigProtVolt");//得到函数句柄
  if(DCModuleConfigProtVolt == NULL){
    return -1;
    };
  DCModuleConfigProtCurrStatus = (DLL_DCModuleConfigProtCurrStatus) GetProcAddress(hDll,"DCModuleConfigProtCurrStatus");//得到函数句柄
  if(DCModuleConfigProtCurrStatus == NULL){
    return -1;
    };
  DCModuleConfigProtClear = (DLL_DCModuleConfigProtClear) GetProcAddress(hDll,"DCModuleConfigProtClear");//得到函数句柄
  if(DCModuleConfigProtClear == NULL){
    return -1;
    };
  DCModuleQueryData = (DLL_DCModuleQueryData) GetProcAddress(hDll,"DCModuleQueryData");//得到函数句柄
  if(DCModuleQueryData == NULL){
    return -1;
    };
  DCModuleClose = (DLL_DCModuleClose) GetProcAddress(hDll,"DCModuleClose");//得到函数句柄
  if(DCModuleClose == NULL){
    return -1;
    };
	*/
  set_DCModule_Debugflag = (DLL_set_DCModule_Debugflag) GetProcAddress(hDll,"set_DCModule_Debugflag");//得到函数句柄
  if(set_DCModule_Debugflag == NULL){
    return -1;
    };
  return 0;
}			  
//////////////////////////////////////////////////////////////////////模块化电源 End of AutoCodes(07:35:02 15-06-2006)

//////////////////////////////////////////////////////////////////////噪声仪 Begin of AutoCodes(09:45:28 10-02-2006)

//函数功能：初始化噪声仪所有专用函数句柄:不带共用函数
int InitNoisemeterDllFunctions(HINSTANCE hDll)
{
  NoisemeterInit = (DLL_NoisemeterInit) GetProcAddress(hDll,"NoisemeterInit");//得到函数句柄
  if(NoisemeterInit == NULL){
    return -1;
    };
  NoisemeterReset = (DLL_NoisemeterReset) GetProcAddress(hDll,"NoisemeterReset");//得到函数句柄
  if(NoisemeterReset == NULL){
    return -1;
    };
  NoisemeterConfigFixedFreq = (DLL_NoisemeterConfigFixedFreq) GetProcAddress(hDll,"NoisemeterConfigFixedFreq");//得到函数句柄
  if(NoisemeterConfigFixedFreq == NULL){
    return -1;
    };
  NoisemeterConfigListFreq = (DLL_NoisemeterConfigListFreq) GetProcAddress(hDll,"NoisemeterConfigListFreq");//得到函数句柄
  if(NoisemeterConfigListFreq == NULL){
    return -1;
    };
  
  NoisemeterConfigAveraging = (DLL_NoisemeterConfigAveraging) GetProcAddress(hDll,"NoisemeterConfigAveraging");//得到函数句柄
  if(NoisemeterConfigAveraging == NULL){
    return -1;
    };
  NoisemeterConfigNoiseLossBefore = (DLL_NoisemeterConfigNoiseLossBefore) GetProcAddress(hDll,"NoisemeterConfigNoiseLossBefore");//得到函数句柄
  if(NoisemeterConfigNoiseLossBefore == NULL){
    return -1;
    };
  NoisemeterConfigNoiseLossAfter = (DLL_NoisemeterConfigNoiseLossAfter) GetProcAddress(hDll,"NoisemeterConfigNoiseLossAfter");//得到函数句柄
  if(NoisemeterConfigNoiseLossAfter == NULL){
    return -1;
    };
  NoisemeterConfigNoiseLossMode = (DLL_NoisemeterConfigNoiseLossMode) GetProcAddress(hDll,"NoisemeterConfigNoiseLossMode");//得到函数句柄
  if(NoisemeterConfigNoiseLossMode == NULL){
    return -1;
    };
  NoisemeterConfigCalOnoff = (DLL_NoisemeterConfigCalOnoff) GetProcAddress(hDll,"NoisemeterConfigCalOnoff");//得到函数句柄
  if(NoisemeterConfigCalOnoff == NULL){
    return -1;
    };
  NoisemeterQueryNoiseFigureFixed = (DLL_NoisemeterQueryNoiseFigureFixed) GetProcAddress(hDll,"NoisemeterQueryNoiseFigureFixed");//得到函数句柄
  if(NoisemeterQueryNoiseFigureFixed == NULL){
    return -1;
    };
  NoisemeterQueryNoiseFigureList = (DLL_NoisemeterQueryNoiseFigureList) GetProcAddress(hDll,"NoisemeterQueryNoiseFigureList");//得到函数句柄
  if(NoisemeterQueryNoiseFigureList == NULL){
    return -1;
    };
  NoisemeterPerformCalibration = (DLL_NoisemeterPerformCalibration) GetProcAddress(hDll,"NoisemeterPerformCalibration");//得到函数句柄
  if(NoisemeterPerformCalibration == NULL){
    return -1;
    };
  
  NoisemeterConfigSweepMode = (DLL_NoisemeterConfigSweepMode) GetProcAddress(hDll,"NoisemeterConfigSweepMode");//得到函数句柄
  if(NoisemeterConfigSweepMode == NULL){
    return -1;
    };
  NoisemeterConfigRenewSweep = (DLL_NoisemeterConfigRenewSweep) GetProcAddress(hDll,"NoisemeterConfigRenewSweep");//得到函数句柄
  if(NoisemeterConfigRenewSweep == NULL){
    return -1;
    };
  NoisemeterQueryGainFixed = (DLL_NoisemeterQueryGainFixed) GetProcAddress(hDll,"NoisemeterQueryGainFixed");//得到函数句柄
  if(NoisemeterQueryGainFixed == NULL){
    return -1;
    };
  NoisemeterQueryGainList = (DLL_NoisemeterQueryGainList) GetProcAddress(hDll,"NoisemeterQueryGainList");//得到函数句柄
  if(NoisemeterQueryGainList == NULL){
    return -1;
    };
  
  NoisemeterClose = (DLL_NoisemeterClose) GetProcAddress(hDll,"NoisemeterClose");//得到函数句柄
  if(NoisemeterClose == NULL){
    return -1;
    };
  NoisemeterLoadCal = (DLL_NoisemeterLoadCal) GetProcAddress(hDll,"NoisemeterLoadCal");//得到函数句柄
  if(NoisemeterLoadCal == NULL){
    return -1;
    };
  NoisemeterQueryStartStopFreq = (DLL_NoisemeterQueryStartStopFreq) GetProcAddress(hDll,"NoisemeterQueryStartStopFreq");//得到函数句柄
  if(NoisemeterQueryStartStopFreq == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////噪声仪 End of AutoCodes(09:45:28 10-02-2006)


//////////////////////////////////////////////////////////////////////电子负载 Begin of AutoCodes(07:34:47 15-06-2006)

//函数功能：初始化电子负载所有专用函数句柄:不带共用函数
int InitLoadDllFunctions(HINSTANCE hDll)
{
  LoadInit = (DLL_LoadInit) GetProcAddress(hDll,"LoadInit");//得到函数句柄
  if(LoadInit == NULL){
    return -1;
    };
  LoadReset = (DLL_LoadReset) GetProcAddress(hDll,"LoadReset");//得到函数句柄
  if(LoadReset == NULL){
    return -1;
    };
  LoadConfigInputState = (DLL_LoadConfigInputState) GetProcAddress(hDll,"LoadConfigInputState");//得到函数句柄
  if(LoadConfigInputState == NULL){
    return -1;
    };
  LoadConfigOperatingMode = (DLL_LoadConfigOperatingMode) GetProcAddress(hDll,"LoadConfigOperatingMode");//得到函数句柄
  if(LoadConfigOperatingMode == NULL){
    return -1;
    };
  LoadConfigActiveChannel = (DLL_LoadConfigActiveChannel) GetProcAddress(hDll,"LoadConfigActiveChannel");//得到函数句柄
  if(LoadConfigActiveChannel == NULL){
    return -1;
    };
  LoadConfigVoltage = (DLL_LoadConfigVoltage) GetProcAddress(hDll,"LoadConfigVoltage");//得到函数句柄
  if(LoadConfigVoltage == NULL){
    return -1;
    };
  LoadConfigCurrent = (DLL_LoadConfigCurrent) GetProcAddress(hDll,"LoadConfigCurrent");//得到函数句柄
  if(LoadConfigCurrent == NULL){
    return -1;
    };
  LoadConfigResistance = (DLL_LoadConfigResistance) GetProcAddress(hDll,"LoadConfigResistance");//得到函数句柄
  if(LoadConfigResistance == NULL){
    return -1;
    };
  LoadConfigProtOutput = (DLL_LoadConfigProtOutput) GetProcAddress(hDll,"LoadConfigProtOutput");//得到函数句柄
  if(LoadConfigProtOutput == NULL){
    return -1;
    };
  LoadConfigProtCurrent = (DLL_LoadConfigProtCurrent) GetProcAddress(hDll,"LoadConfigProtCurrent");//得到函数句柄
  if(LoadConfigProtCurrent == NULL){
    return -1;
    };
  LoadMeasureCurrent = (DLL_LoadMeasureCurrent) GetProcAddress(hDll,"LoadMeasureCurrent");//得到函数句柄
  if(LoadMeasureCurrent == NULL){
    return -1;
    };
  LoadMeasureVoltage = (DLL_LoadMeasureVoltage) GetProcAddress(hDll,"LoadMeasureVoltage");//得到函数句柄
  if(LoadMeasureVoltage == NULL){
    return -1;
    };
  LoadMeasurePower = (DLL_LoadMeasurePower) GetProcAddress(hDll,"LoadMeasurePower");//得到函数句柄
  if(LoadMeasurePower == NULL){
    return -1;
    };
  LoadClose = (DLL_LoadClose) GetProcAddress(hDll,"LoadClose");//得到函数句柄
  if(LoadClose == NULL){
    return -1;
    };
  set_Load_Debugflag = (DLL_set_Load_Debugflag) GetProcAddress(hDll,"set_Load_Debugflag");//得到函数句柄
  if(set_Load_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////电子负载 End of AutoCodes(07:34:47 15-06-2006)

//////////////////////////////////////////////////////////////////////误码分析仪 Begin of AutoCodes(20:21:12 21-11-2005)

//函数功能：初始化误码分析仪所有专用函数句柄:不带共用函数
int InitMismeterDllFunctions(HINSTANCE hDll)
{
  MismeterInit = (DLL_MismeterInit) GetProcAddress(hDll,"MismeterInit");//得到函数句柄
  if(MismeterInit == NULL){
    return -1;
    };
  MismeterReset = (DLL_MismeterReset) GetProcAddress(hDll,"MismeterReset");//得到函数句柄
  if(MismeterReset == NULL){
    return -1;
    };
  MismeterClose = (DLL_MismeterClose) GetProcAddress(hDll,"MismeterClose");//得到函数句柄
  if(MismeterClose == NULL){
    return -1;
    };
  set_Mismeter_Debugflag = (DLL_set_Mismeter_Debugflag) GetProcAddress(hDll,"set_Mismeter_Debugflag");//得到函数句柄
  if(set_Mismeter_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////误码分析仪 End of AutoCodes(20:21:12 21-11-2005)

//////////////////////////////////////////////////////////////////////调配器 Begin of AutoCodes(10:08:44 10-07-2006)

//函数功能：初始化调配器所有专用函数句柄:不带共用函数
int InitAdapterDllFunctions(HINSTANCE hDll)
{
  AdapterInit = (DLL_AdapterInit) GetProcAddress(hDll,"AdapterInit");//得到函数句柄
  if(AdapterInit == NULL){
    return -1;
    };
  AdapterReset = (DLL_AdapterReset) GetProcAddress(hDll,"AdapterReset");//得到函数句柄
  if(AdapterReset == NULL){
    return -1;
    };
  AdapterConfigMotorDisplace = (DLL_AdapterConfigMotorDisplace) GetProcAddress(hDll,"AdapterConfigMotorDisplace");//得到函数句柄
  if(AdapterConfigMotorDisplace == NULL){
    return -1;
    };
  AdapterPerformMotorSteps = (DLL_AdapterPerformMotorSteps) GetProcAddress(hDll,"AdapterPerformMotorSteps");//得到函数句柄
  if(AdapterPerformMotorSteps == NULL){
    return -1;
    };
  AdapterPerformMotorPos = (DLL_AdapterPerformMotorPos) GetProcAddress(hDll,"AdapterPerformMotorPos");//得到函数句柄
  if(AdapterPerformMotorPos == NULL){
    return -1;
    };
  AdapterPerformStopRun = (DLL_AdapterPerformStopRun) GetProcAddress(hDll,"AdapterPerformStopRun");//得到函数句柄
  if(AdapterPerformStopRun == NULL){
    return -1;
    };
  AdapterQueryMotorSteps = (DLL_AdapterQueryMotorSteps) GetProcAddress(hDll,"AdapterQueryMotorSteps");//得到函数句柄
  if(AdapterQueryMotorSteps == NULL){
    return -1;
    };
  AdapterQueryMotorPos = (DLL_AdapterQueryMotorPos) GetProcAddress(hDll,"AdapterQueryMotorPos");//得到函数句柄
  if(AdapterQueryMotorPos == NULL){
    return -1;
    };
  AdapterClose = (DLL_AdapterClose) GetProcAddress(hDll,"AdapterClose");//得到函数句柄
  if(AdapterClose == NULL){
    return -1;
    };
  set_Adapter_Debugflag = (DLL_set_Adapter_Debugflag) GetProcAddress(hDll,"set_Adapter_Debugflag");//得到函数句柄
  if(set_Adapter_Debugflag == NULL){
    return -1;
    };
  return 0;
}
//////////////////////////////////////////////////////////////////////调配器 End of AutoCodes(10:08:44 10-07-2006)

//////////////////////////////////////////////////////////////////////////////////////////End of AutoCodes


/////////////////////////////////////////////////////////////////////////////////////////////////////

//获取调配器的所有IVI测试驱动函数:带公用函数
int GetAdapterAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitAdapterDllFunctions(hDll);//初始化调配器所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}



//获取功率计的所有IVI测试驱动函数:带公用函数
int GetPowermeterAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitPowermeterDllFunctions(hDll);//初始化功率计所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取脉冲信号发生器的所有IVI测试驱动函数:带公用函数
int GetGeneratorAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitGeneratorDllFunctions(hDll);//初始化脉冲信号发生器所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取调制域分析仪的所有IVI测试驱动函数:带公用函数
int GetModulatorAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitModulatorDllFunctions(hDll);//函数功能：初始化调制域分析仪所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取频谱仪的所有IVI测试驱动函数:带公用函数
int GetSpectrumAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitSpectrumDllFunctions(hDll);//初始化数字IO所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取逻辑分析仪的所有IVI测试驱动函数:带公用函数
int GetLogicAnaAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitLogicAnaDllFunctions(hDll);//初始化逻辑分析仪所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) return -1;
  return 0;
}

//获取电子负载的所有IVI测试驱动函数:带公用函数
int GetLoadAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitLoadDllFunctions(hDll);//初始化电子负载所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) return -1;
  return 0;
}

//获取程控模块化电源的所有IVI测试驱动函数:带公用函数
int GetDCPowerAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitDCPowerDllFunctions(hDll);//初始化程控模块化电源所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) return -1;
  return 0;
}

//获取程控直流电源的所有IVI测试驱动函数:带公用函数
int GetDCModuleAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitDCModuleDllFunctions(hDll);//初始化程控直流电源所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) return -1;
  return 0;
}

//获取激励信号源1的所有IVI测试驱动函数:带公用函数
int GetRFSource1AllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitRFSource1DllFunctions(hDll);//初始化激励信号源1所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) return -1;
  return 0;
}

//获取激励信号源2的所有IVI测试驱动函数:带公用函数					 settable
int GetRFSource2AllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitRFSource2DllFunctions(hDll);//初始化激励信号源2所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) return -1;
  return 0;
}

//获取激励信号源3的所有IVI测试驱动函数:带公用函数
int GetRFSource3AllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitRFSource3DllFunctions(hDll);//初始化激励信号源3所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) return -1;
  return 0;
}


//获取示波器的所有IVI测试驱动函数:带公用函数
int GetOscillographAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitOscillographDllFunctions(hDll);//初始化示波器所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取频率计所有IVI测试驱动函数:带公用函数
int GetCymometerAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitCymometerDllFunctions(hDll);//初始化频率计所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取误码测试仪的所有IVI测试驱动函数:带公用函数
int GetMismeterAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//保存函数调用返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitMismeterDllFunctions(hDll);//初始化误码测试仪所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取数字万用表的所有IVI测试驱动函数:带公用函数
int GetMultimeterAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//保存函数调用返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) return -1;
  nReturnStatus=InitMultimeterDllFunctions(hDll);//初始化数字万用表所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) return -1;
  return 0;
}

//获取波形发生器的所有IVI测试驱动函数:带公用函数
int GetWaveformAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//保存函数调用返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitWaveformDllFunctions(hDll);//初始化波形发生器所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取标量网络分析仪的所有IVI测试驱动函数:带公用函数
int GetNetworkAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//保存函数调用返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitNetworkDllFunctions(hDll);//初始化标量网络分析仪所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}
//获取矢量网络分析仪的所有IVI测试驱动函数:带公用函数
int GetVectorAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//保存函数调用返回状态
  /*nReturnStatus=InitCommonDllFunctions(hDll);//初始化TD库中的共用函数
  if(nReturnStatus<0) 
    return -1;	 */
	 get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;

  nReturnStatus=InitVectorDllFunctions(hDll);//初始化矢量网络分析仪所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取开关网络的所有IVI测试驱动函数:带公用函数
int GetSwitchAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//保存函数调用返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitSwitchDllFunctions(hDll);//初始化开关网络所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取噪声系数分析仪的所有IVI测试驱动函数:带公用函数
int GetNoisemeterAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//保存函数调用返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitNoisemeterDllFunctions(hDll);//初始化噪声系数分析仪所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取音频分析仪的所有IVI测试驱动函数:带公用函数
int GetAudioAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//保存函数调用返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitAudioDllFunctions(hDll);//初始化音频分析仪所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取协议分析仪的所有IVI测试驱动函数:带公用函数
int GetProtocolAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//保存函数调用返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitProtocolDllFunctions(hDll);//初始化协议分析仪所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//获取状态控制器的所有IVI测试驱动函数:带公用函数
int GetStatusAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//保存函数调用返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitStatusDllFunctions(hDll);//函数功能：初始化状态控制器所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

/*
显示系统出错信息：逐渐完善，可以添加系统错误记录信息库
	nStatusCode：状态编码号，暂时不用；
	nClassCode：显示类别号；
	pMsg：需要显示的提示信息字符串。
*/
void ShowSystemErrorMsg(int nStatusCode,int nClassCode,char *pMsg)
{
  switch(nClassCode){
  	case 2:
			GenericMessagePopup ("抱歉", pMsg, "确定(__O)", NULL, NULL, 0, 0, 0, VAL_GENERIC_POPUP_BTN1,
													 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
  		break;
  	case 1:
			GenericMessagePopup ("错误", pMsg, "确定(__O)", NULL, NULL, 0, 0, 0, VAL_GENERIC_POPUP_BTN1,
													 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
  		break;
  	default:
  		GenericMessagePopup ("错误", SYS_ERROR_MSG, "确定(__O)", NULL, NULL, 0, 0, 0,
                       VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
			break;
		};
  return;
}

//取得仪器设备的程控接口命令串
void GetInstrRemoteCommandMsg(SYSTEM_SETUP systemsetup,char *pMsg)
{
  int nInterfaceType;//仪器接口所属的类别:0,GPIB;1,VXI;2,GPIB-VXI;···
  int nInterfaceNum;//当前仪器接口的编号
  char LogicalAddress[40];//当前接口地址数值

	nInterfaceType=systemsetup.nInterfaceType;
	nInterfaceNum=systemsetup.nInterfaceNum;
	strcpy(LogicalAddress,systemsetup.Address);

  switch(nInterfaceType){
    case INTERFACE_RS232:
      sprintf(pMsg,"COM::%s",LogicalAddress);
      break;
    default:
      sprintf(pMsg,"%s",LogicalAddress);
      break;
    };
  return;
}
//========================================================================= 
// 【函数功能】：调配器动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadAdapterTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitAdapterDllFunctions((*pDllModule));//初始化调配器程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：功率计动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadPowermeterTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitPowermeterDllFunctions((*pDllModule));//初始化功率计程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：噪声系数分析仪动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadNoisemeterTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitNoisemeterDllFunctions((*pDllModule));//初始化噪声系数分析仪程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}


//========================================================================= 
// 【函数功能】：波形发生器动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadWaveformTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitWaveformDllFunctions((*pDllModule));//初始化波形发生器程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：电子负载动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadLoadTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitLoadDllFunctions((*pDllModule));//初始化电子负载程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：程控直流电源动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadDCPowerTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitDCPowerDllFunctions((*pDllModule));//初始化程控直流电源程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：程控电源模块动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadDCModuleTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitDCModuleDllFunctions((*pDllModule));//初始化程控电源模块程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：频谱分析仪动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadSpectrumTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitSpectrumDllFunctions((*pDllModule));//初始化频谱分析仪程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：逻辑分析仪动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadLogicAnaTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitLogicAnaDllFunctions((*pDllModule));//初始化逻辑分析仪程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：激励信号源1动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadRFSource1TDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitRFSource1DllFunctions((*pDllModule));//初始化逻辑分析仪所有专用函数句柄:不带共用函数
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：激励信号源2动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadRFSource2TDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitRFSource2DllFunctions((*pDllModule));//初始化逻辑分析仪所有专用函数句柄:不带共用函数
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：激励信号源3动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadRFSource3TDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitRFSource3DllFunctions((*pDllModule));//初始化逻辑分析仪所有专用函数句柄:不带共用函数
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：调制域分析仪动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadModulatorTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitModulatorDllFunctions((*pDllModule));//初始化调制域分析仪程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：示波器动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadOscillographTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitOscillographDllFunctions((*pDllModule));//初始化示波器程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：频率计动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadCymometerTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitCymometerDllFunctions((*pDllModule));//初始化频率计程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：误码测试仪动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadMismeterTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitMismeterDllFunctions((*pDllModule));//初始化误码测试仪程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：数字万用表动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadMultimeterTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态

	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitMultimeterDllFunctions((*pDllModule));//初始化数字万用表程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：函数发生器动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadFunsTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	/*
	int nReturnStatus;//保存函数调用返回状态

	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	//nReturnStatus=InitFunsDllFunctions(*pDllModule);//初始化函数发生器所有专用函数句柄:不带共用函数
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};*/
	return 0;
}

//========================================================================= 
// 【函数功能】：标量网络分析仪动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadNetworkTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态

	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitNetworkDllFunctions(*pDllModule);//初始化标量网络分析仪所有专用函数句柄:不带共用函数
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}
//========================================================================= 
// 【函数功能】：矢量网络分析仪动态库装入
// 【输入参数】：
//    1，pFilename：动态库文件名称字符串指针。
//    
// 【输出参数】：
//    1，pDllModule：动态库控制句柄。
//    2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadVectorTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
  int nReturnStatus;//保存函数调用返回状态

  (*pDllModule)=LoadLibrary(pFilename);
  if((*pDllModule)==NULL){
    return -1;
    };
  nReturnStatus=InitVectorDllFunctions(*pDllModule);//初始化矢量网络分析仪所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) {
    FreeLibrary(*pDllModule);
    return -1;
    };
  return 0;
}

//========================================================================= 
// 【函数功能】：脉冲信号发生器动态库装入
// 【输入参数】：
//		1，filename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadGeneratorTDFromDllFile(char* filename,HMODULE *pDllModule) 
{
	int nReturnStatus;//保存函数调用返回状态

	(*pDllModule)=LoadLibrary(filename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitGeneratorDllFunctions(*pDllModule);//初始化脉冲信号发生器所有专用函数句柄:不带共用函数
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：开关网络动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadSwitchTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态

	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitSwitchDllFunctions((*pDllModule));//初始化开关网络程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：音频分析仪动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadAudioTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态

	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitAudioDllFunctions((*pDllModule));//初始化音频分析仪程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：状态控制器动态库装入:用完必须释放(*pDllModule)
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadStatusTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态

	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitStatusDllFunctions((*pDllModule));//函数功能：初始化状态控制器所有专用函数句柄:不带共用函数
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：协议分析仪动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadProtocolTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态

	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitProtocolDllFunctions((*pDllModule));//初始化协议分析仪程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//获取数字IO的所有IVI测试驱动函数:带公用函数
int GetDataIOAllProcess(HINSTANCE hDll)
{
  int nReturnStatus;//函数返回状态
  get_TD_infos = (DLL_get_TD_infos) GetProcAddress(hDll,"get_TD_infos");//得到函数句柄
  if(get_TD_infos == NULL) 
    return -1;
  nReturnStatus=InitDataIODllFunctions(hDll);//初始化数字IO所有专用函数句柄:不带共用函数
  if(nReturnStatus<0) 
    return -1;
  return 0;
}

//========================================================================= 
// 【函数功能】：数字IO动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadDataIOTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitDataIODllFunctions((*pDllModule));//初始化数字IO程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}

//========================================================================= 
// 【函数功能】：遥控指令发生器动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadDutCtrlTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	nReturnStatus=InitDutCtrlDllFunctions((*pDllModule));//初始化数字IO程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}
//========================================================================= 
// 【函数功能】：应用程序仪器设置状态数据长度检查
// 【输入参数】：
//		无
//		
// 【输出参数】：
//	  1，返回状态：0，成功；<0，失败。
//=========================================================================
int SelfStructAutoCheck(char *pErrMsg)
{
	int nLength;//保存字节长度
	
	nLength=sizeof(CommonSwitchStruct);
	if(nLength>=MAX_SWITCH_BYTES){
		sprintf(pErrMsg,"CommonSwitchStruct数据内容超界，您的MAX_SWITCH_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	nLength=sizeof(STRUCT_DUT_CTRL_CODE);
	if(nLength>=MAX_DUT_BYTES){
		sprintf(pErrMsg,"STRUCT_DUT_CTRL_CODE数据内容超界，您的MAX_DUT_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};

	
	nLength=sizeof(ParamVectorStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamVectorStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
		nLength=sizeof(ParamSourceStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamSourceStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	nLength=sizeof(ParamCymometerStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamCymometerStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
		nLength=sizeof(ParamPowermeterStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamPowermeterStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
		nLength=sizeof(ParamDCPowerStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamDCPowerStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
		nLength=sizeof(ParamSpectrumStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamSpectrumStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
		nLength=sizeof(ParamNetworkStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamNetworkStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	
	nLength=sizeof(ParamGeneratorStruct);
	if(nLength>=MAX_STIM_BYTES){
		sprintf(pErrMsg,"ParamGeneratorStruct数据内容超界，您的MAX_STIM_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	nLength=sizeof(ParamModulatorStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamModulatorStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	nLength=sizeof(ParamAudioStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamAudioStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	nLength=sizeof(ParamMultimeterStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamMultimeterStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	nLength=sizeof(ParamOscillographStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamOscillographStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};

	nLength=sizeof(ParamNoiseStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamNoiseStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	nLength=sizeof(ParamWaveformStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamWaveformStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	nLength=sizeof(ParamLoadStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamLoadStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	nLength=sizeof(ParamDataIOStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamDataIOStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	nLength=sizeof(ParamLogicAnaStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamLogicAnaStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	nLength=sizeof(ParamAdapterStruct);
	if(nLength>=MAX_EACHINSTR_BYTES){
		sprintf(pErrMsg,"ParamAdapterStruct数据内容超界，您的MAX_EACHINSTR_BYTES必须大于%d字节",nLength);
		ShowSystemErrorMsg(1,1,pErrMsg);
		return -1;
		};
	return 0;
}

int GetDefaultFileName(char *iniFile,char *seqfile,char *calfile, char *pErrMsg)//得到默认文件
{
	int nReturnStatus;
   // char SystemDir[BUFFER_LEN];//保存测试系统开始执行式的路径 	
    IniText iniHandle;//INI文件句柄
    char SectionName[256];//节名称	

    iniHandle = Ini_New (0);//创建INI文件句柄
    if (iniHandle==0) {
    sprintf(pErrMsg,"内存不足，无法继续处理！");
    return -1;
    }		
	
    nReturnStatus=Ini_ReadFromFile (iniHandle, iniFile);
    if(nReturnStatus != 0)  {//打开INI文件
     sprintf(pErrMsg,"打开状态信息文件[%s]失败！",iniFile); 
     Ini_Dispose (iniHandle);//释放INI文件句柄
     return -1;
     };

	 strcpy(SectionName,"系统默认文件名称");
	 nReturnStatus = Ini_GetStringIntoBuffer (iniHandle, SectionName, "测试序列文件",seqfile,256);
     if(nReturnStatus<=0)
	 {
		   sprintf(pErrMsg,"从状态信息文件[%s]中读取测试序列文件名称出错！",iniFile);  
		   Ini_Dispose (iniHandle);//释放INI文件句柄		
           return -1;
     };
	
	 nReturnStatus = Ini_GetStringIntoBuffer (iniHandle, SectionName, "系统校准文件",calfile,256);
     if(nReturnStatus<=0)
	 {
		   sprintf(pErrMsg,"从状态信息文件[%s]中读系统校准文件名称出错！",iniFile);  
		   Ini_Dispose (iniHandle);//释放INI文件句柄		
           return -1;
     };
     Ini_Dispose (iniHandle);//释放INI文件句柄		

	 return 0;
}
int SetDefaultFileName(char *iniFile,char *seqfile,char *calfile, char *pErrMsg)//设置文件
{
    int nReturnStatus;
    IniText iniHandle;//INI文件句柄
    char SectionName[256];//节名称	
    //打开文件载入状态设置
    iniHandle = Ini_New (0);//创建INI文件句柄
    if (iniHandle==0) {
     sprintf(pErrMsg,"内存不足，无法继续处理！");
     return -1;
     } 		
	 strcpy(SectionName,"系统默认文件名称");
	 nReturnStatus = Ini_PutString (iniHandle, SectionName, "测试序列文件",seqfile);
     if(nReturnStatus<0)
	 {
		   sprintf(pErrMsg,"在状态信息文件[%s]中设置测试序列文件名称出错！",iniFile);  
		   Ini_Dispose (iniHandle);//释放INI文件句柄		
           return -1;
      };
	
	  nReturnStatus = Ini_PutString (iniHandle, SectionName, "系统校准文件",calfile);
      if(nReturnStatus<0)
	  {
		   sprintf(pErrMsg,"在状态信息文件[%s]中设置系统校准文件名称出错！",iniFile);  
		   Ini_Dispose (iniHandle);//释放INI文件句柄		
           return -1;
       };
	  nReturnStatus=Ini_WriteToFile (iniHandle, iniFile);
      if(nReturnStatus != 0)  {//打开INI文件
      sprintf(pErrMsg,"打开状态信息文件[%s]失败！",iniFile); 
      Ini_Dispose (iniHandle);//释放INI文件句柄
      return -1;
      };
	  Ini_Dispose (iniHandle);//释放INI文件句柄		

	  return 0;
}
//导入动态库调用
int  LoadTDDllsBasedOnSystemSetup(SYSTEM_SETUP *g_SysSetup,int nInstrType,char *ProjectDir,char *pErrMsg)
{
  int  nReturnStatus;//保存函数调用返回状态
  char LocalFilename[512];

  sprintf (LocalFilename, "%s\\td\\%s",ProjectDir,g_SysSetup[nInstrType].TDFilename);
  switch(nInstrType)//依据设备类型进行动态库装入
  {
   case I_POWERMETER://功率计
     nReturnStatus=LoadPowermeterTDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   case I_SPECTRUM://频谱分析仪
     nReturnStatus=LoadSpectrumTDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   case I_NETWORK://标量网络分析仪
     nReturnStatus=LoadNetworkTDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   		case I_DCPOWER_1:
		case I_DCPOWER_2:  
		case I_DCPOWER_3:
		case I_DCPOWER_4: 
     nReturnStatus=LoadDCPowerTDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   case I_RFSOURCE://信号源
     nReturnStatus=LoadRFSource1TDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   case I_RFSOURCE2://信号源
     nReturnStatus=LoadRFSource2TDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   case I_VECTOR://
     nReturnStatus=LoadVectorTDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   case I_SWITCH://开关
     nReturnStatus=LoadSwitchTDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   case I_CYMOMETER://频率计
     nReturnStatus=LoadCymometerTDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   case I_CTRL_DEV://DUT开关机
     nReturnStatus=LoadDutCtrlTDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   case I_REMOTE_DEV://遥测设备
     nReturnStatus=LoadRemoteTestTDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   case I_DCMODULE://直流电源
     nReturnStatus=LoadDCModuleTDFromDllFile(LocalFilename,&(g_SysSetup[nInstrType].TDHandle));
   break;
   default://不支持该仪器
     sprintf(pErrMsg,"出现无法识别的测试驱动动态库%s！",g_SysSetup[nInstrType].TDFilename);
     ReleaseTDDllsBasedOnSystemSetup(g_SysSetup,pErrMsg);
   return -1;
    }
    if(nReturnStatus<0)
    {  
       sprintf (pErrMsg, "装入测试驱动动态库%s出现错误！",g_SysSetup[nInstrType].TDFilename);
//       ReleaseTDDllsBasedOnSystemSetup(g_SysSetup,pErrMsg);
       return -1;
    }
  return 0;
}
int  ReleaseTDDllsBasedOnSystemSetup(SYSTEM_SETUP *g_SysSetup,char *pErrMsg)
{
	int    index;//临时循环变量
	int   nReturnStatus;
	
	for(index=0; index<MAX_INSTRS_NUM; index++)
	{
		if(g_SysSetup[index].TDHandle!=NULL)//该仪器设备被设置为无效。
		{
		   nReturnStatus = FreeLibrary(g_SysSetup[index].TDHandle);
			 if(nReturnStatus==0)
			 {
				 sprintf(pErrMsg,"释放设备驱动库%s出错",g_SysSetup[index].TDFilename); 
				 return -1;
			 }
		   g_SysSetup[index].TDHandle = NULL;
		 }
	}
	return 0;
}
int InitializeOneDevice(SYSTEM_SETUP *g_SysSetup,int nNum,char *pErrMsg)
{
    int nReturnStatus;//保存函数调用返回状态

	if(nNum<0||nNum>=MAX_INSTRS_NUM)//编号出现错误
	{
	  sprintf(pErrMsg,"输入编号为%d了,正常范围应该为0～%d",nNum,MAX_INSTRS_NUM);
	  return -1;
	 }
	if (g_SysSetup[nNum].nEnabled==0)//该仪器设备被设置为无效I_DCMODULE  g_SysSetup[I_DCMODULE].nEnabled==1
	return 0;
	switch(nNum){//依据仪器类型进行初始化
		case I_SPECTRUM:
			nReturnStatus = SpectrumInit (g_SysSetup[nNum].Address, &(g_SysSetup[nNum].nHandle),g_SysSetup[nNum].nInterfaceType,pErrMsg);
			break;
		case I_POWERMETER:
			nReturnStatus = PowermeterInit (g_SysSetup[nNum].Address, &(g_SysSetup[nNum].nHandle),g_SysSetup[nNum].nInterfaceType,pErrMsg);
			break;
		case I_SWITCH:
			nReturnStatus = SwitchInit(g_SysSetup[nNum].Address, &(g_SysSetup[nNum].nHandle),g_SysSetup[nNum].nInterfaceType,pErrMsg);
		break;
		case I_VECTOR:
			nReturnStatus = VectorInit(g_SysSetup[nNum].Address, &(g_SysSetup[nNum].nHandle),g_SysSetup[nNum].nInterfaceType,pErrMsg);
			break;
		case I_RFSOURCE:
			nReturnStatus = RFSource1Init(g_SysSetup[nNum].Address, &(g_SysSetup[nNum].nHandle),g_SysSetup[nNum].nInterfaceType,pErrMsg);
			break;
		case I_CTRL_DEV:
			nReturnStatus = DutCtrlInit(g_SysSetup[nNum].Address, &(g_SysSetup[nNum].nHandle),g_SysSetup[nNum].nInterfaceType,pErrMsg);
		break;
		case I_NOISEMETER:
			nReturnStatus = NoisemeterInit(g_SysSetup[nNum].Address, &(g_SysSetup[nNum].nHandle),pErrMsg);
			break;
		case I_RFSOURCE2:
			nReturnStatus = RFSource2Init(g_SysSetup[nNum].Address, &(g_SysSetup[nNum].nHandle),pErrMsg);
			break;
		case I_CYMOMETER:
			nReturnStatus = CymometerInit(g_SysSetup[nNum].Address, &(g_SysSetup[nNum].nHandle),g_SysSetup[nNum].nInterfaceType,pErrMsg);
			break;
		case I_REMOTE_DEV:
			nReturnStatus = RemoteTestInit(g_SysSetup[nNum].Address,&(g_SysSetup[nNum].nHandle),g_SysSetup[nNum].nInterfaceType,pErrMsg);
			break;
		case I_NETWORK:
			nReturnStatus = ScaNetworkInit(g_SysSetup[nNum].Address,&(g_SysSetup[nNum].nHandle),pErrMsg);
			break;
		case I_DCPOWER_1:
		case I_DCPOWER_2:  
		case I_DCPOWER_3:
		case I_DCPOWER_4:  
			nReturnStatus = DCModuleInit(g_SysSetup[nNum].Address, &(g_SysSetup[nNum].nHandle),g_SysSetup[nNum].nInterfaceType,pErrMsg);
		break;
		case I_DCMODULE:
			nReturnStatus = OpenInspect(g_SysSetup[nNum].Address,&(g_SysSetup[nNum].nHandle),g_SysSetup[nNum].nInterfaceType,g_SysSetup[nNum].nInterfaceType,atoi(g_SysSetup[nNum].Address),pErrMsg);
		break;
		default://有错误时，不做模拟处理
			return -1;
		};
	if(nReturnStatus!=0)
		g_SysSetup[nNum].nHandle = 0;
	
	return nReturnStatus;
} 
int CloseOneDevice(SYSTEM_SETUP *g_SysSetup,int nNum,char *pErrMsg)
{
    int nReturnStatus;//保存函数调用返回状态

	if(nNum<0||nNum>=MAX_INSTRS_NUM)//编号出现错误
	{
	  sprintf(pErrMsg,"输入编号为%d了,正常范围应该为0～%d",nNum,MAX_INSTRS_NUM);
	  return -1;
	 }
	if (g_SysSetup[nNum].nEnabled==0)//该仪器设备被设置为无效I_DCMODULE  g_SysSetup[I_DCMODULE].nEnabled==1
	return 0;
	switch(nNum){//依据仪器类型进行初始化
		case I_SPECTRUM:
			nReturnStatus = SpectrumClose(g_SysSetup[nNum].nHandle,pErrMsg);
			break;
		case I_POWERMETER:
			nReturnStatus = PowermeterClose (g_SysSetup[nNum].nHandle,pErrMsg);
			break;
		case I_SWITCH:
			nReturnStatus = SwitchClose(g_SysSetup[nNum].nHandle,pErrMsg);
		break;
		case I_VECTOR:
			nReturnStatus = VectorClose(g_SysSetup[nNum].nHandle,pErrMsg);
			break;
		case I_RFSOURCE:
			nReturnStatus = RFSource1Close(g_SysSetup[nNum].nHandle,pErrMsg);
			break;
		case I_NOISEMETER:
			nReturnStatus = NoisemeterClose(g_SysSetup[nNum].nHandle,pErrMsg);
			break;
		case I_RFSOURCE2:
			nReturnStatus = RFSource2Close(g_SysSetup[nNum].nHandle,pErrMsg);
			break;
		case I_CTRL_DEV:
			nReturnStatus = DutCtrlClose(g_SysSetup[nNum].nHandle,pErrMsg);
			break;
		case I_CYMOMETER:
			nReturnStatus = CymometerClose(g_SysSetup[nNum].nHandle,pErrMsg);
			break;
		case I_REMOTE_DEV:
			nReturnStatus = RemoteTestClose(g_SysSetup[nNum].nHandle,pErrMsg);
		break;
		case I_NETWORK:
			nReturnStatus = ScaNetworkClose(g_SysSetup[nNum].nHandle,pErrMsg);
			break;
		case I_DCMODULE:
			nReturnStatus = CloseInspect(g_SysSetup[nNum].nHandle,g_SysSetup[nNum].nInterfaceType,g_SysSetup[nNum].nInterfaceType,atoi(g_SysSetup[nNum].Address),pErrMsg); 
        break;
		case I_DCPOWER_1:
		case I_DCPOWER_2:  
		case I_DCPOWER_3:
		case I_DCPOWER_4: 
			nReturnStatus = DCModuleClose(g_SysSetup[nNum].nHandle,pErrMsg);
		break;
		default://有错误时，不做模拟处理
			return -1;
		};
	if(nReturnStatus!=0)
		g_SysSetup[nNum].nHandle = 0;
	
	return nReturnStatus;
} 

 //========================================================================= 
// 【函数功能】：DUT遥测电压动态库装入
// 【输入参数】：
//		1，pFilename：动态库文件名称字符串指针。
//		
// 【输出参数】：
//	  1，pDllModule：动态库控制句柄。
//	  2，返回状态：0，成功；<0，失败。
//=========================================================================
int LoadRemoteTestTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		return -1;
		};
	
  RemoteTestInit = (DLL_RemoteTestInit) GetProcAddress(*pDllModule,"RemoteTestInit");//得到函数句柄
  if(RemoteTestInit == NULL){
    return -1;
    };
    RemoteTestReset = (DLL_RemoteTestReset) GetProcAddress(*pDllModule,"RemoteTestReset");//得到函数句柄
  if(RemoteTestReset == NULL){
    return -1;
    };
    RemoteTestQueryVolt = (DLL_RemoteTestQueryVolt) GetProcAddress(*pDllModule,"RemoteTestQueryVolt");//得到函数句柄
  if(RemoteTestQueryVolt == NULL){
    return -1;
    };
    RemoteTestClose = (DLL_RemoteTestClose) GetProcAddress(*pDllModule,"RemoteTestClose");//得到函数句柄
  if(RemoteTestClose == NULL){
    return -1;
    };
    set_RemoteTest_Debugflag = (DLL_set_RemoteTest_Debugflag) GetProcAddress(*pDllModule,"set_RemoteTest_Debugflag");//得到函数句柄
  if(set_RemoteTest_Debugflag == NULL){
    return -1;
  }
	return 0;
}
//绑定数据段
int DBBindColsToData(int hStateCmd,TABLEFIN FinRecord)
{
	/*int nDBReturnStatus;
	int nReturnStatus;
	int i;
  nReturnStatus=DBBindColChar(hStateCmd, 7,MAX_TIME_STR_LENGTH ,OneFinRecord.TestName, &nDBReturnStatus,"");//试验名称
    if(nReturnStatus < 0){
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
     }; 
   nReturnStatus=DBBindColChar(hStateCmd, 11,MAX_TIME_STR_LENGTH ,OneFinRecord.xunhuanjieduan, &nDBReturnStatus,"");//试验名称
    if(nReturnStatus < 0){
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
     }; 
   nReturnStatus=DBBindColChar(hStateCmd, 16,TABLE_CH_NAME_MAXLEN ,OneFinRecord.nPlanName, &nDBReturnStatus,"");//试验名称
    if(nReturnStatus < 0){
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
     }; 
   nReturnStatus=DBBindColChar(hStateCmd, 17,MAX_PARAM_LENGTH ,OneFinRecord.ParamName, &nDBReturnStatus,"");//试验名称
    if(nReturnStatus < 0){
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
     }; 

   nReturnStatus=DBBindColDouble(hStateCmd, 18, &OneFinRecord.dTemp, &nDBReturnStatus);//合格状态
    if(nReturnStatus < 0)
	{
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
    }; 	 	 
   nReturnStatus=DBBindColChar(hStateCmd, 22,MAX_TIME_STR_LENGTH ,OneFinRecord.TimeStr, &nDBReturnStatus,"");//采集数据 
    if(nReturnStatus < 0){
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
     }; 
   nReturnStatus=DBBindColInt(hStateCmd, 24, &OneFinRecord.nResultPoints, &nDBReturnStatus);//合格状态
    if(nReturnStatus < 0){
    ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
    return -1;
    };   	 
   nReturnStatus=DBBindColInt(hStateCmd, 25, &OneFinRecord.nSweepPoints, &nDBReturnStatus);//合格状态
    if(nReturnStatus < 0){
    ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
    return -1;
    };   	 
   nReturnStatus=DBBindColChar(hStateCmd, 26,TABLE_CH_NAME_MAXLEN ,OneFinRecord.channelName, &nDBReturnStatus,"");//采集数据 
    if(nReturnStatus < 0){
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
     }; 
    nReturnStatus=DBBindColInt(hStateCmd, 27, &OneFinRecord.nCheckState, &nDBReturnStatus);//合格状态
    if(nReturnStatus < 0){
    ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
    return -1;
    };   
	nReturnStatus=DBBindColChar(hStateCmd, 28,TABLE_CH_NAME_MAXLEN ,OneFinRecord.TestDllName, &nDBReturnStatus,"");//采集数据 
    if(nReturnStatus < 0){
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
     }; 
	for(i=0;i<20;i++)
    {
    nReturnStatus=DBBindColDouble(hStateCmd, 29+i, &OneFinRecord.dResultYData[i], &nDBReturnStatus);//合格状态
    if(nReturnStatus < 0)
	{
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
    }; 	   
    }
    for(i=0;i<20;i++)
    {
    nReturnStatus=DBBindColDouble(hStateCmd, 49+i, &OneFinRecord.dThoseData[i], &nDBReturnStatus);//合格状态
    if(nReturnStatus < 0)
	{
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
    }; 	   
    }
    for(i=0;i<20;i++)														 
    {
    nReturnStatus=DBBindColChar(hStateCmd, 69+i*2,MAX_TIME_STR_LENGTH ,OneFinRecord.RemoteName[i].name, &nDBReturnStatus,"");//采集数据 
    if(nReturnStatus < 0){
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
     }; 	
    nReturnStatus=DBBindColChar(hStateCmd, 70+i*2,MAX_TIME_STR_LENGTH ,OneFinRecord.RemoteName[i].Dataname, &nDBReturnStatus,"");//采集数据 
    if(nReturnStatus < 0){
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
     }; 	  
    }
	for(i=0;i<20;i++)
    {
    nReturnStatus=DBBindColDouble(hStateCmd, 109+i, &OneFinRecord.dInstrData[i], &nDBReturnStatus);//合格状态
    if(nReturnStatus < 0)
	{
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
    }; 	   
    }
    for(i=0;i<1601;i++)
    {
    nReturnStatus=DBBindColDouble(hStateCmd, 129+i, &OneFinRecord.dYValue[i], &nDBReturnStatus);//合格状态
    if(nReturnStatus < 0)
	{
     ReleaseSqlAndConnect(hStateCmd,hDaqDBC);//使SQL语句无效
     return -1;
    }; 	   
    } */
	return 0;
}
//得到数组中最小值和最大值
void GetMinandMaxOfArrage(double dArrage[],int nNum,double *pMinVal,double *pMaxVal)
{
	double dMin,dMax;
	int i;
	
	dMax = dArrage[0];
    dMin = dArrage[0];
    for(i=0;i<nNum;i++)
    {
	 if(dMax < dArrage[i])
        dMax = dArrage[i];
	 if(dMin > dArrage[i])
        dMin = dArrage[i];
    }
	*pMinVal=dMin;
	*pMaxVal=dMax;
	return;
}
int GetCalData(char *InstrType,char *ChannelValue,double dFreq,double *dCalData,char *pErrMsg)
{
	int nInstrIndex;
	int nChannelIndex;
	int i;
	
	nInstrIndex = -1;
	nChannelIndex = -1;
	
    for(i=0;i<CalData.nInstrPortNum;i++)
	{
	 if(strcmp(CalData.CalByOneInstrPort[i].nInstrType,InstrType)==0)
	 {
	   nInstrIndex = i;
	   break;
	  }
	 }
	 if(nInstrIndex<0) 
	 {
		 sprintf(pErrMsg,"通道非有效校准通道：仪器端口（%s）无效",InstrType);   //仪器端口
		 return -1;
	 }
	 for(i=0;i<CalData.CalByOneInstrPort[nInstrIndex].nCalChannelNum;i++)
	 {
	   if(strcmp(CalData.CalByOneInstrPort[nInstrIndex].chans[i].nDutPortType,ChannelValue)==0)
	   {
		 nChannelIndex = i;
		 break;
		}
	  }
	 if(nChannelIndex<0)  
	 {
		 sprintf(pErrMsg,"通道非有效校准通道：UUT端口（%s）无效",ChannelValue);
		 return -1;
	 }
	 if(CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].bSelChan !=1)
	 {
		 sprintf(pErrMsg,"通道(%s--%s)未校准",CalData.CalByOneInstrPort[nInstrIndex].InstrName,CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].nDutPortName);
		 return -1;
	 }	 
	 if(CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].nCalPoints<0)
		*dCalData = 0; 
	 
	 if(dFreq< CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].calFreqData[0]-1)
	 {
		 sprintf(pErrMsg,"通道(%s--%s)测试频率低于校准频率",CalData.CalByOneInstrPort[nInstrIndex].InstrName,CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].nDutPortName);       
		 return -1;
	 }	
	 for(i=0;i<CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].nCalPoints;i++)
	 {
	     if(dFreq<=CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].calFreqData[i]) 
		 {
		  if(i>0)	 
		     *dCalData =CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].calData[i-1]+(CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].calData[i]-CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].calData[i-1])*((dFreq-CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].calFreqData[i-1])/(CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].calFreqData[i]-CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].calFreqData[i-1]));   	 
		  else
			 *dCalData =CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].calData[i]; 
		  return 0;
		 }
	  }	
	  if(i==CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].nCalPoints)
	  {
		 sprintf(pErrMsg,"通道(%s--%s)测试频率高于校准频率",CalData.CalByOneInstrPort[nInstrIndex].InstrName,CalData.CalByOneInstrPort[nInstrIndex].chans[nChannelIndex].nDutPortName);       
		 return -1;
	 }		  
    return 0;
}
//========================================================================= 
// 【函数功能】：从特定文件中装入功率计到被测件间通道的插损信息
// 【输入参数】：
//		1，filename：插损数据文件名称；
//		
// 【输出参数】：
//	  1，pErrMsg：如果出现错误，保存错误提示信息；
//	  2，返回状态：0，成功；<0，失败；
//=========================================================================
int   TP_LoadCalDataFromFileName(char *filename,char* pErrMsg)
{
  int nReturnStatus;//保存函数调用返回状态
  FILE *fp;
  char tempbuf[CAL_VER_LEN];
  char FileHeader[CAL_VER_LEN];//文件头数据 

	fp = fopen(filename, "rb");
	if(fp==NULL)
	{
	   sprintf(pErrMsg,"打开校准数据文件%s出错。",filename);
	   return -1;
	}
	nReturnStatus = fread(tempbuf, sizeof(char), CAL_VER_LEN, fp);
	if(nReturnStatus!=CAL_VER_LEN)
	{
	   sprintf(pErrMsg,"读取校准文件%s版本号出错。",filename);
		 fclose(fp);  
	   return -1;
	}
	strcpy(FileHeader, CAL_VER_ID);
	if(strcmp(tempbuf,FileHeader))
		{
			sprintf(pErrMsg,"文件%s版本号不正确！",filename); 
			fclose (fp);
			return -1;
		   
		}

	nReturnStatus = fread(&g_tempCalData, sizeof(CORRECTDATA), 1, fp);
	if(nReturnStatus!=1)
	{
	   sprintf(pErrMsg,"读取校准文件%s数据出错。",filename);
		 fclose(fp);  
	   return -1;
	}
		
	fclose(fp);
    memcpy (&CalData,&g_tempCalData , sizeof(CORRECTDATA));// g_pCalData = &g_tempCalData;
	return 0;
}
int LoadDllsAndInitInstrs(int nInstrsNum,int *InstrIndex,char *pDllDir,char *pErrMsg)
{
	int i;
	int nReturnStatus;
	for(i=0; i<nInstrsNum; i++)
	{
	//导入测试仪器所需动态库
		nReturnStatus = LoadTDDllsBasedOnSystemSetup(pSystemSetup,InstrIndex[i],pDllDir,pErrMsg);
		if(nReturnStatus<0) return -1;
	}
	for(i=0; i<nInstrsNum; i++)
	{
	    //初始化仪器句柄
		nReturnStatus = InitializeOneDevice(pSystemSetup,InstrIndex[i],pErrMsg);  
		if(nReturnStatus<0) return -1; 
	}		

	return 0;
}
void CloseInstrsAndFreeTDLibrary(int nInstrNum,int *InstrIndex,char *pErrMsg)
{
	int i;
	int nReturnStatus;
	for(i=0;i<nInstrNum;i++)
	{
	  nReturnStatus = CloseOneDevice(pSystemSetup,InstrIndex[i],pErrMsg);
	  if(nReturnStatus<0) return;	
	}
	for(i=0;i<nInstrNum;i++)
	{
	  if(pSystemSetup[InstrIndex[i]].TDHandle!=NULL)//该仪器设备被设置为无效。
	  {
	   nReturnStatus = FreeLibrary(pSystemSetup[InstrIndex[i]].TDHandle);
	   if(nReturnStatus==0)
	   {
	    sprintf(pErrMsg,"释放设备驱动库%s出错",pSystemSetup[InstrIndex[i]].TDFilename); 
	    return;
  	    }
	   pSystemSetup[InstrIndex[i]].TDHandle = NULL;
	  }	
	}
	return;
}

void GetColoumnCheckName(char *Coloumnname,int nState)
{
	switch(nState)
	{
		case 0:
			strcpy(Coloumnname,"×"); 
		break;
		case 1:
			strcpy(Coloumnname,"√"); 
		break;	
		default:
			strcpy(Coloumnname,"N/A");
		break;
	}
	return;
}

/*----------------------------------------------------------------------------*/
/* 源程序代码结束                                                             */
/*----------------------------------------------------------------------------*/
