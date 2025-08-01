#include <windows.h>//Master include file for Windows applications.
#include "cvi_db.h"
#include <formatio.h>
#include "easytab.h"//TAB驱动头文件
#include <utility.h>//LabWindows/CVI Utility Library
#include <visa.h>//VISA Library 3.0 specification
#include <cvirte.h>//CVI Run-Time Engine DLL
#include <userint.h>//LabWindows/CVI User Interface Library
#include <visatype.h>//Fundamental VISA data types and macro definitions
#include "seqdef.h" 
#include <odbcinst.h>//Prototypes for ODBCCP32.DLL 

extern char ExecuteBeginDir[MAX_PATHNAME_LEN];//保存测试系统开始执行时的路径

int LoadTDMTDFromDllFile(char* pFilename,HMODULE *pDllModule);
int InitTDMFunctions(HINSTANCE hDll);
int GetStringfrombuf(char *buf1,char *buf2,char *buf3);
typedef int (*DLL_ConfigInfo)(char *pSeqName,char *ProjectDir,char *ATEequipno);
DLL_ConfigInfo  ConfigInfo;
typedef int (*DLL_SendPlanInfoToTDM)(char *pErrMsg);
DLL_SendPlanInfoToTDM  SendPlanInfoToTDM;
typedef int (*DLL_SendDataToTDM)(char *DataMessage,int flag,char *pErrMsg);  //
DLL_SendDataToTDM  SendDataToTDM;
typedef int (*DLL_ClearWhenPowerOff)(char *pErrMsg);
DLL_ClearWhenPowerOff  ClearWhenPowerOff;
typedef int (*DLL_UpDataWhenPowerOff)(char *pErrMsg);
DLL_UpDataWhenPowerOff  UpDataWhenPowerOff;
typedef int (*DLL_TDMcontrlATEtype)(int *nType,char *pErrMsg);
DLL_TDMcontrlATEtype  TDMcontrlATEtype;
typedef int (*DLL_GetTestInfoFromTDM)(char *DataMessage,int flag,char *InstrInfoMsg);
DLL_GetTestInfoFromTDM  GetTestInfoFromTDM;
typedef int (*DLL_InitTDMConfig)(void);
DLL_InitTDMConfig  InitTDMConfig;
typedef int (*DLL_FreeTDM)(void); 
DLL_FreeTDM  FreeTDM;

HINSTANCE TDMDLLHandle;//测试程序控制句柄
void SendInfoToTDM(void);

void SendInfoToTDM(void)
{
	char TDMdllDirName[512];
	int  nReturnStatus;
	char buf[512];
	sprintf(TDMdllDirName,"%s\\SendMesgToTDM.dll",ExecuteBeginDir);
	nReturnStatus=LoadTDMTDFromDllFile(TDMdllDirName,&TDMDLLHandle);
	if(nReturnStatus<0)
    {
	 MessagePopup("","导入向TDM传输数据动态库出错！"); 
	 return;
    }
	InitTDMConfig();
	nReturnStatus =UpDataWhenPowerOff(buf);
	if(nReturnStatus<0)
	{
	   MessagePopup("",buf); 
	   return;	  
	}
	FreeTDM();
	FreeLibrary(TDMDLLHandle); 
	return;
}
//导入测试参数所需的动态库
int LoadTDMTDFromDllFile(char* pFilename,HMODULE *pDllModule)
{
	int nReturnStatus;//保存函数调用返回状态
	(*pDllModule)=LoadLibrary(pFilename);
	if((*pDllModule)==NULL){
		MessagePopup ("", "导入动态库出错");
		return -1;
		};
	nReturnStatus=InitTDMFunctions((*pDllModule));//初始化功率计程控所需的函数句柄
	if(nReturnStatus<0) {
		FreeLibrary(*pDllModule);
		return -1;
		};
	return 0;
}
//函数功能：初始化测试参数所有专用函数句柄:不带共用函数
int InitTDMFunctions(HINSTANCE hDll)
{
  ConfigInfo = (DLL_ConfigInfo) GetProcAddress(hDll,"ConfigInfo");//得到函数句柄
  if(ConfigInfo == NULL){
	MessagePopup ("", "配置信息出错");
    return -1;
    };
  SendPlanInfoToTDM = (DLL_SendPlanInfoToTDM) GetProcAddress(hDll,"SendPlanInfoToTDM");//得到函数句柄
  if(SendPlanInfoToTDM == NULL){
	MessagePopup ("", "测试计划出错"); 
    return -1;
    };
  SendDataToTDM = (DLL_SendDataToTDM) GetProcAddress(hDll,"SendDataToTDM");//得到函数句柄
  if(SendDataToTDM == NULL){
	MessagePopup ("", "测试数据出错");
    return -1;
    };
  	
  ClearWhenPowerOff = (DLL_ClearWhenPowerOff) GetProcAddress(hDll,"ClearWhenPowerOff");//得到函数句柄
  if(ClearWhenPowerOff == NULL){
	MessagePopup ("", "断电清理出错"); 
    return -1;
    };
	
   UpDataWhenPowerOff = (DLL_UpDataWhenPowerOff) GetProcAddress(hDll,"UpDataWhenPowerOff");//得到函数句柄
   if(UpDataWhenPowerOff == NULL){
	MessagePopup ("", "断电续传出错"); 
    return -1;
    };
	
   TDMcontrlATEtype = (DLL_TDMcontrlATEtype) GetProcAddress(hDll,"TDMcontrlATEtype");//得到函数句柄
   if(TDMcontrlATEtype == NULL){
	 MessagePopup ("", "状态控制出错");
    return -1;
    };
	GetTestInfoFromTDM = (DLL_GetTestInfoFromTDM) GetProcAddress(hDll,"GetTestInfoFromTDM");//得到函数句柄
   if(GetTestInfoFromTDM == NULL){
	 MessagePopup ("", "仪器信息获取");
    return -1;
    };
	
	InitTDMConfig = (DLL_InitTDMConfig) GetProcAddress(hDll,"InitTDMConfig");//得到函数句柄
   if(InitTDMConfig == NULL){
	 MessagePopup ("", "TDM初始化仪器信息出错");
    return -1;
    };
	FreeTDM = (DLL_FreeTDM) GetProcAddress(hDll,"FreeTDM");//得到函数句柄
   if(FreeTDM == NULL){
	 MessagePopup ("", "TDM初始化仪器信息出错");
    return -1;
    };
  return 0;
}
