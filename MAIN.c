#include "MAIN.h"

/*
〖软件名称〗：ATE软件平台
〖模块名称〗：操作平台软件
〖功能说明〗：
		操作平台作为一个图形化人机交互的界面，主要完成对系统搭建、序列生成、系统校准、自动检测与
		分析处理等功能模块的调用，确保同时只能有一个功能模块被调用。同时，还完成测试系统软件的子
		系统软件管理、用户权限管理及操作平台初始化与操作平台退出功能
〖输入信息〗：
    1，模块状态信息文件（main.ini）：用来保存模块的状态信息，包括控制选项信息及子系统管理信息等。
    2，用户权限信息文件（users.ini）：用来保存用户权限信息。
    3，人机交互界面文件（main.uir）：保存人机交互界面信息。
    4，可执行文件（*.exe）：需要调用的各个功能模块软件，包括系统搭建软件、序列生成软件、系统校准软件、自动检测软件与分析处理软件。
    5，UUT信息数据库（uuts.mdb）：保存所有UUT相关信息。
    6，仪器设备库文件（instr.ini）：仪器设备库信息，用来保存系统的仪器设备库信息。
〖输出信息〗：
	 	1，登录注销记录文件（inout.log）：用来保存用户登录注销的历史信息。
    2，用户权限信息文件（users.ini）：用来保存用户权限信息。
    3，模块状态信息文件（main.ini）：用来保存模块的状态信息，包括控制选项信息及子系统管理信息等。
    4，用户计量信息文件（metricinfos.ini）：用来保存当前用户的计量统计信息，包括部队名称、装备编号、UUT名称、UUT序列号等。
    
〖开发人员〗：赵秀才
〖代码审查〗：
〖版权说明〗：版权所有 拷贝必纠
〖版 本 号〗：V1.0.0.0
〖开发历史〗：
    2001.10.23  赵秀才
    	完成操作平台的框架结构。
    2005.01.19  赵秀才
    	添加了口令用户管理安全限制。
    2005.07.01  赵秀才
      处理注册表中自动运行功能。
    2005.12.24  赵秀才
      解决自动运行时，当前路径有可能不是系统执行所需要的情况的问题。进行了强制路径限制
    2006.04.13  赵秀才
      添加了UUT信息控制与计量信息处理，并完善了操作员向导。
    2006.05.19  赵秀才
      添加了自检测功能，可在开机、操作员向导与平台维护窗口中执行。
      添加了UUT识别功能，在测试程序维护与测试任务执行前执行。
		2008.057.10  赵秀才
      对主操作界面动画显示进行了屏蔽。
	  1024*768
	  1280*1024
〖其他说明〗：
		无
*/

/*----------------------------------------------------------------------------*/
/* 包含头文件                                                                 */
/*----------------------------------------------------------------------------*/
#include <windows.h>//Master include file for Windows applications
#include <odbcinst.h>//Prototypes for ODBCCP32.DLL
#include <stdio.h>//Include file for ANSI Standard C support of I/O operations on files and streams.
#include <stdlib.h>//Include file for ANSI Standard C library of functions and macros of general purpose utility.
#include <tcpsupp.h>//Include file for TCP/IP protocol support library
#include "sql.h"//the the main include for ODBC Core functions
#include "cvi_db.h"//CVI odbc database
#include "winsock.h"//version 1.1 of the Windows Sockets specification
#include "toolbar.h"
//#include <rs232.h>
#include <ansi_c.h>//ANSI Standard C Library
#include <visa.h>//VISA Library 3.0 specification
#include <cvirte.h>//CVI Run-Time Engine DLL
#include <userint.h>//LabWindows/CVI User Interface Library
#include <utility.h>//LabWindows/CVI Utility Library
#include <formatio.h>//LabWindows formatted I/O library
#include "pwctrl.h"//implements password control
#include "toolbox.h"//provides commonly useful functions
#include <winspool.h>//Header file for Print APIs
#include "main.h"//人机界面头文件
#include "common\\common.icd"//公用的接口控制文档
#include "splash.icd"//版本信息交换文件

/*----------------------------------------------------------------------------*/
/* 宏定义声明                                                                 */
/*----------------------------------------------------------------------------*/
#define EXECUTEMESSAGE "非专业操作人员，不允许进行其他操作！\n如果阁下对此软件感兴趣，请与指定操作人员联系，谢谢！"
#define PATHINITFILENAME "system\\path.ini"//保存当前配置文件名
#define MAININITFILENAME "system\\main.ini"//保存当前配置文件名
#define ONLINEHELPFILE "help\\help.chm"//帮助命令字符串
#define MAX_BUF_CHARS 1024//最大的缓冲区的数据个数
#define MAINUIRFILENAME "main.uir"//用户主界面文件
//#define WIZARD_EDIT_FRAME_COLOR 0x33F933//向导的编辑边框颜色add20070910
//#define WIZARD_EDIT_BG_COLOR 0x66CC66//向导的编辑背景颜色add20070910
#define WIZARD_BG_COLOR VAL_WHITE//向导的背景颜色

#define TIMESEQINIFILENAME "timeseq.ini"//配置文件名称
#define MAX_MSG_NUM	255//信息字符串长度
#define MAX_IP_CHARS 30//最大的IP的数据个数
#define MAX_SERVER_BUF_CHARS 1024//最大的缓冲区的数据个数
#define PACKET_BYTES_NUM (MAX_SERVER_BUF_CHARS-80)//数据报的字节数目
#define VAL_SHIFT_CTRL_Z_VKEY 327770l//热键键值
#define VAL_CTRL_E_VKEY 262213l//热键键值Ctrl+E
#define DEFAULTREMOTEIP "127.0.0.1"//远端缺省IP
#define DEFAULTLOCALIP "127.0.0.1"//本地缺省IP
#define SYSVERSION "标准版"//版本标示
#define DEFAULTITEMSSETFILENAME "system\\instr.ini"//缺省的仪器设备库文件名称

//数据采集线程处理图标
//#define IMAGE_STATUS_SUCCEED  "icons\\32succeed.ico"//32×32add20070910
//#define IMAGE_STATUS_FAIL     "icons\\32failed.ico"//32×32add20070910
//#define IMAGE_STATUS_BLANK    "icons\\32blank.ico"//32×32add20070910
//#define IMAGE_STATUS_RUNNING  "icons\\32daq.ico"//32×32add20070910
//#define IMAGE_STATUS_USERSTOP "icons\\32userstop.ico"//32×32add20070910

#define EXEC_NONE	0//没有执行任何功能
#define EXEC_SENDCOMMAND 1//执行发送命令
#define EXEC_AUTOCHECK 2//执行自动检测
#define EXEC_SHUTDOWN 3//自动关机
#define EXEC_IDLE 4//空闲

#define STATUS_MESSAGE 33//服务器返回消息时的状态码


#define TS_RESOURCE      "测试资源管理..."          
#define TS_SEQ           "测试程序维护..."          
#define TS_MEAS          "测试任务执行..."          
#define TS_CAL           "测试系统校准..."          
#define TS_DATA          "数据分析处理..."  

#define ICON_SYSTEMMAKE        "icons\\SYSTEMMAKE.ico"  
#define ICON_CAL        "icons\\CAL.ico"  
#define ICON_SEQ        "icons\\SEQ.ico"  
#define ICON_MEAS        "icons\\meas.ico"  
#define ICON_DATA        "icons\\DATA.ico"  



#define CTRL_COMMAND 1//控制命令定义:注册数据包，格式:指令+证书信息
#define CTRL_MESSAGE 2//控制命令定义:消息数据包，格式:指令+消息字符串
#define CTRL_DATASTATUS 3//控制命令定义:状态数据包，格式:指令+消息控制变量
SYSTEM_SETUP pSystemSetup[MAX_INSTRS_NUM]; 
typedef struct{
  unsigned char command;//命令类型指示
  unsigned char msg[PACKET_BYTES_NUM-1];//命令内容
  }PACKET;//通信过程中使用的数据格式

typedef enum {
	E_AUTOMATIC=0,//自动测试方式
	E_MANUAL,//手动测试方式
	E_ALONE,//仪器独立使用方式
	E_TIME,//时间表执行方式
	}EXECUTEMODE;//执行模式

typedef enum {
	DIAG_ONLINE=0,//在线诊断
	DIAG_OFFLINE//离线诊断
	}DIAGMODE;//诊断模式

/*----------------------------------------------------------------------------*/
/* 内部变量声明                                                               */
/*----------------------------------------------------------------------------*/
int g_hSuccessfulBmp;//完成图标指针
int g_hFailedBmp;//错误图标指针
int g_hBlankBmp;//开始空白图标指针
int g_hRunningBmp;//数据采集进行图标指针
int g_hUserstopBmp;//用户强制停止数据采集图标指针
int g_hItemEnabled;//有效的图标指针
int g_hItemDisabled;//无效的图标指针

int nTimeSeqPanelHandle;//客户机窗口句柄
int nHistoryPopupMenuHandle;//控件TEXTBOX HISTORY弹出菜单指针

char HistoryFilename[MAX_PATHNAME_LEN]="client.his";//保存历史纪录文件名
char SplashUirFilename[MAX_PATHNAME_LEN];//保存当前软部件关于UIR的文件名称

SOCKET sSocket;//Socket句柄
PACKET ReceivePacketData;//接收数据包
PACKET SendPacketData;//发送数据包

ToolbarType ToolbarHandle;//工具栏指针    

//char ExecuteBeginDir[MAX_PATHNAME_LEN];//保存系统路径add20080708

int nRemotePortNum=5050;//服务器端口号
int nLocalPortNum=5151;//本地端口号
char RemoteHostIP[MAX_IP_CHARS]=DEFAULTREMOTEIP;//服务器主机地址
char LocalHostIP[MAX_IP_CHARS]=DEFAULTLOCALIP;//本地主机地址

//控制选项变量
int nDispMsgOrnot=0;//是否显示提示信息
int nShutdownConfirm=1;//自动关机确认开关
int nShowActionOn = 1;//是否显示系统历史记录内容开关
double dDelayValue=1.7;//增加延时以降低CPU使用率

int ThreadExecuteCommandsFunctionID;//后台线程ID
int nExecuteCommandsRunning=0;//指示线程状态
int nExecuteThreadStopOrnot=1;//指示已经执行的线程处理是否停止了，0:未停止;1,已停止
#define MAX_COMMAND_LENGTH 255//最大的命令字符串长度
typedef struct{
  int nIndex;//索引数值
  char Command[MAX_COMMAND_LENGTH];//命令信息
  char Comment[MAX_COMMAND_LENGTH];//备注信息
  }TIME_CMD_ITEM;//时间序列项的数据结构
TIME_CMD_ITEM *pTimeSeq;//时间序列指针
int nTimeSeqNum;//时间序列的项数

int nDaqBeginHours, nDaqBeginMinutes, nDaqBeginSeconds;
int nDaqBeginYear, nDaqBeginMonth, nDaqBeginDays;//数据采集使用系统时间变量
int nDaqStopHours, nDaqStopMinutes, nDaqStopSeconds;
int nDaqStopYear, nDaqStopMonth, nDaqStopDays;//数据采集使用系统时间变量

////////////////////////////////////////////////////////////////////////////////
int nMainPanelHandle;//主窗口控制句柄
int nSysCheckPanelHandle;//自检验窗口句柄
char SystemMsg[MAX_BUF_CHARS];//系统处理临时缓冲区
char TempOutputBuf[MAX_BUF_CHARS];//输出缓冲区
char ThreadBuf[MAX_BUF_CHARS];//系统信息临时缓冲区，在线程中使用
char ExecuteBeginDir[MAX_PATHNAME_LEN];//保存测试系统开始执行时的路径
char ExecuteFilename[MAX_PATHNAME_LEN];//保存测试系统执行的文件名称
char MainUirFilename[MAX_PATHNAME_LEN];//保存当前主UIR文件名称
char MainExecutePath[MAX_PATHNAME_LEN];//程序开始绝对路径
char pATSCode[ATSCODE_MAXLEN];	 //系统编号

typedef enum {
	MODEAUTOMEAS,MODESEQEDIT,MODESYSMAKE,MODECAL,MODEQUIT,MODEDATA,MODEDEBUG,MODESELFTEST,MODENONE
	}SYSTEMMODE;//处理系统运行功能
SYSTEMMODE SystemMode;//处理系统操作平台运行功能
int nExecuteOnoff=1;//是否允许执行其他功能，目前初始值为1（允许）

int nShutDownOnoff=0;//退出后是否强制关机
int nBitStartOnoff=0;//运行后是否进行自检测
int nCheckStartOnoff=0;//运行后身份核查方式
int nUUTIndex=1;//用户选择的UUT编号.一定要保证缺省编号有效
int hUUTsDBC=0;//连接到UUT数据源

UUTINFO CurrentUUT;//记录当前UUT的信息
METRICINFOS MetricInfos;//记录当前用户的计量信息

int nWizardOnoff=0;//记录向导是否已经在执行
int nWizard0PanelHandle,nWizard1PanelHandle,nWizard2PanelHandle;//操作员向导窗口控制句柄

EXECUTEMODE nWorkMode=E_AUTOMATIC;//工作模式选择
DIAGMODE nDiagMode=DIAG_OFFLINE;//诊断模式选择

typedef enum {
	LeftToRight,RightToLeft
	}PLANEMODE;//飞机飞行方向
typedef struct{
  int nPlaneLeft,nPlaneTop,nPlaneLeftEnd,nPlaneTopEnd,nPlaneType;
  int nRocketLeft,nRocketTop;
  PLANEMODE PlaneMode;
  }ZXCAUTO;//GAME数据结构
typedef enum {INCREASE,DECREASE,NOP}  GAMETIMERFLAG;//控制GAME计时器

#define TOTAL_ROCKET_STEPS 118//导弹运行总步数

int nGameCounter;//GAME控制记数
int nGameDispOn;//GAME是否显示开关
GAMETIMERFLAG nOnOffFlag;//GAME轨迹显示开关
int nPlaneLeft,nPlaneTop;//飞机位置
int nRocketLeft,nRocketTop;//火箭位置
int nRemainSteps=TOTAL_ROCKET_STEPS;//导弹运行剩余步数
int nRocketStepX=0,nRocketStepY=0;//导弹前进步距
float fOldAngle=-10000;//上次导弹与飞机的方位角
ZXCAUTO ZXCAuto;//导弹数据结构

#define MOVEMSGMAXNUM 83//帮助提示信息
#define MOUSEMOVETIPSNUM 11//帮助提示信息
struct message{
  int control;
  int top,left,height,width;
  char message[MOVEMSGMAXNUM];
  }MoveTips[MOUSEMOVETIPSNUM]={//帮助提示信息
{MAINPANEL_CB_SYSMAKE,  0,  0,  0,  0,  "〖测试资源管理〗根据测试任务需求进行测试资源管理。"},
{MAINPANEL_CB_SEQEDIT,  0,  0,  0,  0,  "〖测试程序维护〗辅助用户进行测试程序的编辑、调试与运行检验。"},
{MAINPANEL_CB_SYSCAL,   0,  0,  0,  0,  "〖测试通道校准〗引导用户进行测试通道的校准与通道补偿数据的管理。"},
{MAINPANEL_CB_AUTOCHECK, 0,  0,  0,  0,  "〖测试任务执行〗针对不同的测试序列执行自动检测。"},
{MAINPANEL_CB_MUSERS, 0,  0,  0,  0,  "〖用户权限管理〗进行用户的添加、删除、修改等管理。"},
{MAINPANEL_CB_OPTIONS, 0,  0,  0,  0,  "〖操作平台维护〗对操作平台进行管理以及信息的维护。"},
{MAINPANEL_CB_OPERATOR, 0,  0,  0,  0,  "〖操作员向导〗引导操作员进行性能检测与故障诊断。"},
{MAINPANEL_CB_DATAANA,  0,  0,  0,  0,  "〖数据分析处理〗进行数据分析处理与报表预览输出等。"},
{MAINPANEL_CB_SELFTEST,0,  0,  0,  0,  "〖系统自身验证〗进行系统自检与自身测试。"},
{MAINPANEL_CB_ONLINEHELP,0,  0,  0,  0,  "〖在线帮助〗提供给用户在线帮助与提示信息。"},
{MAINPANEL_CB_QUIT,     0,  0,  0,  0,  "〖退出〗退出ATS软件平台。"}};

int nMoveTipDisplayOn;//是否显示了MOUSEMOVE提示信息
int nCurrTipCounter,nPrevTipCounter;//指示计数器使用

//处理子系统管理
#define MAX_TITLE_LENGTH  80//标题最大的长度
#define MAX_BUFFER_LENGTH 256//缓冲区最大的长度
#define MAXITEMSNUM       2//子系统的最多数目

typedef struct{
	int nTotalNum;//子系统总数目
	int nCurrentNum;//当前子系统编号
	struct oneitem{
		unsigned char Name[MAX_TITLE_LENGTH];//子系统标题
    unsigned char SysmakeFilename[MAX_PATHNAME_LEN];//系统搭建文件名称
		unsigned char SeqeditFilename[MAX_PATHNAME_LEN];//序列生成文件名称
		unsigned char SyscalFilename[MAX_PATHNAME_LEN];//系统校准文件名称
		unsigned char AutomeasFilename[MAX_PATHNAME_LEN];//自动检测文件名称
		unsigned char DataanaFilename[MAX_PATHNAME_LEN];//数据分析文件名称
		int nSysmakeEnabled;//系统搭建软件控制是否有效
		int nSeqeditEnabled;//序列生成软件控制是否有效
		int nSyscalEnabled;//系统校准软件控制是否有效
		int nAutomeasEnabled;//自动检测软件控制是否有效
		int nDataanaEnabled;//数据分析软件控制是否有效
    }Items[MAXITEMSNUM];//保存子系统的控制数据
	}ItemsDataStruct;//所有子系统控制的数据结构

ItemsDataStruct *CurrSet;//指示当前使用的类型	
ItemsDataStruct ManageItems;//保存当前管理的子系统数据

ItemsDataStruct ManageItemsBak={//数据备份
	2,0,{
	{"自动化射频检测系统","sysmake.exe","seqedit.exe","syscal.exe","autocheck.exe","dataana.exe",1,1,1,1,1},
	{"通信设备综合测试系统平台","sysmake.exe","seqedit.exe","syscal.exe","autocheck.exe","dataana.exe",1,1,1,1,1},
	}};

///////////////////////////////////////////////ZXCPassword V1.0 Begin
int nPasswordCtrlID;//用户口令控制控件ID
typedef struct zxcpassword{
	char Username[MAX_USERNAME_CHARS+1];//保存用户口令
	char Password[MAX_POSSIBLE_PASSWORD_LENGTH+1];//保存用户名称
	int nLevel;//用户级别：0，操作员用户；1，管理员用户；2，专家级用户。
	}ZXCPASSWORD;//用户登录控制数据结构定义

typedef struct zxccheck{
	int nTotalNum;//当前用户的总数目
	int nCurrentNum;//当前用户编号
	ZXCPASSWORD Users[MAX_USERS_NUM];//保存各个用户的名称与密码信息
	}ZXCCHECK;//用户权限控制信息数据结构
	
ZXCCHECK LoginCheck={//保存登录时使用的信息
	3,0,{{"Admin","Admin",2},{"zxc","petrel",2},{"504","504",0},}
	};
ZXCPASSWORD CurrentUser;//当前用户的密码信息
ZXCCHECK LoginCheckBak;//权限信息备份
///////////////////////////////////////////////ZXCPassword V1.0 End

int nMaxInstrsNum=0;//当前模块中同时使用的最多仪器设备数目
ZXCINSTSTRUCT *pAllInstrs=NULL;//保存各个仪器设备的设定值，仪器设备管理时使用

//add1201
int openElseSeqFlag=0;					   
char TempSeqFile[MAX_PATHNAME_LEN]; 
//add1201
extern void SendInfoToTDM(void); 

/*----------------------------------------------------------------------------*/
/* 内部全局函数                                                               */
/*----------------------------------------------------------------------------*/
void HideSplashInfos(void);//隐藏SPLASH窗口信息
int LoadMainControlStatus(void);//装入模块的状态信息
int SaveMainControlStatus(void);//功能：保存模块状态信息
int SystemModeControl(SYSTEMMODE mode);//系统执行功能前处理

void GameInit(void);//初始化GAME
void GameStop(void);//停止GAME
int TimerRocketOnOff(int on);//控制GAME_TIMER开关

int MouseMoveInit(void);//初始化MOUSEMOVE
int MouseMoveConfigOff(void);//关闭鼠标移动显示
int MouseMoveConfigOn(void);//打开鼠标移动显示

void DisplayErrorMsg(int code);//显示执行错误信息
void BlankItemSystem(ItemsDataStruct *CurrSet,int num);//清空新添加的子测试系统

int CheckUsernameAndPassword(char *uirpFilename,char *msg);//检查用户名称与口令:0,非法；1,合法；<0，错误。
int SaveLogMsgToHistory(char * pFilename,char *msg);//添加登录注销信息到记录文件中！
int ExistOneManagerOrnot(void);//是否存在一个专家级管理员用户
int ExistCurrentUserOrnot(char *username);//是否存在当前用户名称
int CheckLoginCheckInfos(ZXCCHECK *pLoginCheck);//检查当前的配置信息是否符合要求
void GetUserDisplayMsg(ZXCPASSWORD *pOneUser,char *pMsg);//获取用户显示信息
void SetCheckInfosToDefault(void);//给权限控制信息赋缺省值
void LoadLoginCheckInfos(void);//装入用户权限配置文件
void SaveLoginCheckInfos(void);//保存用户权限配置文件
int DowithRegKeyAutoRun(char *pSubKey,char *pRunMsg,char *pErrMsg);//处理注册表中自动运行的信息
int ForceRegKeyAutoRun(char *pSubKey,char *pRunMsg,char *pErrMsg);//强制注册自动运行的信息
int ExecuteExternalProgram(char *pFilename);//执行外部应用程序
int ExecuteExternalProgram2(char *pFilename,char *pParam);//执行外部应用程序2
int LaunchExecutableProgram(char *pFilename);//执行外部应用程序3

int MyShutdownWindows(void);//退出系统并关机
//int GetBeginPath(char *pPath);//提取起始目录
int DisplayOperatorWizard0Panel(int panel);//显示操作员向导0
int DisplayOperatorWizard1Panel(void);//显示操作员向导1
int DisplayOperatorWizard2Panel(void);//显示操作员向导2

int ExtractAndShowTimeSeqInfos(int panel,int control,char *pErrMsg);//提取时间序列信息并显示
int ExtractAndShowUUTsInfos(int panel,int control);//提取UUT信息并显示
void ShowDatabaseErrMsg(void);//显示数据访问错误信息
int ExecuteAsAdministrator(void);//管理员模式执行
int ExecuteAsTimeSeqMode(void);//时间序列模式执行
int DisplayOperatorTimeSeqPanel(void);//显示时间序列模式执行面板
int CheckAllMetricInfos(int panel);//检查所有的输入项是否符合要求
int GetUUTsInfosFromDatabaseTable(int nIndex,UUTINFO *pUUT);//根据索引数值从数据库表信息中获取UUT信息
int GetSeqFilenameFromUUTInfos(int nLocalWorkMode,UUTINFO *pUUT,char *pFilename);//根据工作模式与UUT信息获取对应的测试序列名称
void SetDefaultMetricInfos(void);//设置缺省的计量信息
int SaveAllMetricInfosWithNoMsg(void);//保存所有的计量信息
int ManageSubSystemTitles(int panel);//子系统标题管理
int CreateDataSource(char *pDataSourceName,char *pDescription,char *pDatabaseFilename,char *pDefaultPath);//创建数据源
int AutomaticCreateAllDataSources(void);//自动创建所有的数据源
///////////////////////////////////////////////////////////
int InitTimeSeqSystem(int panel);//时间序列执行系统初始化
int QuitTimeSeqSystem(void);//时间序列执行系统退出
int LoadTimeSeqModuleStatus(void);//装入时间序列模块的状态参数
int SaveTimeSeqModuleStatus(void);//保存时间序列模块的状态参数
int SaveHistoryInfosToFilename(char *filename);//系统状态历史已经保存到历史记录文件filename中！
int DowithTimeSeqOptions(void);//处理控制选项
int DowithTimeSeqHelp(void);//处理帮助提示
int SendOneCommandPacket(char *pCommandStr);//发送一个执行命令数据包,格式:指令+命令信息
int DowithReceivePacket(void);//处理接收到的数据包
int DowithSendCommandFunction(char *pCommand);//线程中处理函数：处理发送命令功能
int CVICALLBACK ThreadExecuteCommandsFunction (void *functionData);//循环处理时间序列信息
void CVICALLBACK TimeSeqCleanupCallback(int poolHandle,int functionID, unsigned int event, int value,void *callbackData);//当停止线程时处理

int UpdateThreadExecuteType(int nType,char *pErrMsg);//数据安全锁：更新线程的功能类型，需要检查服务启动与功能运行情况
int DowithThreadControls(int nOnoff);//根据服务状态处理相应的控件
void ThreadDisplaySendDataInfo(unsigned char *pBuf,int nNum);//线程中处理函数：显示数据内容

int InitSocket(void);//UDP协议通信函数：初始化Socket
int CloseSocket(void);//UDP协议通信函数：退出Socket
int ConfigSocket(int nPortNum);//UDP协议通信函数：配置信息Socket
int SendTo(char *buf,int num,char *remoteaddr,int nportnum);//UDP协议通信函数：发送数据
int RecvFrom(char *buf,int *num,int maxnum,char *remoteaddr,int *nportnum);//UDP协议通信函数：接收数据
int ReceiveOnePacket(char *pIPStr,int *pnPortNum);//接收一个数据包

int ComputeUsedTime(int nUsedHoursBegin,int nUsedMinutesBegin,int nUsedSecondsBegin,int nUsedYearBegin,int nUsedMonthBegin,int nUsedDaysBegin,
  int nUsedHoursEnd,int nUsedMinutesEnd,int nUsedSecondsEnd,int nUsedYearEnd,int nUsedMonthEnd,int nUsedDaysEnd);//计算使用时间

int AnalyzeAndExecuteCommands(char *pAllStr,char *pErrMsg);//分析执行命令字符串
int CVICALLBACK CommandButtonDataAnalyzeCallback (int panel, int control, int event,void *callbackData, int eventData1, int eventData2);//主窗口回调函数：分析处理按钮
int CVICALLBACK CommandButtonSysMakeCallback (int panel, int control, int event,void *callbackData, int eventData1, int eventData2);//主窗口回调函数：系统搭建按钮
int CVICALLBACK CommandButtonSystemCalibrationCallback (int panel, int control, int event,void *callbackData, int eventData1, int eventData2);//主窗口回调函数：系统校准按钮
int CVICALLBACK CommandButtonSelftestCallback (int panel, int control, int event,void *callbackData, int eventData1, int eventData2);//主窗口回调函数：系统自身验证
int CVICALLBACK CommandButtonQuitSystemCallback (int panel, int control, int event,void *callbackData, int eventData1, int eventData2);//主窗口回调函数：退出按钮
void CVICALLBACK PostDeferredCallbackMainControl(void *callbackData);//延迟处理函数

int GetPrintersNum(void);//取得当前打印机的数目
void ExecuteAutoShutdown(void);//执行自动关机
int LoadBitmaps(void);//装入图标资源信息
int ReleaseBitmaps(void);//释放图标资源信息

int DiscardPanels(void);//释放窗口资源信息
int SysCheckPanelAddMakeInfoToTable(int panel,int control);//添加该仪器设备信息到TABLE控件中
void SysCheckDisplayExecuteStatus(int panel, int control,int testNum,EXECSTATUS status);//显示仪器检验的执行状态
int ExecuteSysCheck(void);//执行系统自检测
int LoadInstrsInfoFromTxtFilename(char *filename,ZXCINSTSTRUCT **pLocalInstrs,int *pnLocalMaxInstrsNum);//装入仪器设备的库信息
int SysCheckPanelCheckOne(ZXCINSTSTRUCT *pInstr);//搭建信息分仪器检查
void UpdateRowBackgrounds (int panel, int control, int coloring,int verticalGrid);//改变表的行背景
int GetMatchIntItemFromOneLine(char *pAllStr,char *pItemStr,int *pnValue,int nMinLimit,int nMaxLimit);//从字符串中提取特定字段对应的整形数值
int GetMatchStringItemFromOneLine(char *pAllStr,char *pItemStr,char *pStrValue,int nNumLimit);//从字符串中提取特定字段对应的字符串数值
int LoadOneInstrItemFromTxtFile(FILE *pfr,ZXCINSTSTRUCT *pLocalInstrs,char *pErrMsg);//从文件中读取一个仪器类型的信息
int LoadOneSystemSetupFromTxtFile(FILE *pfr,SYSTEM_SETUP *pLocalSetup,char *pErrMsg);//从系统搭建文本文件中更新一类仪器设备类型的当前信息，使用了SystemMsg
void GetInstrRemoteCommandMsgFromInstr(ZXCINSTSTRUCT LocalInstr,char *msg);//取得仪器设备的程控接口命令串
ViStatus _VI_FUNC InstrumentInitialize (ZXCINSTSTRUCT *pInstr,HMODULE *pnDllModule,ViSession *pnInstrumentHandle,char *pErrMsg);//仪器设备初始化
ViStatus _VI_FUNC InstrumentClose (ZXCINSTSTRUCT *pInstr,HMODULE *pnDllModule,ViSession *pnInstrSession,char *pErrMsg);//仪器设备关闭
int CVICALLBACK SysCheckPanelCheckCBCallback (int panel, int control, int event,void *callbackData, int eventData1, int eventData2);//检验按钮回调函数
int PrintBitResult(int panel,int control);//打印当前轨迹图形
void SetSysCheckPanelControlsPos(int panel);//根据窗口HEIGHT、WIDTH重新设定当前各个控件的位置坐标
int DisplayWizardUUT(int panel);//显示UUT选择向导，返回：0,确定;1,取消;else,错误

/*----------------------------------------------------------------------------*/
/* 内部函数定义                                                               */
/*----------------------------------------------------------------------------*/
//〖函数功能〗：计算使用时间
int ComputeUsedTime(int nUsedHoursBegin,int nUsedMinutesBegin,int nUsedSecondsBegin,int nUsedYearBegin,int nUsedMonthBegin,int nUsedDaysBegin,
  int nUsedHoursEnd,int nUsedMinutesEnd,int nUsedSecondsEnd,int nUsedYearEnd,int nUsedMonthEnd,int nUsedDaysEnd)
{
	int nLocalUsedTime;//保存使用的时间
	
  nLocalUsedTime=(nUsedYearEnd-nUsedYearBegin)*365+(nUsedMonthEnd-nUsedMonthBegin)*30+(nUsedDaysEnd-nUsedDaysBegin);
  nLocalUsedTime=nLocalUsedTime*24;
  nLocalUsedTime=((nLocalUsedTime+nUsedHoursEnd-nUsedHoursBegin)*60+nUsedMinutesEnd-nUsedMinutesBegin)*60+nUsedSecondsEnd-nUsedSecondsBegin;
  return nLocalUsedTime;
}

//操作系统控制
int VersionControl(void)
{  
  DWORD dwVersion,dwWindowsMajorVersion,dwWindowsMinorVersion,dwBuild;
  dwVersion = GetVersion();

  // Get the Windows version.
  dwWindowsMajorVersion =  (DWORD)(LOBYTE(LOWORD(dwVersion)));
  dwWindowsMinorVersion =  (DWORD)(HIBYTE(LOWORD(dwVersion)));

  // Get the build number for Windows NT/Windows 2000 or Win32s.
  if (dwVersion < 0x80000000){// Windows NT/2000
    //dwBuild = (DWORD)(HIWORD(dwVersion));
    //sprintf(TempOutputBuf,"Microsoft Windows 2000");
    return 0;
    }
  else if (dwWindowsMajorVersion < 4){// Win32s
    dwBuild = (DWORD)(HIWORD(dwVersion) & ~0x8000);
    sprintf(TempOutputBuf,"当前的操作系统为：Microsoft Win32s");
    }
  else{// Windows 95/98 -- No build number
    dwBuild =  0;
    if ((dwWindowsMajorVersion > 4) || ((dwWindowsMajorVersion == 4) && (dwWindowsMinorVersion > 0))){
      sprintf(TempOutputBuf,"当前的操作系统为：Microsoft Windows 98 ");
      } 
    else 
      sprintf(TempOutputBuf,"当前的操作系统为：Microsoft Windows 95 ");
    };
  sprintf(TempOutputBuf+strlen(TempOutputBuf)," [%d:%d:%d]",dwWindowsMajorVersion,dwWindowsMinorVersion,dwBuild);
	GenericMessagePopup ("提示", TempOutputBuf, "确定(__O)", NULL, NULL, 0, 0, 0,
											 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
  return -1;
}  

//〖函数功能〗：显示时间序列模式执行面板
int DisplayOperatorTimeSeqPanel(void)
{
	int nReturnStatus;//保存调用返回状态

  SetMenuBarAttribute (nHistoryPopupMenuHandle,POPUPHIS_ACTIONS_SHOWONOFF, ATTR_CHECKED,nShowActionOn);//是否显示系统动作
	sprintf(SystemMsg,"时间序列控制台%s%s - 〖%s:%d〗",SYSVERSION,PRODUCTION_VERSION,LocalHostIP,nLocalPortNum);
	SetPanelAttribute (nTimeSeqPanelHandle, ATTR_TITLE, SystemMsg);
	
	SetWaitCursor (0);
	nReturnStatus=ExtractAndShowTimeSeqInfos(nTimeSeqPanelHandle,TIMESEQ_TREE_TIMESEQ,SystemMsg);//提取时间序列信息并显示
	SetWaitCursor (0);
	if(nReturnStatus<0){
	  ShowSystemErrorMsg(1,1,SystemMsg);
    return -1;
		};
	
	nExecuteCommandsRunning=0;//指示状态
	DowithThreadControls(0);//根据服务状态处理相应的控件
  
  InstallPopup(nTimeSeqPanelHandle);
	SetActivePanel (nTimeSeqPanelHandle);
  return 0;
}

//管理员模式执行
int ExecuteAsAdministrator(void)
{
	int nReturnStatus;//保存调用返回状态
	
	nReturnStatus=DisplayPanel (nMainPanelHandle);
	//nReturnStatus=InstallPopup(nMainPanelHandle);//显示主界面
  if(nReturnStatus < 0){
		ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
    return -1;
    };
  nReturnStatus=MouseMoveInit();//初始化MOUSEMOVE
  if(nReturnStatus<0){//初始化MOUSEMOVE出错
  	ShowSystemErrorMsg(1,1,"系统坐标初始化出错！");//显示系统出错信息
    return -1;
    };
	RunUserInterface();
	return 0;
}

//装入背景缺省位图文件
int LoadDisplayBmps(char *pErrMsg)
{
  unsigned char LocalFilename[MAX_PATHNAME_LEN];//保存当前文件名
  int nBitmapWidth,nBitmapHeight;//保存装入位图的尺寸
  int nBitmapHandle;//位图句柄
  int nReturnStatus;//返回状态
  
  sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,DEFAULT_BACKGROUD_BMP_FILENAME);
	nReturnStatus=GetBitmapFromFile (LocalFilename, &nBitmapHandle);
	if(nReturnStatus<0){
		sprintf(pErrMsg,"装入位图文件%s出现错误！",LocalFilename);
		return -1;
		};
	nReturnStatus = GetBitmapData (nBitmapHandle, NULL, NULL, &nBitmapWidth, &nBitmapHeight,
																 NULL, NULL, NULL);
	if(nReturnStatus<0){
		sprintf(pErrMsg,"装入位图文件%s出现错误！",LocalFilename);
		return -1;
		};
	if(nBitmapWidth!=800||nBitmapHeight!=600){
		sprintf(pErrMsg,"装入位图文件%s的尺寸不符合要求！",LocalFilename);
		return -1;
		};
	//nReturnStatus=DisplayImageFile (nMainPanelHandle, MAINPANEL_MAIN_BACKGROUD,LocalFilename);   //2013.2 delete wpw
//	if(nReturnStatus<0){
	//	sprintf(pErrMsg,"显示位图文件%s出现错误！",LocalFilename);
	//	return -1;
	//	};
	return 0;
}

//隐藏SPLASH窗口，使提示控件不可见，以便此后ABOUT正常显示
void HideSplashInfos(void)
{
  HidePanel (nSplashPanelHandle);
  SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_SYSINIMSGHELP,ATTR_VISIBLE, 0);
  SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_SYSINIMSG,ATTR_VISIBLE, 0);
  SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_SUBSYSINIMSG,ATTR_VISIBLE, 0);
  return;
}

//〖函数功能〗：生成自动检测模块的工具条
int InstallAutoCheckToolbar(int panel)
{
  //int nIndex;//保存索引数值
  ToolbarType toolbar;//临时控制句柄
  int nReturnStatus;//函数调用返回状态
      
  nReturnStatus=Toolbar_New(panel, GetPanelMenuBar(panel), "", 0, 0, 1, 1, &toolbar);
  if(nReturnStatus < 0){
    return -1;
    };
  nReturnStatus=Toolbar_InsertItem(toolbar, END_OF_LIST,kCommandButton, 1, TS_RESOURCE,kControlCallback, 0, CommandButtonSysMakeCallback, NULL, ICON_SYSTEMMAKE);
  if(nReturnStatus < 0){
    Toolbar_Discard(toolbar);//释放工具菜单条
    return -1;
    };
  nReturnStatus=Toolbar_InsertItem(toolbar, END_OF_LIST,kCommandButton, 1, TS_CAL,kControlCallback, 0,CommandButtonSystemCalibrationCallback , NULL,ICON_CAL);
  if(nReturnStatus < 0){
    Toolbar_Discard(toolbar);//释放工具菜单条
    return -1;
    };

  nReturnStatus = Toolbar_InsertItem (toolbar, END_OF_LIST, kCommandButton, 1, TS_SEQ, kControlCallback, 0,CommandButtonSequenceEditCallback, NULL, ICON_SEQ);
  if(nReturnStatus < 0){
    Toolbar_Discard(toolbar);//释放工具菜单条
    return -1;
    };
  nReturnStatus=Toolbar_InsertItem(toolbar, END_OF_LIST, kCommandButton, 1, TS_MEAS,kControlCallback, 0, CommandButtonAutoCheckCallback, NULL, ICON_MEAS);
  if(nReturnStatus < 0){
    Toolbar_Discard(toolbar);//释放工具菜单条
    return -1;
    };
  nReturnStatus=Toolbar_InsertItem(toolbar, END_OF_LIST, kCommandButton, 1, TS_DATA,kControlCallback, 0, CommandButtonDataAnalyzeCallback, NULL, ICON_DATA);
  if(nReturnStatus < 0){
    Toolbar_Discard(toolbar);//释放工具菜单条
    return -1;
    };

  nReturnStatus=Toolbar_Display(toolbar);
  if(nReturnStatus < 0){
    Toolbar_Discard(toolbar);//释放工具菜单条
    return -1;
    };
  
  
  Toolbar_SetAttribute (toolbar, TOOLBAR_ATTR_BUTTON_IMAGE_SIZE, 32);
  ToolbarHandle=toolbar;
  return 0;
}

//系统主程序
int main(int argc, char *argv[])
{
  int nWasOtherInstance;//保存是否有执行副本
  int nReturnStatus;//保存调用返回状态
  char buf[MAX_PATH]; 
  DWORD Serial; 
  DWORD Length; 	
	//nReturnStatus = OpenComConfig (1, "COM1", 9600, 0, 8, 0, 512, 512);   
  
  nReturnStatus=VersionControl();//操作系统版本控制
  if(nReturnStatus<0){//版本不符
  	return -1;
  	};

	nReturnStatus=SelfStructAutoCheck(SystemMsg);//应用程序状态信息自身数据检查
	if(nReturnStatus<0){
		return -1;
		};

/*    GetVolumeInformation("C:\\",NULL,MAX_PATH,&Serial,&Length,NULL,NULL,MAX_PATH);
    wsprintf(buf,"%x\n",Serial);
   //	nReturnStatus=strcmp (buf, "60CA522E");
	nReturnStatus=strnicmp (buf, "60CA522E", 8);
	if(nReturnStatus<0) {
  	ShowSystemErrorMsg(1,1,"软件未注册停止运行！");//显示系统出错信息
    return -1;
    };		*/
  //取得当前路径
  nReturnStatus=GetModuleDir (__CVIUserHInst,ExecuteBeginDir);
  if(nReturnStatus<0) {
  	ShowSystemErrorMsg(1,1,"系统路径初始化出错！");//显示系统出错信息
    return -1;
    };
  	strcpy(MainExecutePath,ExecuteBeginDir);
		SetDir (ExecuteBeginDir);//确定当前路径必须为MainExecutePath，并进行重新注册
	  sprintf(ExecuteFilename,"%s\\%s",ExecuteBeginDir,argv[0]);//保存测试系统执行的文件名称
	  sprintf(MainUirFilename,"%s\\%s",ExecuteBeginDir,MAINUIRFILENAME);
	  sprintf(SplashUirFilename,"%s\\%s",ExecuteBeginDir,SPLASHUIRFILENAME);
  	nReturnStatus=ForceRegKeyAutoRun(EXECUTE_SUBKEY,ExecuteFilename,SystemMsg);//强制注册自动运行的信息
	  if(nReturnStatus<0){
			ShowSystemErrorMsg(1,1,SystemMsg);//显示系统出错信息
	    return -1;
	    };
  nReturnStatus=InitCVIRTE (0, argv, 0);
  if(nReturnStatus != 1){
		ShowSystemErrorMsg(1,1,"内存不足，系统无法初始化CVI实时机制！");//显示系统出错信息
    return -1;
    };
    
  nReturnStatus=CheckForDuplicateAppInstance (ACTIVATE_OTHER_INSTANCE,&nWasOtherInstance);
  if( nReturnStatus<0){
    ShowSystemErrorMsg(1,1,"系统不能分配资源！");//显示系统出错信息
    CloseCVIRTE ();
    return -1;
    };

  if(nWasOtherInstance){
    ShowSystemErrorMsg(1,1,"本自动测试软件在同一操作平台上只能运行一个副本！");//显示系统出错信息
    CloseCVIRTE ();
    return -1;
    };
  
  SetSystemAttribute(ATTR_TASKBAR_BUTTON_TEXT, MAIN_PART_TITLE);//显示模块窗口标题
  
  nMainPanelHandle = LoadPanel (0, MainUirFilename, MAINPANEL);
  if(nMainPanelHandle < 0){
  	ShowSystemErrorMsg(1,1,"装入操作平台软件人机交互文件出现失败！");//显示系统出错信息
    CloseCVIRTE ();
    return -1;
    };

	nReturnStatus=LoadDisplayBmps(TempOutputBuf);//装入所有位图信息
  if(nReturnStatus < 0){
  	sprintf(SystemMsg,"%s",TempOutputBuf);
  	ShowSystemErrorMsg(1,1,SystemMsg);//显示系统出错信息
    DiscardPanel(nMainPanelHandle);
    CloseCVIRTE ();
    return -1;
    };
										
  nSysCheckPanelHandle = LoadPanel (0, MainUirFilename, SYSCHECK);//装入ATE自检验窗口
  if(nSysCheckPanelHandle < 0){
  	ShowSystemErrorMsg(1,1,"不能分配内存给面板！");//显示系统出错信息
    DiscardPanel(nMainPanelHandle);
    CloseCVIRTE ();
  	return -1;
  	};

  nSplashPanelHandle= LoadPanel (0, SplashUirFilename, SPLASH);//装入SPLASH窗口
  if (nSplashPanelHandle < 0){
  	ShowSystemErrorMsg(1,1,"不能分配内存给面板！");//显示系统出错信息
    DiscardPanel(nSysCheckPanelHandle);
    DiscardPanel(nMainPanelHandle);
    CloseCVIRTE ();
    return -1;
    };

  DisplayPanel (nSplashPanelHandle);//显示SPLASH
  SetCtrlVal (nSplashPanelHandle, SPLASH_TEXTMSG_VERSION,PRODUCTION_VERSION);//显示软件产品的版本信息
  SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_SYSINIMSGHELP,ATTR_VISIBLE, 1);//使显示有效，以便显示提示信息
  SetCtrlVal (nSplashPanelHandle, SPLASH_TEXTMSG_SYSINIMSGHELP, "系统初始化：");//六个字
  SetCtrlVal (nSplashPanelHandle, SPLASH_TEXTMSG_SYSINIMSG,"");//清空
  SetCtrlVal (nSplashPanelHandle, SPLASH_TEXTMSG_SUBSYSINIMSG,"");//清空
  SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_SYSINIMSG,ATTR_VISIBLE, 1);//使显示有效，以便显示提示信息
  SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_SUBSYSINIMSG,ATTR_VISIBLE, 1);//使显示有效，以便显示提示信息
  ShowSysiniMessage("检查注册信息中···");

  //检查是否是合法软件
  nReturnStatus=CheckSerialNumber();
  if(nReturnStatus==0){//合法
    nRegisterOn=1;
    sprintf(TempOutputBuf,"%s\n%s",Sn.UserName,Sn.CompanyName);
    SetCtrlVal(nSplashPanelHandle,SPLASH_TEXTMSG_SN,TempOutputBuf);
    SetCtrlAttribute(nSplashPanelHandle, SPLASH_TEXTMSG_SNTITLE, ATTR_VISIBLE,1);//使显示有效，以便显示版权信息
    SetCtrlAttribute(nSplashPanelHandle, SPLASH_TEXTMSG_SN, ATTR_VISIBLE,1);//使显示有效，以便显示版权信息
    }
  else{//不合法
    nRegisterOn=0;
    strcpy(Sn.UserName,"未注册用户");
    strcpy(Sn.Number,"xxxxxxxxxxx");
    SetCtrlAttribute(nSplashPanelHandle, SPLASH_TEXTMSG_REGHINT, ATTR_VISIBLE,1);//使注册提示显示有效，以便用户注册
    SetCtrlAttribute(nSplashPanelHandle, SPLASH_TEXTMSG_REGISTER, ATTR_VISIBLE,1);//使注册提示显示有效，以便用户注册
    };

  SystemMode=MODENONE;//目前没有执行任何功能
	SetCtrlAttribute (nMainPanelHandle, MAINPANEL_TEXTMSG_MOUSEMOVETIP, ATTR_TEXT_COLOR,VAL_WHITE);
	SetCtrlAttribute (nMainPanelHandle, MAINPANEL_TEXTMSG_TITLE, ATTR_TEXT_COLOR, VAL_GREEN);//add20071108VAL_BLUE
	{
	int i;//临时循环变量
  for(i=0;i<MOUSEMOVETIPSNUM-1;i++){
		SetCtrlAttribute (nMainPanelHandle, MoveTips[i].control, ATTR_CMD_BUTTON_COLOR, VAL_DK_GREEN);
  	};
  };
  
  ShowSysiniMessage("装入窗口信息···");
  nWizard0PanelHandle=LoadPanel(0, MainUirFilename, WIZARD0);
  if(nWizard0PanelHandle < 0){
		ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
    DiscardPanel(nSplashPanelHandle);
    DiscardPanel(nSysCheckPanelHandle);
    DiscardPanel (nMainPanelHandle);
    CloseCVIRTE ();
    return -1;
    };
  nWizard1PanelHandle=LoadPanel(0, MainUirFilename, WIZARD1);
  if(nWizard1PanelHandle < 0){
		ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
    DiscardPanel(nWizard0PanelHandle);
    DiscardPanel(nSplashPanelHandle);
    DiscardPanel(nSysCheckPanelHandle);
    DiscardPanel (nMainPanelHandle);
    CloseCVIRTE ();
    return -1;
    };
  nWizard2PanelHandle=LoadPanel(0, MainUirFilename, WIZARD2);
  if(nWizard2PanelHandle < 0){
		ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
    DiscardPanel(nWizard1PanelHandle);
    DiscardPanel(nWizard0PanelHandle);
    DiscardPanel(nSplashPanelHandle);
    DiscardPanel(nSysCheckPanelHandle);
    DiscardPanel (nMainPanelHandle);
    CloseCVIRTE ();
    return -1;
    };
	//窗口0的控件处理
	SetCtrlAttribute (nWizard0PanelHandle, WIZARD0_DECORATION, ATTR_FRAME_COLOR, WIZARD_BG_COLOR);
	//窗口1的控件处理
	SetCtrlAttribute (nWizard1PanelHandle, WIZARD1_DECORATION, ATTR_FRAME_COLOR, WIZARD_BG_COLOR);
	SetCtrlAttribute (nWizard1PanelHandle, WIZARD1_RING_UUTS, ATTR_FRAME_COLOR,WIZARD_EDIT_FRAME_COLOR);
	SetCtrlAttribute (nWizard1PanelHandle, WIZARD1_RING_UUTS, ATTR_TEXT_BGCOLOR,WIZARD_EDIT_BG_COLOR);
	//窗口2的控件处理
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_DECORATION, ATTR_FRAME_COLOR, WIZARD_BG_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_ARMYNAME, ATTR_FRAME_COLOR,WIZARD_EDIT_FRAME_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_ARMYNAME, ATTR_TEXT_BGCOLOR,WIZARD_EDIT_BG_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_PLANENUM, ATTR_FRAME_COLOR,WIZARD_EDIT_FRAME_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_PLANENUM, ATTR_TEXT_BGCOLOR,WIZARD_EDIT_BG_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_UUT_SN, ATTR_FRAME_COLOR,WIZARD_EDIT_FRAME_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_UUT_SN, ATTR_TEXT_BGCOLOR,WIZARD_EDIT_BG_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_SHIDU, ATTR_FRAME_COLOR,WIZARD_EDIT_FRAME_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_SHIDU, ATTR_TEXT_BGCOLOR,WIZARD_EDIT_BG_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_WENDU, ATTR_FRAME_COLOR,WIZARD_EDIT_FRAME_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_WENDU, ATTR_TEXT_BGCOLOR,WIZARD_EDIT_BG_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_PLACE, ATTR_FRAME_COLOR,WIZARD_EDIT_FRAME_COLOR);
	SetCtrlAttribute (nWizard2PanelHandle, WIZARD2_STRING_PLACE, ATTR_TEXT_BGCOLOR,WIZARD_EDIT_BG_COLOR);
	nReturnStatus=InitTimeSeqSystem(0);//时间序列执行系统初始化
	if(nReturnStatus<0){
		DiscardPanels();//释放窗口资源信息
    CloseCVIRTE ();
		return -1;
		};
	ShowSysiniMessage("装入位图资源···");
	nReturnStatus=LoadBitmaps();//装入图标资源信息
	if(nReturnStatus<0){
    QuitTimeSeqSystem();//时间序列执行系统退出
	  DiscardPanels();//释放窗口资源信息
    CloseCVIRTE ();
		return -1;
		};
	
  nReturnStatus=InstallAutoCheckToolbar(nMainPanelHandle);//安装模块工具条
  if(nReturnStatus<0){
    SetWaitCursor(0);//不等待状态
    ShowSystemErrorMsg(1,1,"装入工具条失败！");
	
	ReleaseBitmaps();//释放图标资源信息
    QuitTimeSeqSystem();//时间序列执行系统退出
    DiscardPanels();//释放窗口资源信息    
    CloseCVIRTE ();
    return -1;
    };
  

  ShowSysiniMessage("连接数据源···");
  hUUTsDBC=DBConnect(PARAMS_DATABASE_SOURCE);//连接到数据源
  if(hUUTsDBC <= 0)
  {
	nReturnStatus=AutomaticCreateAllDataSources();//自动创建所有的数据源
	if(nReturnStatus<0){//有错误产生，已经处理了显示消息
	    ShowSystemErrorMsg(1,1,"自动创建数据源出现错误！");//显示系统出错信息
		ReleaseBitmaps();//释放图标资源信息
	    QuitTimeSeqSystem();//时间序列执行系统退出
	    DiscardPanels();//释放窗口资源信息    
	    CloseCVIRTE ();
	  	return -1;
		};
 	}
  else
	  DBDisconnect(hUUTsDBC);//关闭数据库连接 
  
    //导入TDM并进行断点续传
 // SendInfoToTDM();	   20170414
  ShowSysiniMessage("装入状态信息···");
  nReturnStatus=LoadMainControlStatus();//装入模块的状态信息
  if(nBitStartOnoff==1){//运行后是否进行自检测
		//ExecuteSysCheck();//执行系统自检测
		};

	switch(nCheckStartOnoff){//运行后身份核查方式
		case 1://进行身份核查
			ShowSysiniMessage("用户身份核查···");
			nReturnStatus=CheckUsernameAndPassword(MainUirFilename,"身份核查");//检查用户名称与口令:0,非法；1,合法；<0，错误。
			if(nReturnStatus<0){//有错误产生，已经处理了显示消息
				;
				}
			else if(nReturnStatus==0){//取消了，直接退出
				;
				}
			else{
				char LocalFilename[MAX_PATHNAME_LEN];//保存临时文件路径
			  sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,LOGINLOGFILENAME);
		    sprintf(SystemMsg,"用户%s登录了操作平台软件！",CurrentUser.Username);
		  	SaveLogMsgToHistory(LocalFilename,SystemMsg);
		  	HideSplashInfos();//隐藏SPLASH窗口信息
		    switch(CurrentUser.nLevel){
		    	case 0://操作员用户
						//MinimizeAllWindows ();
						nReturnStatus=DisplayOperatorWizard0Panel(0);//显示操作员向导0
						if(nReturnStatus==1){//引导正常
							};
						RunUserInterface();
		    		break;
		    	default://管理员用户
						nReturnStatus=ExecuteAsAdministrator();//管理员模式执行
						if(nReturnStatus<0){
							DBDisconnect(hUUTsDBC);//关闭数据库连接
					    ReleaseBitmaps();//释放图标资源信息
					    QuitTimeSeqSystem();//时间序列执行系统退出
					    DiscardPanels();//释放窗口资源信息
					    CloseCVIRTE ();
					    return -1;
							};
		    		break;
		    	};
				nReturnStatus=ExistCurrentUserOrnot(CurrentUser.Username);//是否存在当前用户名称
				if(nReturnStatus>=0){//是否有此用户
					LoginCheck.nCurrentNum=nReturnStatus;
					};
			  sprintf(SystemMsg,"用户%s注销了操作平台软件！",CurrentUser.Username);
			  SaveLogMsgToHistory(LocalFilename,SystemMsg);//添加登录注销信息到记录文件中！
		    };
		  break;
		case 0://缺省登录时直接进入管理员模式
			HideSplashInfos();//隐藏SPLASH窗口信息
			nReturnStatus=ExecuteAsAdministrator();//管理员模式执行
			if(nReturnStatus<0){
		    DBDisconnect(hUUTsDBC);//关闭数据库连接
		    ReleaseBitmaps();//释放图标资源信息
		    QuitTimeSeqSystem();//时间序列执行系统退出
				DiscardPanels();//释放窗口资源信息
		    CloseCVIRTE ();																														                   
		    return -1;
				};
			break;
		default://调试时间序列处理
		  HideSplashInfos();//隐藏SPLASH窗口信息
			nReturnStatus=ExecuteAsTimeSeqMode();//时间序列模式执行：返回0，完成需要退出
			if(nReturnStatus<0){
				;
				};
			break;
		};
  SaveMainControlStatus();//退出主界面处理
  ReleaseBitmaps();//释放图标资源信息
  QuitTimeSeqSystem();//时间序列执行系统退出
  DiscardPanels();//释放窗口资源信息
  CloseCVIRTE ();
  if(nShutDownOnoff){//退出后是否强制关机
  	MyShutdownWindows();//退出系统并关机
  	};
  return 0;
}

//显示执行错误信息
void DisplayErrorMsg(int code)
{
	switch(code){
		case -1:
			sprintf(SystemMsg,"System was out of memory, executable file was corrupt, or relocations were invalid.");
			break;
		case -2:
			sprintf(SystemMsg,"A DLL required by the executable cannot not be found.");
			break;
		case -3:
			sprintf(SystemMsg,"您没有获得执行权限，请与相关管理人员进行联系，谢谢合作！");
			break;
		case -4:
			sprintf(SystemMsg,"文件路径不正确！");
			break;
		case -9:
		  sprintf(SystemMsg,"There was insufficient memory to start the application.");
		  break;
		case -12:
			sprintf(SystemMsg,"Executable file was invalid. Either it was not a Windows application or there was an error in the .EXE image.");
			break;
		default:
			sprintf(SystemMsg,"Unknown error!");
			break;
		};
	ShowSystemErrorMsg(1,1,SystemMsg);
	return;
}

//主窗口回调函数：系统搭建按钮
int CVICALLBACK CommandButtonSysMakeCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;//保存调用返回状态
  
  switch (event){
    case EVENT_COMMIT:
      if(nExecuteOnoff==0) {//不允许继续执行
		ShowSystemErrorMsg(1,1,EXECUTEMESSAGE);
        break;
        };
      CurrSet=&ManageItems;
      nReturnStatus=ExecuteExternalProgram(CurrSet->Items[CurrSet->nCurrentNum].SysmakeFilename);//执行外部应用程序
		  if(nReturnStatus<0){
		  	return -1;
		  	};
      break;
    };
  return 0;
}

//主窗口回调函数：系统校准按钮
int CVICALLBACK CommandButtonSystemCalibrationCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;//保存调用返回状态
	
  switch (event){
    case EVENT_COMMIT:
      if(nExecuteOnoff==0) {//不允许继续执行
				ShowSystemErrorMsg(1,1,EXECUTEMESSAGE);
        break;
        };
      nReturnStatus=ExecuteExternalProgram(CurrSet->Items[CurrSet->nCurrentNum].SyscalFilename);//执行外部应用程序
		  if(nReturnStatus<0){
		  	return -1;
		  	};
      break;
    };
  return 0;
}

//主窗口回调函数：系统自身验证
int CVICALLBACK CommandButtonSelftestCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
	//int nReturnStatus;//保存调用返回状态
	
  switch (event){
    case EVENT_COMMIT:
      if(nExecuteOnoff==0) {//不允许继续执行
				ShowSystemErrorMsg(1,1,EXECUTEMESSAGE);
        break;
        };
				//ExecuteSysCheck();//执行系统自检测      
			//ShowSystemErrorMsg(1,2,"不支持性能检验！");  
     // nReturnStatus=ExecuteExternalProgram("selftest.exe");//执行外部应用程序
		 // if(nReturnStatus<0){
		  //	;
		  //	};
      break;
    };
  return 0;
}

//主窗口回调函数：退出按钮
int CVICALLBACK CommandButtonQuitSystemCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  switch (event){
    case EVENT_COMMIT:
      QuitUserInterface (0);
      break;
    };
  return 0;
}

//主窗口回调函数：自动检测按钮
int CVICALLBACK CommandButtonAutoCheckCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  
  switch (event){
    case EVENT_COMMIT:
			nReturnStatus=DisplayWizardUUT(nMainPanelHandle);//显示UUT选择向导，返回：0,确定;1,取消;else,错误
			if(nReturnStatus==0){//确定
				}
			else if(nReturnStatus==1){//取消
				break;
				}
			else{//其他，错误
				return -1;
				};
			nReturnStatus=GetUUTsInfosFromDatabaseTable(nUUTIndex,&CurrentUUT);//根据索引数值从数据库表信息中获取UUT信息
			if(nReturnStatus<0){
				ShowDatabaseErrMsg();
				return -1;
				};
			
			//add1201
			    if(openElseSeqFlag==1)
			    {
				    //strcpy(ThreadBuf,TempSeqFile);
						strcpy(CurrentUUT.AutomaticSeqFilename,TempSeqFile);
				      openElseSeqFlag=0;
			    }
				strcpy(CurrentUUT.AutomaticSeqFilename,TempSeqFile);
			//add1201
			nReturnStatus=SaveAllMetricInfosWithNoMsg();//保存所有的计量信息
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,"保存计量信息出现错误！");
		  	return -1;
		  	};
			switch(nWorkMode){//工作模式选择
				case E_AUTOMATIC://自动测试方式
				  sprintf(ThreadBuf,"%s %d",CurrentUUT.AutomaticSeqFilename,nWorkMode);
				  
		      nReturnStatus=ExecuteExternalProgram2(CurrSet->Items[CurrSet->nCurrentNum].AutomeasFilename,ThreadBuf);//执行外部应用程序
				  if(nReturnStatus<0){
				  	return -1;
				  	};
				  break;
				
				};
      break;
    };
  return 0;
}

//主窗口回调函数：分析处理按钮
int CVICALLBACK CommandButtonDataAnalyzeCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;//保存调用返回状态
	char LocalFilename[MAX_PATHNAME_LEN];//保存文件名称
	
  switch (event){
    case EVENT_COMMIT:
      if(nExecuteOnoff==0) {//不允许继续执行
				ShowSystemErrorMsg(1,1,EXECUTEMESSAGE);
        break;
        };
			nReturnStatus=GetUUTsInfosFromDatabaseTable(nUUTIndex,&CurrentUUT);//根据索引数值从数据库表信息中获取UUT信息
			if(nReturnStatus<0){
				ShowDatabaseErrMsg();
				return -1;
				};
			switch(nWorkMode){//工作模式选择
				case E_AUTOMATIC://自动模式
				  strcpy(LocalFilename,CurrentUUT.AutomaticSeqFilename);
				  break;
			
				};
      nReturnStatus=ExecuteExternalProgram2(CurrSet->Items[CurrSet->nCurrentNum].DataanaFilename,LocalFilename);//执行外部应用程序
		  if(nReturnStatus<0){
		  	return -1;
		  	};
      break;
    };
  return 0;
}


//〖函数功能〗：显示操作员向导0，返回：0,取消;1,下一步;else,错误.
int DisplayOperatorWizard0Panel(int panel)
{
	int nReturnStatus;//函数调用返回句柄
	
	//nReturnStatus = DisplayPanel (nWizard0PanelHandle);
	nReturnStatus = InstallPopup(nWizard0PanelHandle);
  if(nReturnStatus >= 0){//成功了
		SetActivePanel (nWizard0PanelHandle);
    return nReturnStatus;
    };
  ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
  return -1;
}

//主窗口回调函数：序列生成按钮
int CVICALLBACK CommandButtonSequenceEditCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;//保存调用返回状态
	char LocalFilename[MAX_PATHNAME_LEN];//保存文件名称	
	
  switch (event){
    case EVENT_COMMIT:
      if(nExecuteOnoff==0) {//不允许继续执行
				ShowSystemErrorMsg(1,1,EXECUTEMESSAGE);
        break;
        };
			nReturnStatus=DisplayWizardUUT(nMainPanelHandle);//显示UUT选择向导，返回：0,确定;1,取消;else,错误
			if(nReturnStatus==0){//确定
				}
			else if(nReturnStatus==1){//取消
				break;
				}
			else{//其他，错误
				return -1;
				};
			{
			}
			//add1201
			if(openElseSeqFlag==1)
			{
				strcpy(LocalFilename,TempSeqFile);
				openElseSeqFlag=0;
			}
			else
			{
				 if(nUUTIndex>-1)
				 {
					 	nReturnStatus=GetUUTsInfosFromDatabaseTable(nUUTIndex,&CurrentUUT);//根据索引数值从数据库表信息中获取UUT信息
						if(nReturnStatus<0){
							ShowDatabaseErrMsg();
							return -1;
							};
						 strcpy(LocalFilename,TempSeqFile);	   //,CurrentUUT.AutomaticSeqFilename
				 }
				 else
				    strcpy(LocalFilename,"");         	 
	
				
			}
			//add1201
          nReturnStatus=ExecuteExternalProgram2(CurrSet->Items[CurrSet->nCurrentNum].SeqeditFilename,LocalFilename);//执行外部应用程序
		  if(nReturnStatus<0)
		  {
		  	 return -1;
		   };
      break;
    };
  return 0;
}

//主窗口回调函数：TIMER_ROCKET
int CVICALLBACK TimerRocketCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int H,L;//保存位移情况
  float fAngle;//保存角度数值
  
  switch (event) {
    case EVENT_TIMER_TICK:
      if(!nGameDispOn) 
      	break;//如果GAME没有显示，取消操作！
      if(nOnOffFlag==INCREASE){//显示轨迹
        GetCtrlAttribute(panel, MAINPANEL_PLANE, ATTR_LEFT, &nPlaneLeft);
        GetCtrlAttribute(panel, MAINPANEL_PLANE, ATTR_TOP, &nPlaneTop);
        if(nRemainSteps>0){
					L = (ZXCAuto.nPlaneLeftEnd - nPlaneLeft)/nRemainSteps;
					H = (ZXCAuto.nPlaneTopEnd  - nPlaneTop)/nRemainSteps;
					nPlaneLeft += L;
					nPlaneTop  += H;
        	};
        GetCtrlAttribute(panel, MAINPANEL_ROCKET, ATTR_TOP, &nRocketTop);
        GetCtrlAttribute(panel, MAINPANEL_ROCKET, ATTR_LEFT, &nRocketLeft);
        SetCtrlAttribute(panel, MAINPANEL_PLANE, ATTR_LEFT, nPlaneLeft);
        SetCtrlAttribute(panel, MAINPANEL_PLANE, ATTR_TOP, nPlaneTop);

        H = nRocketTop - nPlaneTop;
        L = nPlaneLeft - nRocketLeft;
        if(L==0)   
        	fAngle=90.0;
        else       
        	fAngle = atan((float)H/(float)L)*180.0/3.14159265;
        if(fAngle<0) fAngle += 180.0;
        if(fabs(fAngle-fOldAngle)>=7.5){
            fOldAngle = fAngle;
            SetCtrlIndex (panel, MAINPANEL_ROCKET, (int)(fAngle/7.5));
        	}
        if(nRemainSteps>0){
           nRocketStepX = L / nRemainSteps;
           nRocketStepY = H / nRemainSteps;
           nRemainSteps--;
        	}
        nRocketTop-=nRocketStepY;
        nRocketLeft+=nRocketStepX;
        SetCtrlAttribute(panel, MAINPANEL_ROCKET, ATTR_TOP, nRocketTop);
        SetCtrlAttribute(panel, MAINPANEL_ROCKET, ATTR_LEFT, nRocketLeft);
        nGameCounter ++;//GAME控制记数
        }
      else if(nOnOffFlag==DECREASE){//显示爆炸场面
        nGameCounter -=1;//GAME控制记数
        }
      else {//不显示任何内容
        nGameCounter --;//GAME控制记数
        };
      if(nGameCounter>=TOTAL_ROCKET_STEPS){//开始爆炸
        nOnOffFlag = DECREASE;
        SetCtrlAttribute (panel, MAINPANEL_EXPLODE, ATTR_LEFT,nRocketLeft);
        SetCtrlAttribute (panel, MAINPANEL_EXPLODE, ATTR_TOP,nRocketTop);
        SetCtrlAttribute (panel, MAINPANEL_EXPLODE, ATTR_VISIBLE, 1);//爆炸
        SetCtrlAttribute (panel, MAINPANEL_ROCKET, ATTR_VISIBLE, 0);
        SetCtrlAttribute (panel, MAINPANEL_PLANE, ATTR_VISIBLE, 0);
        nGameCounter=10;//设定重新记数，爆炸
        }
      else if(nGameCounter==-1){//关闭爆炸
        nOnOffFlag = NOP;
        SetCtrlAttribute (panel, MAINPANEL_EXPLODE, ATTR_VISIBLE, 0);//爆炸显示关闭
        }
      else if(nGameCounter<=-80){//开始显示轨迹
          GameInit();
        };
      break;
    };
  return 0;
}

//开关GAME TIMER
int TimerRocketOnOff(int on)
{
  if(!nGameDispOn) 
  	return 0;//如果GAME没有显示取消操作
  if(on){
    SetCtrlAttribute (nMainPanelHandle, MAINPANEL_TIMER_ROCKET, ATTR_ENABLED, 0);//1->0add20080710
    }
  else{
    SetCtrlAttribute (nMainPanelHandle, MAINPANEL_TIMER_ROCKET, ATTR_ENABLED, 0);
    };
  return(0);
}

//初始化GAME
void GameInit(void)
{
  ZXCAuto.PlaneMode = ((int)Random(1,10))%2;//LeftToRight,RightToLeft
  if(ZXCAuto.PlaneMode==RightToLeft){
    ZXCAuto.nPlaneType=(((int)Random(1,100))%7) + 7;
    ZXCAuto.nPlaneLeft=800;
    ZXCAuto.nPlaneTop =Random(0,50);
    ZXCAuto.nPlaneLeftEnd=Random(50,400);
    ZXCAuto.nPlaneTopEnd = Random(0,50);
    ZXCAuto.nRocketLeft  = (((int)Random(0,100))%3)*400;//导弹发射位置
    ZXCAuto.nRocketTop =600;
    }
  else {
    ZXCAuto.nPlaneType=(((int)Random(1,100))%7);
    ZXCAuto.nPlaneLeft=0;
    ZXCAuto.nPlaneTop =Random(0,50);
    ZXCAuto.nPlaneLeftEnd=Random(400,700);
    ZXCAuto.nPlaneTopEnd = Random(0,50);
    ZXCAuto.nRocketLeft  = (((int)Random(0,100))%3)*400;//导弹发射位置
    ZXCAuto.nRocketTop =600;
    };
  SetCtrlIndex (nMainPanelHandle, MAINPANEL_PLANE, ZXCAuto.nPlaneType);
  SetCtrlIndex (nMainPanelHandle, MAINPANEL_ROCKET, 12);  //垂直发射
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_PLANE, ATTR_LEFT, ZXCAuto.nPlaneLeft);
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_PLANE, ATTR_TOP, ZXCAuto.nPlaneTop);
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_ROCKET, ATTR_LEFT, ZXCAuto.nRocketLeft);
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_ROCKET, ATTR_TOP, ZXCAuto.nRocketTop);
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_ROCKET, ATTR_VISIBLE, 1);
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_PLANE,  ATTR_VISIBLE, 1);
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_EXPLODE, ATTR_VISIBLE, 0);
  nGameCounter=0;//GAME控制记数
  nOnOffFlag=INCREASE;//GAME轨迹显示开关
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_TIMER_ROCKET, ATTR_ENABLED, 1);
  nRemainSteps=TOTAL_ROCKET_STEPS;
  nRocketStepX=0;
  nRocketStepY=0;
  fOldAngle=-10000;
  return;
}

//停止GAME
void GameStop(void)
{
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_ROCKET, ATTR_VISIBLE, 0);
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_PLANE, ATTR_VISIBLE, 0);
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_EXPLODE, ATTR_VISIBLE, 0);
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_TIMER_ROCKET, ATTR_ENABLED, 0);
  return;
}

//操作平台控制选项处理
int DowithControlOptions(int panel)
{
  int nReturnStatus;//保存调用返回状态
  int nLocalPanelHandle;//临时窗口句柄
  
  nLocalPanelHandle = LoadPanel (panel, MainUirFilename, OPTIONS);
  if (nLocalPanelHandle < 0){
		ShowSystemErrorMsg(1,1,"不能分配内存！");
    return -1;
    };

	SetCtrlVal (nLocalPanelHandle, OPTIONS_CHECKBOX_SHUTDOWN,nShutDownOnoff);//退出后是否强制关机
	SetCtrlVal (nLocalPanelHandle, OPTIONS_RING_CHECKSTART,nCheckStartOnoff);//运行后身份核查方式
	SetCtrlVal (nLocalPanelHandle, OPTIONS_CHECKBOX_BIT,nBitStartOnoff);//运行后是否进行自检测

  //初始化控制选项面板
  nReturnStatus=InstallPopup(nLocalPanelHandle);
  if(nReturnStatus != 0){
		ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
    DiscardPanel (nLocalPanelHandle);
    return -1;
    };
  RunUserInterface();
  RemovePopup (0);
  return 0;
}

//主窗口回调函数：选项控制
int CVICALLBACK CommandButtonOptionsCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  
	switch (event) {
		case EVENT_COMMIT:
			MouseMoveConfigOff();//关闭鼠标移动显示
			
			nReturnStatus=DowithControlOptions(panel);//操作平台控制选项处理
		  if(nReturnStatus < 0){
				;
		    };
		  MouseMoveConfigOn();//打开鼠标移动显示
			break;
		}
	return 0;
}

//主窗口回调函数：演示启动
int CVICALLBACK CommandButtonDemoCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  switch (event){
    case EVENT_COMMIT:
      /*nGameDispOn=!nGameDispOn;
      if(nGameDispOn) 
      	GameInit();//初始化GAME
      else 
      	GameStop();*///add20080710
      break;
    }
  return 0;
}

//主窗口回调函数：注册处理
int CVICALLBACK CommandButtonRegisterCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  
  switch (event){
    case EVENT_COMMIT:
    	nReturnStatus=ForceRegKeyAutoRun(EXECUTE_SUBKEY,ExecuteFilename,SystemMsg);//强制注册自动运行的信息
		  if(nReturnStatus<0){
				ShowSystemErrorMsg(1,1,SystemMsg);//显示系统出错信息
		    return -1;
		    };
			sprintf(TempOutputBuf,"已经以原始路径注册了：%s=\"%s\"！",EXECUTE_SUBKEY,ExecuteFilename);
			GenericMessagePopup ("提示", TempOutputBuf, "确定(__O)", NULL, NULL, 0, 0, 0,
													 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
      break;
    }
  return 0;
}


//解决鼠标移动显示问题
int CVICALLBACK TimerMouseMoveCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  //int panelX,panelY;//保存鼠标位置数值
  //int nReturnPanelHandle;//保存返回的窗口控制句柄
  int i;//临时循环变量
  
  switch (event){
    case EVENT_TIMER_TICK:
     /* nReturnPanelHandle = GetActivePanel ();
      if(nReturnPanelHandle!=nMainPanelHandle) 
      	return 0;
      GetRelativeMouseState (nMainPanelHandle, 0,&panelX, &panelY, NULL, NULL, NULL);
      //寻找范围
      nCurrTipCounter=-1;
      for(i=0;i<MOUSEMOVETIPSNUM;i++){
        if((panelY>=MoveTips[i].top)&&(panelY<=(MoveTips[i].top+MoveTips[i].height))&&
        (panelX>=MoveTips[i].left)&&(panelX<=(MoveTips[i].left+MoveTips[i].width))){
          nCurrTipCounter=i;
          break;
          };
        };
      if(nCurrTipCounter!=-1){//找到匹配
        if(nCurrTipCounter!=nPrevTipCounter){//前后非同一个控件,需要进行处理！
          SetCtrlVal (nMainPanelHandle, MAINPANEL_TEXTMSG_MOUSEMOVETIP,MoveTips[nCurrTipCounter].message);
          if(nPrevTipCounter!=-1){//如果前面有显示，关闭之
            SetCtrlAttribute (nMainPanelHandle, MoveTips[nPrevTipCounter].control, ATTR_VISIBLE,0);//显示
            };
          SetCtrlAttribute (nMainPanelHandle, MoveTips[nCurrTipCounter].control, ATTR_HEIGHT,MoveTips[nCurrTipCounter].height);
          SetCtrlAttribute (nMainPanelHandle, MoveTips[nCurrTipCounter].control, ATTR_WIDTH,MoveTips[nCurrTipCounter].width);
          SetCtrlAttribute (nMainPanelHandle, MoveTips[nCurrTipCounter].control, ATTR_TOP,MoveTips[nCurrTipCounter].top);
          SetCtrlAttribute (nMainPanelHandle, MoveTips[nCurrTipCounter].control, ATTR_LEFT,MoveTips[nCurrTipCounter].left);
          //SetCtrlAttribute (nMainPanelHandle, MoveTips[nCurrTipCounter].control, ATTR_VISIBLE,1);//显示
          nPrevTipCounter=nCurrTipCounter;//记忆当前显示内容信息
          nMoveTipDisplayOn=1;//显示提示标志
          SetMouseCursor (VAL_POINTING_FINGER_CURSOR);
          }
        else{//先后同一个控件，不予处理
//          char TempBuf[256];
  //        int Hours,Minutes,Seconds;
    //      GetSystemTime (&Hours, &Minutes, &Seconds);
      //    sprintf (TempBuf,"%02d:%02d:%02d,%s",Hours,Minutes,Seconds,MoveTips[nCurrTipCounter].message);
        //  SetCtrlVal (nMainPanelHandle, MAINPANEL_TEXTMSG_MOUSEMOVETIP,TempBuf);
          };
        }
      else{//不在需要显示的范围内，不显示
        if(nMoveTipDisplayOn!=0){//如果有显示，撤消之，清除显示痕迹
          SetCtrlAttribute (nMainPanelHandle, MoveTips[nPrevTipCounter].control, ATTR_VISIBLE,0);//显示
          SetCtrlVal (nMainPanelHandle, MAINPANEL_TEXTMSG_MOUSEMOVETIP, "");
          nPrevTipCounter=-1;//保存无效
          nMoveTipDisplayOn=0;//显示标志清
          SetMouseCursor (VAL_DEFAULT_CURSOR);//设置鼠标形状
          };
        }; */
      break;
    };
  return 0;
}

//解决鼠标移动显示问题
/*int CVICALLBACK TimerMouseMoveCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int panelX,panelY;//保存鼠标位置数值
  int nReturnPanelHandle;//保存返回的窗口控制句柄
  int i;//临时循环变量
  
  switch (event){
    case EVENT_TIMER_TICK:
      nReturnPanelHandle = GetActivePanel ();
      if(nReturnPanelHandle!=nMainPanelHandle) 
      	return 0;
      GetRelativeMouseState (nMainPanelHandle, 0,&panelX, &panelY, NULL, NULL, NULL);
      //寻找范围
      nCurrTipCounter=-1;
      for(i=0;i<MOUSEMOVETIPSNUM;i++){
        if((panelY>=MoveTips[i].top)&&(panelY<=(MoveTips[i].top+MoveTips[i].height))&&
        (panelX>=MoveTips[i].left)&&(panelX<=(MoveTips[i].left+MoveTips[i].width))){
          nCurrTipCounter=i;
          break;
          };
        };
      if(nCurrTipCounter!=-1){//找到匹配
        if(nCurrTipCounter!=nPrevTipCounter){//前后非同一个控件,需要进行处理！
          SetCtrlVal (nMainPanelHandle, MAINPANEL_TEXTMSG_MOUSEMOVETIP,MoveTips[nCurrTipCounter].message);
          if(nPrevTipCounter!=-1){//如果前面有显示，关闭之
            SetCtrlAttribute (nMainPanelHandle, MoveTips[nPrevTipCounter].control, ATTR_VISIBLE,0);//显示
            };
          SetCtrlAttribute (nMainPanelHandle, MoveTips[nCurrTipCounter].control, ATTR_HEIGHT,MoveTips[nCurrTipCounter].height);
          SetCtrlAttribute (nMainPanelHandle, MoveTips[nCurrTipCounter].control, ATTR_WIDTH,MoveTips[nCurrTipCounter].width);
          SetCtrlAttribute (nMainPanelHandle, MoveTips[nCurrTipCounter].control, ATTR_TOP,MoveTips[nCurrTipCounter].top);
          SetCtrlAttribute (nMainPanelHandle, MoveTips[nCurrTipCounter].control, ATTR_LEFT,MoveTips[nCurrTipCounter].left);
          SetCtrlAttribute (nMainPanelHandle, MoveTips[nCurrTipCounter].control, ATTR_VISIBLE,1);//显示
          nPrevTipCounter=nCurrTipCounter;//记忆当前显示内容信息
          nMoveTipDisplayOn=1;//显示提示标志
          SetMouseCursor (VAL_POINTING_FINGER_CURSOR);
          }
        else{//先后同一个控件，不予处理
//          char TempBuf[256];
  //        int Hours,Minutes,Seconds;
    //      GetSystemTime (&Hours, &Minutes, &Seconds);
      //    sprintf (TempBuf,"%02d:%02d:%02d,%s",Hours,Minutes,Seconds,MoveTips[nCurrTipCounter].message);
        //  SetCtrlVal (nMainPanelHandle, MAINPANEL_TEXTMSG_MOUSEMOVETIP,TempBuf);
          };
        }
      else{//不在需要显示的范围内，不显示
        if(nMoveTipDisplayOn!=0){//如果有显示，撤消之，清除显示痕迹
          SetCtrlAttribute (nMainPanelHandle, MoveTips[nPrevTipCounter].control, ATTR_VISIBLE,0);//显示
          SetCtrlVal (nMainPanelHandle, MAINPANEL_TEXTMSG_MOUSEMOVETIP, "");
          nPrevTipCounter=-1;//保存无效
          nMoveTipDisplayOn=0;//显示标志清
          SetMouseCursor (VAL_DEFAULT_CURSOR);//设置鼠标形状
          };
        }; 
      break;
    };
  return 0;
}*/

//关闭鼠标移动显示
int MouseMoveConfigOff(void)
{
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_TIMER_MOUSEMOVE,ATTR_ENABLED, 0);//关闭计数器
  SetCtrlVal (nMainPanelHandle, MAINPANEL_TEXTMSG_MOUSEMOVETIP, "");//清除显示提示
  SetMouseCursor (VAL_DEFAULT_CURSOR);
  return 0;
}

//打开鼠标移动显示
int MouseMoveConfigOn(void)
{
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_TIMER_MOUSEMOVE,ATTR_ENABLED, 1);//打开计数器
  return 0;
}
//初始化MOUSEMOVE
int MouseMoveInit(void)
{
  int i;//临时循环变量
  int nReturnStatus;//保存调用返回状态
  
  for(i=0;i<MOUSEMOVETIPSNUM;i++){
    nReturnStatus = GetCtrlBoundingRect (nMainPanelHandle,
                                        MoveTips[i].control, &MoveTips[i].top,
                                        &MoveTips[i].left, &MoveTips[i].height, &MoveTips[i].width);
    if(nReturnStatus!=0) return -1;
    };
  SetCtrlAttribute (nMainPanelHandle, MAINPANEL_TIMER_MOUSEMOVE,ATTR_ENABLED, 1);//打开计数器
  SetCtrlVal (nMainPanelHandle, MAINPANEL_TEXTMSG_MOUSEMOVETIP, "");//清除显示提示
  nCurrTipCounter=nPrevTipCounter=-1;
  nMoveTipDisplayOn=0;
  SetMouseCursor (VAL_DEFAULT_CURSOR);
  return 0;
}

//系统执行功能前处理
int SystemModeControl(SYSTEMMODE mode)
{
  if(SystemMode==MODENONE){//没有执行任何功能
    SystemMode=mode;//赋予新值
    return 0;
    };
  switch(SystemMode){
    case MODESYSMAKE://系统搭建特殊处理
      //DisplayPanel(SysMakePanelHandle);
      if(SystemMode!=mode){//需要提示
				ShowSystemErrorMsg(1,1,"请按先退出当前正在运行的系统搭建软件！");
        };
      break;
    case MODESEQEDIT://测试序列特殊处理
      //DisplayPanel(SeqEditPanelHandle);
      if(SystemMode!=mode){//需要提示
				ShowSystemErrorMsg(1,1,"请按先退出当前正在运行的序列生成软件！");
        };
      break;
    case MODEDEBUG://测试序列特殊处理
      //DisplayPanel(DebugPanelHandle);
      if(SystemMode!=mode){//需要提示
				ShowSystemErrorMsg(1,1,"请按先退出当前正在运行的调试功能软件！");
        };
      break;
    case MODEAUTOMEAS://自动检测特殊处理
      //DisplayPanel(MeasPanelHandle);
      if(SystemMode!=mode){//需要提示
				ShowSystemErrorMsg(1,1,"请按先退出当前正在运行的自动检测软件！");
        };
      break;
    case MODECAL://系统校准
      //DisplayPanel(intPanelCalibrate);
      if(SystemMode!=mode){//需要提示
      	ShowSystemErrorMsg(1,1,"请按先退出当前正在运行的系统校准软件！");
        };
      break;
    case MODEDATA://分析处理
      //DisplayPanel(panPrint);
      if(SystemMode!=mode){//需要提示
				ShowSystemErrorMsg(1,1,"请按先退出当前正在运行的分析处理软件！");
        };
      break;
    };
  return -1;
}

//处理操作平台的用户管理
int DowithUsersManage(int panel)
{
  int num;//临时循环变量
  int nReturnStatus;//保存调用返回状态
  int nLocalPanelHandle;//临时窗口句柄
  
	nReturnStatus=CheckUsernameAndPassword(MainUirFilename,"再次身份核查");//检查用户名称与口令:0,非法；1,合法；<0，错误。
	if(nReturnStatus<0){//有错误产生，已经处理了显示消息
		return -1;
		}
	else if(nReturnStatus==0){//取消了
		return -1;
		};
  
  //如果当前用户没有专家级用户权限，需要进行提示并返回
  if(CurrentUser.nLevel<=1){
		sprintf(SystemMsg,"用户〖%s〗，您不具备用户权限管理的操作权限！",CurrentUser.Username);
		ShowSystemErrorMsg(1,1,SystemMsg);
		return -1;
  	};
  
  nLocalPanelHandle = LoadPanel (panel, MainUirFilename, M_USERS);
  if (nLocalPanelHandle < 0){
		ShowSystemErrorMsg(1,1,"不能分配内存！");
    return -1;
    };
  
  SetCtrlVal (nLocalPanelHandle, M_USERS_NUMERIC_CURRENT, LoginCheck.nCurrentNum);
  SetCtrlVal (nLocalPanelHandle, M_USERS_NUMERIC_TOTAL, LoginCheck.nTotalNum);
  ClearListCtrl (nLocalPanelHandle, M_USERS_LISTBOX_LIST);//清除已有列表内容
  for(num=0;num<LoginCheck.nTotalNum;num++){
    CurrentUser=LoginCheck.Users[num];
    GetUserDisplayMsg(&CurrentUser,SystemMsg);//获取用户显示信息
    InsertListItem (nLocalPanelHandle, M_USERS_LISTBOX_LIST, -1, SystemMsg, num);
    };

  SetActiveCtrl (nLocalPanelHandle, M_USERS_LISTBOX_LIST);
  SetCtrlIndex (nLocalPanelHandle, M_USERS_LISTBOX_LIST,LoginCheck.nCurrentNum);//当前位置

	LoginCheckBak=LoginCheck;//进行备份
  
  //初始化仪器管理面板
  nReturnStatus=InstallPopup(nLocalPanelHandle);
  if(nReturnStatus != 0){
		ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
		DiscardPanel (nLocalPanelHandle);
    };
  RunUserInterface();
  RemovePopup (0);
  return 0;
}

//主窗口回调函数：用户权限管理按钮
int CVICALLBACK CommandButtonMUsersgCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  
	switch (event) {
		case EVENT_COMMIT:
			MouseMoveConfigOff();//关闭鼠标移动显示
			nReturnStatus=DowithUsersManage(panel);//处理操作平台的用户管理
			if(nReturnStatus<0){//有错误产生，已经处理了显示消息
				;
				};
		  MouseMoveConfigOn();//打开鼠标移动显示
			break;
		};
	return 0;
}

/*
装入模块的状态信息
原则：1，如果出错，按照系统缺省值进行处理！
      2，顺序很重要，一定要与保存时的匹配！
*/
int LoadMainControlStatus(void)
{
  FILE *fpr;//保存读文件指针
  int nReturnStatus;//保存调用返回状态
	char LocalFilename[MAX_PATHNAME_LEN];//保存临时文件路径
  
  sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,MAININITFILENAME);
  fpr=fopen(LocalFilename,"rb");//打开配置文件。
  if(fpr==NULL){
    //sprintf(SystemMsg,"不能够打开配置文件〖%s〗！",LocalFilename);
		//ShowSystemErrorMsg(1,1,SystemMsg);
		
    nGameDispOn=0;//GAME是否显示开关
    ManageItems=ManageItemsBak;//子系统管理
    nShutDownOnoff=0;//退出后是否强制关机
    nCheckStartOnoff=0;//运行后身份核查方式
    nBitStartOnoff=0;//运行后是否进行自检测
		
		//wpw2010 add begin
		CurrSet=&ManageItems; //wpw2010
		SetDefaultMetricInfos();//设置缺省的计量信息 
	  SetCtrlVal(nMainPanelHandle, MAINPANEL_TEXTMSG_TITLE,"航天自动化射频检测系统");//add20071108
	  LoadLoginCheckInfos();//装入用户权限配置文件

    LoadTimeSeqModuleStatus();//装入时间序列模块的状态参数
		//wpw2010 add end

    return -1;
    };
  nReturnStatus=fread(&nGameDispOn,sizeof(nGameDispOn),1,fpr);
  if(nReturnStatus!=1) 
  	nGameDispOn=0;//GAME是否显示开关

  nReturnStatus = fread(&ManageItems , sizeof(ItemsDataStruct), 1, fpr);
  if(nReturnStatus!=1){
  	ManageItems=ManageItemsBak;//子系统管理
    };
  
  nReturnStatus=fread(&nShutDownOnoff,sizeof(nShutDownOnoff),1,fpr);
  if(nReturnStatus!=1){
    nShutDownOnoff=0;//退出后是否强制关机
    };
  nReturnStatus=fread(&nCheckStartOnoff,sizeof(nCheckStartOnoff),1,fpr);
  if(nReturnStatus!=1){
    nCheckStartOnoff=0;//运行后身份核查方式
    };
  nReturnStatus=fread(&nBitStartOnoff,sizeof(nBitStartOnoff),1,fpr);
  if(nReturnStatus!=1){
    nBitStartOnoff=0;//运行后是否进行自检测
    };
  nReturnStatus = fread(&MetricInfos, sizeof(METRICINFOS), 1, fpr);//用户计量信息
  if(nReturnStatus!=1){
		SetDefaultMetricInfos();//设置缺省的计量信息
    };
  
	fclose(fpr);
	
  /*if(nGameDispOn){//需要显示GAME
    GameInit();//初始化GAME
    };*///add20080710
	
	CurrSet=&ManageItems;
  if(CurrSet->nCurrentNum<0){
  	CurrSet->nCurrentNum=0;
  	}
  else if(CurrSet->nCurrentNum>=MAXITEMSNUM){
  	CurrSet->nCurrentNum=MAXITEMSNUM-1;
  	};
	//SetCtrlVal(nMainPanelHandle, MAINPANEL_TEXTMSG_TITLE,CurrSet->Items[CurrSet->nCurrentNum].Name);
	SetCtrlVal(nMainPanelHandle, MAINPANEL_TEXTMSG_TITLE,"航天自动化射频检测系统");//add20071108
	LoadLoginCheckInfos();//装入用户权限配置文件
  LoadTimeSeqModuleStatus();//装入时间序列模块的状态参数
	return 0;
}

//设置缺省的计量信息
void SetDefaultMetricInfos(void)
{
	strcpy(MetricInfos.ArmyName,"中国空间研究院西安分院");
	strcpy(MetricInfos.PlaneNum,"001");
	strcpy(MetricInfos.UUTTitle,"001");
	strcpy(MetricInfos.UUTSerialNum,"001");
	strcpy(MetricInfos.Username,"");
	strcpy(MetricInfos.Date,"2010年7月7日");
	strcpy(MetricInfos.Place,"环境试验室");
	MetricInfos.Temperature = 20.0;
	MetricInfos.Humidity = 50.0;
	//strcpy(MetricInfos.Temperature,"20℃");
	//strcpy(MetricInfos.Humidity,"50‰");
	return;
}

//功能：保存模块状态信息
int SaveMainControlStatus(void)
{
  FILE *fpw;//保存写文件指针
  int nReturnStatus;//保存调用返回状态
	char LocalFilename[MAX_PATHNAME_LEN];//保存临时文件路径
	
	SaveTimeSeqModuleStatus();//保存时间序列模块的状态参数
  sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,MAININITFILENAME);
  fpw=fopen(LocalFilename,"wb");
  if(fpw==NULL){
    sprintf(SystemMsg,"不能够打开配置文件〖%s〗！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
    return -1;
    };
  nReturnStatus = fwrite(&nGameDispOn, sizeof(nGameDispOn), 1, fpw);//GAME是否显示开关
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"不能保存系统设置到文件〖%s〗！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(fpw);
    return -1;
    };
  nReturnStatus = fwrite(&ManageItems , sizeof(ItemsDataStruct), 1, fpw);//子系统管理
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"不能保存系统设置到文件〖%s〗！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(fpw);
    return -1;
    };
  nReturnStatus = fwrite(&nShutDownOnoff, sizeof(nShutDownOnoff), 1, fpw);//退出后是否强制关机
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"不能保存系统设置到文件〖%s〗！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(fpw);
    return -1;
    };
    
  nReturnStatus = fwrite(&nCheckStartOnoff, sizeof(nCheckStartOnoff), 1, fpw);//运行后身份核查方式
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"不能保存系统设置到文件〖%s〗！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(fpw);
    return -1;
    };
  
  nReturnStatus = fwrite(&nBitStartOnoff, sizeof(nBitStartOnoff), 1, fpw);//运行后是否进行自检测
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"不能保存系统设置到文件〖%s〗！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(fpw);
    return -1;
    };

  nReturnStatus = fwrite(&MetricInfos, sizeof(METRICINFOS), 1, fpw);//用户计量信息
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"不能保存系统设置到文件〖%s〗！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(fpw);
    return -1;
    };

  fclose(fpw);
  return 0;
}

//子系统标题管理
int ManageSubSystemTitles(int panel)
{
  int num;//保存临时循环变量
  int nReturnStatus;//保存调用返回状态
  int nLocalPanelHandle;//临时窗口句柄
  
	nReturnStatus=CheckUsernameAndPassword(MainUirFilename,"再次身份核查");//检查用户名称与口令:0,非法；1,合法；<0，错误。
	if(nReturnStatus<0){//有错误产生，已经处理了显示消息
		return -1;
		}
	else if(nReturnStatus==0){//取消了
		return -1;
		};

  //如果当前用户没有管理员权限，需要进行提示并返回
  if(CurrentUser.nLevel==0){
		sprintf(SystemMsg,"用户〖%s〗，您不具备子系统管理的操作权限！",CurrentUser.Username);
		ShowSystemErrorMsg(1,1,SystemMsg);
		return -1;
  	};
  nLocalPanelHandle = LoadPanel (panel, MainUirFilename, MANAGE);
  if (nLocalPanelHandle < 0){
		ShowSystemErrorMsg(1,1,"不能分配内存！");
    return -1;
    };
	CurrSet=&ManageItems;
	ManageItemsBak=ManageItems;//备份
  SetCtrlVal (nLocalPanelHandle, MANAGE_NUMERIC_TOTAL, CurrSet->nTotalNum);
  SetCtrlVal (nLocalPanelHandle, MANAGE_NUMERIC_CURRENT, CurrSet->nCurrentNum);
  ClearListCtrl (nLocalPanelHandle, MANAGE_LISTBOX_LIST);//清除已有列表内容
  for(num=0;num<CurrSet->nTotalNum;num++){
    sprintf(SystemMsg,"%s",CurrSet->Items[num].Name);
    InsertListItem (nLocalPanelHandle, MANAGE_LISTBOX_LIST, -1, SystemMsg, num);
    };

  SetActiveCtrl (nLocalPanelHandle, MANAGE_LISTBOX_LIST);
  SetCtrlIndex (nLocalPanelHandle, MANAGE_LISTBOX_LIST,CurrSet->nCurrentNum);//当前位置

  //初始化仪器管理面板
  nReturnStatus=InstallPopup(nLocalPanelHandle);
  if(nReturnStatus == 0){
    RunUserInterface();
    RemovePopup (0);
    return 0;
    };
	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
  DiscardPanel (nLocalPanelHandle);
  return -1;
}

//主窗口回调函数：子系统管理按钮
int CVICALLBACK MainPanelTextmsgTitleCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  
	switch (event) {
		case EVENT_LEFT_DOUBLE_CLICK:
			nReturnStatus=ManageSubSystemTitles(panel);//子系统标题管理
			if(nReturnStatus<0){//有错误产生，已经处理了显示消息
				return -1;
				};
			break;
		};
	return 0;
}

//子测试系统管理窗口回调函数：确定按钮
int CVICALLBACK ManagePanelOKCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
	
	switch (event) {
		case EVENT_COMMIT:
			//nReturnStatus = DisplayImageFile (nMainPanelHandle, MAINPANEL_PICTURE_TITLE,CurrSet->Items[CurrSet->nCurrentNum].SeqeditFilename);
			//nReturnStatus = SetCtrlVal(nMainPanelHandle, MAINPANEL_TEXTMSG_TITLE_2,CurrSet->Items[CurrSet->nCurrentNum].Name);
      if(CurrSet->nCurrentNum<0||CurrSet->nCurrentNum>=CurrSet->nTotalNum){
				ShowSystemErrorMsg(1,1,"请至少添加一个测试子系统！");
      	return -1;
      	};
			nReturnStatus = SetCtrlVal(nMainPanelHandle, MAINPANEL_TEXTMSG_TITLE,CurrSet->Items[CurrSet->nCurrentNum].Name);
			if(nReturnStatus<0){
				ShowSystemErrorMsg(1,1,"调整子系统标题出现了错误！");
				return -1;
				};
			QuitUserInterface(0);
			break;
		}
	return 0;
}

//子测试系统管理窗口回调函数：取消按钮
int CVICALLBACK ManagePanelCancelCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			ManageItems=ManageItemsBak;//恢复备份
			QuitUserInterface(0);
			break;
		};
	return 0;
}

//子测试系统管理窗口回调函数：编辑按钮
int CVICALLBACK ManagePanelEditCBCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nValue;//保存当前仪器号
  int nLocalPanelHandle;//保存当前仪器编辑窗口句柄
  int nReturnStatus;//保存返回状态
  int nLEDOnColor;//开关打开时的颜色设置
  
  switch (event) {
    case EVENT_COMMIT:
      GetCtrlIndex (panel, MANAGE_LISTBOX_LIST, &nValue);
      if(nValue<0||nValue>=CurrSet->nTotalNum) 
      	return -1;
      CurrSet->nCurrentNum=nValue;//当前编号
      SetCtrlVal (panel, MANAGE_NUMERIC_CURRENT, CurrSet->nCurrentNum);
      
      nLocalPanelHandle = LoadPanel (panel,MainUirFilename, ITEMINFO);
      if(nLocalPanelHandle < 0){
      	ShowSystemErrorMsg(1,1,"仪器信息编辑面板失败！");//显示系统出错信息
        return -1;
        };
      
      //显示当前信息
		  sprintf(SystemMsg,"子系统调用信息编辑【%s】",CurrSet->Items[nValue].Name);
		  SetPanelAttribute(nLocalPanelHandle,ATTR_TITLE,SystemMsg);
		  nLEDOnColor=VAL_DK_GREEN;

      SetCtrlVal (nLocalPanelHandle,ITEMINFO_STRING_NAME,CurrSet->Items[nValue].Name);
      SetCtrlVal (nLocalPanelHandle,ITEMINFO_STRING_SYSMAKEFILE,CurrSet->Items[nValue].SysmakeFilename);
			SetCtrlAttribute (nLocalPanelHandle,ITEMINFO_LED_SYSMAKE, ATTR_CTRL_VAL,CurrSet->Items[nValue].nSysmakeEnabled);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_LED_SYSMAKE, ATTR_ON_COLOR, nLEDOnColor);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_STRING_SYSMAKEFILE, ATTR_DIMMED,!CurrSet->Items[nValue].nSysmakeEnabled);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_CB_SYSMAKEFILE, ATTR_DIMMED,!CurrSet->Items[nValue].nSysmakeEnabled);
			
      SetCtrlVal (nLocalPanelHandle,ITEMINFO_STRING_SEQEDITFILE,CurrSet->Items[nValue].SeqeditFilename);
			SetCtrlAttribute (nLocalPanelHandle,ITEMINFO_LED_SEQEDIT, ATTR_CTRL_VAL,CurrSet->Items[nValue].nSeqeditEnabled);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_LED_SEQEDIT, ATTR_ON_COLOR, nLEDOnColor);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_STRING_SEQEDITFILE, ATTR_DIMMED,!CurrSet->Items[nValue].nSeqeditEnabled);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_CB_SEQEDITFILE, ATTR_DIMMED,!CurrSet->Items[nValue].nSeqeditEnabled);

      SetCtrlVal (nLocalPanelHandle,ITEMINFO_STRING_SYSCALFILE,CurrSet->Items[nValue].SyscalFilename);
			SetCtrlAttribute (nLocalPanelHandle,ITEMINFO_LED_SYSCAL, ATTR_CTRL_VAL,CurrSet->Items[nValue].nSyscalEnabled);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_LED_SYSCAL, ATTR_ON_COLOR, nLEDOnColor);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_STRING_SYSCALFILE, ATTR_DIMMED,!CurrSet->Items[nValue].nSyscalEnabled);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_CB_SYSCALFILE, ATTR_DIMMED,!CurrSet->Items[nValue].nSyscalEnabled);

      SetCtrlVal (nLocalPanelHandle,ITEMINFO_STRING_AUTOCHECKFILE,CurrSet->Items[nValue].AutomeasFilename);
			SetCtrlAttribute (nLocalPanelHandle,ITEMINFO_LED_AUTOCHECK, ATTR_CTRL_VAL,CurrSet->Items[nValue].nAutomeasEnabled);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_LED_AUTOCHECK, ATTR_ON_COLOR, nLEDOnColor);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_STRING_AUTOCHECKFILE, ATTR_DIMMED,!CurrSet->Items[nValue].nAutomeasEnabled);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_CB_AUTOCHECKFILE, ATTR_DIMMED,!CurrSet->Items[nValue].nAutomeasEnabled);
      
      SetCtrlVal (nLocalPanelHandle,ITEMINFO_STRING_DATAANAFILE,CurrSet->Items[nValue].DataanaFilename);
			SetCtrlAttribute (nLocalPanelHandle,ITEMINFO_LED_DATAANA, ATTR_CTRL_VAL,CurrSet->Items[nValue].nDataanaEnabled);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_LED_DATAANA, ATTR_ON_COLOR, nLEDOnColor);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_STRING_DATAANAFILE, ATTR_DIMMED,!CurrSet->Items[nValue].nDataanaEnabled);
			SetCtrlAttribute (nLocalPanelHandle, ITEMINFO_CB_DATAANAFILE, ATTR_DIMMED,!CurrSet->Items[nValue].nDataanaEnabled);
      
      //显示编辑窗口
		  nReturnStatus=InstallPopup(nLocalPanelHandle);
		  if(nReturnStatus == 0){
        RunUserInterface();
        RemovePopup (0);
        //刷新显示
        ReplaceListItem (panel, MANAGE_LISTBOX_LIST, nValue,CurrSet->Items[nValue].Name,nValue);
        }
      else{
				ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
        DiscardPanel (nLocalPanelHandle);
		    };
      break;
    }
  return 0;
}

//子测试系统管理窗口回调函数：上移按钮
int CVICALLBACK ManagePanelUpCBCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  struct oneitem localitem;//保存临时项目信息
  int nValue;//保存列表的当前索引
  
  switch (event) {
    case EVENT_COMMIT:
      GetCtrlIndex (panel, MANAGE_LISTBOX_LIST, &nValue);
      if(nValue<=0){
				ShowSystemErrorMsg(1,1,"已经到顶部了！");
        return 0;
        };
      localitem=CurrSet->Items[nValue];
      CurrSet->Items[nValue]=CurrSet->Items[nValue-1];
      CurrSet->Items[nValue-1]=localitem;
      CurrSet->nCurrentNum=nValue-1;

      ReplaceListItem (panel, MANAGE_LISTBOX_LIST, nValue,CurrSet->Items[nValue].Name,nValue);
      ReplaceListItem (panel, MANAGE_LISTBOX_LIST, nValue-1,CurrSet->Items[nValue-1].Name,nValue-1);
      
      //处理当前号码
      SetCtrlVal (panel, MANAGE_NUMERIC_CURRENT, CurrSet->nCurrentNum);
      SetCtrlIndex (panel, MANAGE_LISTBOX_LIST,CurrSet->nCurrentNum);
			SetActiveCtrl (panel,MANAGE_LISTBOX_LIST);
      break;
    }
  return 0;
}

//子测试系统管理窗口回调函数：下移按钮，移动当前项到下一个位置
int CVICALLBACK ManagePanelDownCBCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  struct oneitem localitem;//保存临时项目信息
  int nValue;//保存列表的当前索引
  
  switch (event) {
    case EVENT_COMMIT:
      GetCtrlIndex (panel, MANAGE_LISTBOX_LIST, &nValue);
      if(nValue==(CurrSet->nTotalNum-1)) {
				ShowSystemErrorMsg(1,1,"已经到末尾了！");
        return 0;
        };
        
      localitem=CurrSet->Items[nValue];
      CurrSet->Items[nValue]=CurrSet->Items[nValue+1];
      CurrSet->Items[nValue+1]=localitem;
      CurrSet->nCurrentNum=nValue+1;
      
      ReplaceListItem (panel, MANAGE_LISTBOX_LIST, nValue,CurrSet->Items[nValue].Name,nValue);
      ReplaceListItem (panel, MANAGE_LISTBOX_LIST, nValue+1,CurrSet->Items[nValue+1].Name,nValue+1);
      
      //处理当前号码
      SetCtrlVal (panel, MANAGE_NUMERIC_CURRENT, CurrSet->nCurrentNum);
      SetCtrlIndex (panel, MANAGE_LISTBOX_LIST, CurrSet->nCurrentNum);
			SetActiveCtrl (panel,MANAGE_LISTBOX_LIST);
      break;
    };
  return 0;
}

//子测试系统管理窗口回调函数：添加一个列表项到所有列表项的后面,并选中
int CVICALLBACK ManagePanelAppendCBCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  switch (event) {
    case EVENT_COMMIT:
      if(CurrSet->nTotalNum>=MAXITEMSNUM) {
				ShowSystemErrorMsg(1,1,"测试子系统数目太多了！");
        return -1;
        };
      if(CurrSet->nTotalNum<0){//预防错误
      	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	return -1;
      	};
			BlankItemSystem(CurrSet,CurrSet->nTotalNum);//清空新添加的子测试系统
      sprintf(SystemMsg,"%s",CurrSet->Items[CurrSet->nTotalNum].Name);
      InsertListItem (panel, MANAGE_LISTBOX_LIST, -1, SystemMsg, CurrSet->nTotalNum);
      CurrSet->nTotalNum++;
      CurrSet->nCurrentNum=CurrSet->nTotalNum-1;
      
      SetCtrlVal (panel, MANAGE_NUMERIC_TOTAL, CurrSet->nTotalNum);
      SetCtrlVal (panel, MANAGE_NUMERIC_CURRENT, CurrSet->nCurrentNum);
      SetCtrlIndex (panel, MANAGE_LISTBOX_LIST,CurrSet->nCurrentNum);
			SetActiveCtrl (panel,MANAGE_LISTBOX_LIST);
      break;
    }
  return 0;
}

//子测试系统管理窗口回调函数：插入一个列表项到当前列表项的前面
int CVICALLBACK ManagePanelInsertCBCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int i;//保存临时循环变量
  int nIndex;//当前索引位置
  
  switch (event) {
    case EVENT_COMMIT:
      if(CurrSet->nTotalNum>=MAXITEMSNUM){
				ShowSystemErrorMsg(1,1,"测试子系统数目太多了！");
        return -1;
        };
      if(CurrSet->nTotalNum<0){//预防错误
      	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	return -1;
      	};

      GetCtrlIndex (panel, MANAGE_LISTBOX_LIST, &nIndex);

      if(nIndex<-1||nIndex>=CurrSet->nTotalNum){//出现错误
				ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	return -1;
      	}
      else if(nIndex==-1){//为空
				CurrSet->nTotalNum=1;
				CurrSet->nCurrentNum=0;
      	BlankItemSystem(CurrSet,0);//清空新添加的子测试系统
				InsertListItem (panel, MANAGE_LISTBOX_LIST, 0,CurrSet->Items[0].Name, 0);
      	}
      else{//有内容
				for(i=CurrSet->nTotalNum;i>nIndex;i--){//移位
					CurrSet->Items[i]=CurrSet->Items[i-1];
					};
      	BlankItemSystem(CurrSet,nIndex);//清空新添加的子测试系统
				CurrSet->nTotalNum++;
				CurrSet->nCurrentNum=nIndex+1;
				InsertListItem (panel, MANAGE_LISTBOX_LIST, nIndex,CurrSet->Items[nIndex].Name, nIndex);
				};
      SetCtrlVal (panel, MANAGE_NUMERIC_TOTAL, CurrSet->nTotalNum);
      SetCtrlVal (panel, MANAGE_NUMERIC_CURRENT, CurrSet->nCurrentNum);
			SetActiveCtrl (panel,MANAGE_LISTBOX_LIST);
      break;
    }
  return 0;
}

//子测试系统管理窗口回调函数：添加一个列表项到当前列表项的后面
int CVICALLBACK ManagePanelDeleteCBCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nValue;//保存列表的当前索引
  int num;//保存临时循环变量
	int nReturnStatus;//保存调用返回状态
  
  switch (event) {
    case EVENT_COMMIT:
      if(CurrSet->nTotalNum==0) {
				ShowSystemErrorMsg(1,1,"测试子系统列表已经为空了！");
        return -1;
        };
      GetCtrlIndex (panel, MANAGE_LISTBOX_LIST, &nValue);
		  sprintf (SystemMsg, "真的要删除子系统项【%s】吗？", CurrSet->Items[nValue].Name);
			nReturnStatus = GenericMessagePopup ("询问", SystemMsg, "是(__Y)", "否(__N)", "", 0, 0, 0,
																					 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1,
																					 VAL_GENERIC_POPUP_BTN2);
		  
		  if(nReturnStatus!=VAL_GENERIC_POPUP_BTN1) break;
      
      //删除当前项
      DeleteListItem (panel, MANAGE_LISTBOX_LIST, nValue, 1);
      if(nValue==(CurrSet->nTotalNum-1)) {//最后一个,直接删除
        CurrSet->nCurrentNum=nValue-1;
        }
      else{//后面还有，则前移
        for(num=nValue;num<(CurrSet->nTotalNum-1);num++){
          CurrSet->Items[num]=CurrSet->Items[num+1];
          };
        CurrSet->nCurrentNum=nValue;
        };
      CurrSet->nTotalNum--;
      
      SetCtrlVal (panel, MANAGE_NUMERIC_TOTAL, CurrSet->nTotalNum);
      SetCtrlVal (panel, MANAGE_NUMERIC_CURRENT, CurrSet->nCurrentNum);
			SetActiveCtrl (panel,MANAGE_LISTBOX_LIST);
      break;
    };
  return 0;
}

//子测试系统管理窗口回调函数：清空按钮
int CVICALLBACK ManagePanelClearCBCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存返回状态
  
  switch (event) {
    case EVENT_COMMIT:
      if(CurrSet->nTotalNum==0){
        ShowSystemErrorMsg(1,1,"当前测试子系统设备列表已经为空了！");
        return 0;
        };
			nReturnStatus = GenericMessagePopup ("提示", "您真地要删除所有的子系统信息吗？", "是(__Y)",
																					 "否(__N)", "", 0, 0, 0, VAL_GENERIC_POPUP_BTN1,
																					 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN2);
			
			if(nReturnStatus==VAL_GENERIC_POPUP_BTN2){//否
				return 0;
				};
	      
      CurrSet->nTotalNum=0;
      CurrSet->nCurrentNum=-1;
      
      ClearListCtrl (panel,MANAGE_LISTBOX_LIST);
      SetCtrlVal (panel, MANAGE_NUMERIC_TOTAL, CurrSet->nTotalNum);
      SetCtrlVal (panel, MANAGE_NUMERIC_CURRENT, CurrSet->nCurrentNum);
      break;
    }
  return 0;
}

//子测试系统管理窗口回调函数：列表框
int CVICALLBACK ManagePanelListCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nValue;//保存列表的当前索引

  switch (event) {
    case EVENT_VAL_CHANGED:
      GetCtrlIndex (panel, control, &nValue);
      if(nValue<0||nValue>=CurrSet->nTotalNum) 
      	return -1;
      CurrSet->nCurrentNum=nValue;//当前缺省编号
      SetCtrlVal (panel, MANAGE_NUMERIC_CURRENT, CurrSet->nCurrentNum);
      break;
    case EVENT_LEFT_DOUBLE_CLICK:
      ManagePanelEditCBCallback (panel, control, EVENT_COMMIT,NULL, 0, 0);
      break;
    }
  return 0;
}

//子系统信息编辑面板回调函数：系统搭建文件选择按钮
int CVICALLBACK ItemInfoPanelSysmakeFileCBCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  int nLength;//保存字符串长度

  switch (event){
    case EVENT_COMMIT:
			nReturnStatus=GetCtrlVal (panel, ITEMINFO_STRING_SYSMAKEFILE, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_PATHNAME_LEN-1)){
		    sprintf(SystemMsg,"您输入的文件字符数需要在允许范围内(0～%d),请修改！",MAX_PATHNAME_LEN);
				ShowSystemErrorMsg(1,1,SystemMsg);
		    return -1;
		    };
  
			nReturnStatus = FileSelectPopup (ExecuteBeginDir, SystemMsg, "可执行程序(*.exe)",
																			 "请选择子系统相应模块的可执行程序！", VAL_SELECT_BUTTON, 0,
																			 1, 1, 1, SystemMsg);
		  if(nReturnStatus>0){
		  	SetActiveCtrl (panel, ITEMINFO_STRING_SYSMAKEFILE);
		  	SetCtrlVal (panel, ITEMINFO_STRING_SYSMAKEFILE, SystemMsg);
		    };
		  break;
		};
  return 0;
}

//子系统信息编辑面板回调函数：退出编辑界面
int CVICALLBACK ItemInfoPanelCancelCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			QuitUserInterface(0);
			break;
		}
	return 0;
}

//子系统信息编辑面板回调函数：确定编辑信息
int CVICALLBACK ItemInfoPanelOKCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  char localSysmakeFilename[MAX_PATHNAME_LEN]; //保存临时文件信息
  char localSeqeditFilename[MAX_PATHNAME_LEN]; //保存临时文件信息  
  char localSyscalFilename[MAX_PATHNAME_LEN];  //保存临时文件信息
  char localAutomeasFilename[MAX_PATHNAME_LEN];//保存临时文件信息
  char localDataanaFilename[MAX_PATHNAME_LEN]; //保存临时文件信息
  int nReturnStatus;//保存调用返回状态
  int nLength;//保存字符串长度
  int nValue;//保存控件返回数值

  switch (event){
    case EVENT_COMMIT:
      if(CurrSet->nCurrentNum<0||CurrSet->nCurrentNum>=CurrSet->nTotalNum){
				ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	return -1;
      	};
			//系统搭建
			nReturnStatus=GetCtrlVal (panel, ITEMINFO_STRING_SYSMAKEFILE, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_PATHNAME_LEN-1)){
		    sprintf(SystemMsg,"您输入的文件字符数需要在允许范围内(0～%d),请修改！",MAX_PATHNAME_LEN);
				ShowSystemErrorMsg(1,1,SystemMsg);
		    SetActiveCtrl (panel, ITEMINFO_STRING_SYSMAKEFILE);
		    return -1;
		    };
		  strcpy(localSysmakeFilename,SystemMsg);
			//序列生成
			nReturnStatus=GetCtrlVal (panel, ITEMINFO_STRING_SEQEDITFILE, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_PATHNAME_LEN-1)){
		    sprintf(SystemMsg,"您输入的文件字符数需要在允许范围内(0～%d),请修改！",MAX_PATHNAME_LEN);
				ShowSystemErrorMsg(1,1,SystemMsg);
		    SetActiveCtrl (panel, ITEMINFO_STRING_SEQEDITFILE);
		    return -1;
		    };
		  strcpy(localSeqeditFilename,SystemMsg);

			//系统校准
			nReturnStatus=GetCtrlVal (panel, ITEMINFO_STRING_SYSCALFILE, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_PATHNAME_LEN-1)){
		    sprintf(SystemMsg,"您输入的文件字符数需要在允许范围内(0～%d),请修改！",MAX_PATHNAME_LEN);
				ShowSystemErrorMsg(1,1,SystemMsg);
		    SetActiveCtrl (panel, ITEMINFO_STRING_SYSCALFILE);
		    return -1;
		    };
		  strcpy(localSyscalFilename,SystemMsg);
			//自动检测
			nReturnStatus=GetCtrlVal (panel, ITEMINFO_STRING_AUTOCHECKFILE, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_PATHNAME_LEN-1)){
		    sprintf(SystemMsg,"您输入的文件字符数需要在允许范围内(0～%d),请修改！",MAX_PATHNAME_LEN);
				ShowSystemErrorMsg(1,1,SystemMsg);
		    SetActiveCtrl (panel, ITEMINFO_STRING_AUTOCHECKFILE);
		    return -1;
		    };
		  strcpy(localAutomeasFilename,SystemMsg);
			//分析处理
			nReturnStatus=GetCtrlVal (panel, ITEMINFO_STRING_DATAANAFILE, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_PATHNAME_LEN-1)){
		    sprintf(SystemMsg,"您输入的文件字符数需要在允许范围内(0～%d),请修改！",MAX_PATHNAME_LEN);
				ShowSystemErrorMsg(1,1,SystemMsg);
		    SetActiveCtrl (panel, ITEMINFO_STRING_DATAANAFILE);
		    return -1;
		    };
		  strcpy(localDataanaFilename,SystemMsg);
			//名称
			nReturnStatus=GetCtrlVal (panel, ITEMINFO_STRING_NAME, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_TITLE_LENGTH-1)){
		    sprintf(SystemMsg,"您输入的文件字符数需要在允许范围内(0～%d),请修改！",MAX_TITLE_LENGTH);
				ShowSystemErrorMsg(1,1,SystemMsg);
		    SetActiveCtrl (panel, ITEMINFO_STRING_NAME);
		    return -1;
		    };
			
			strcpy(CurrSet->Items[CurrSet->nCurrentNum].SysmakeFilename,localSysmakeFilename);
			strcpy(CurrSet->Items[CurrSet->nCurrentNum].SeqeditFilename,localSeqeditFilename);
			strcpy(CurrSet->Items[CurrSet->nCurrentNum].SyscalFilename,localSyscalFilename);
			strcpy(CurrSet->Items[CurrSet->nCurrentNum].AutomeasFilename,localAutomeasFilename);
			strcpy(CurrSet->Items[CurrSet->nCurrentNum].DataanaFilename,localDataanaFilename);
			strcpy(CurrSet->Items[CurrSet->nCurrentNum].Name,SystemMsg);
			GetCtrlVal (panel, ITEMINFO_LED_SYSMAKE, &nValue);
			CurrSet->Items[CurrSet->nCurrentNum].nSysmakeEnabled=nValue;
			GetCtrlVal (panel, ITEMINFO_LED_SEQEDIT, &nValue);
			CurrSet->Items[CurrSet->nCurrentNum].nSeqeditEnabled=nValue;
			GetCtrlVal (panel, ITEMINFO_LED_SYSCAL, &nValue);
			CurrSet->Items[CurrSet->nCurrentNum].nSyscalEnabled=nValue;
			GetCtrlVal (panel, ITEMINFO_LED_AUTOCHECK, &nValue);
			CurrSet->Items[CurrSet->nCurrentNum].nAutomeasEnabled=nValue;
			GetCtrlVal (panel, ITEMINFO_LED_DATAANA, &nValue);
			CurrSet->Items[CurrSet->nCurrentNum].nDataanaEnabled=nValue;
			QuitUserInterface(0);
			break;
		}
	return 0;
}

//子系统信息编辑面板回调函数：序列生成文件选择按钮
int CVICALLBACK ItemInfoPanelSeqeditFileCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  int nLength;//保存字符串长度

  switch (event){
    case EVENT_COMMIT:
			nReturnStatus=GetCtrlVal (panel, ITEMINFO_STRING_SEQEDITFILE, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_PATHNAME_LEN-1)){
		    sprintf(SystemMsg,"您输入的文件字符数需要在允许范围内(0～%d),请修改！",MAX_PATHNAME_LEN);
				ShowSystemErrorMsg(1,1,SystemMsg);
		    SetActiveCtrl (panel, ITEMINFO_STRING_SEQEDITFILE);
		    return -1;
		    };
  
			nReturnStatus = FileSelectPopup (ExecuteBeginDir, SystemMsg, "可执行程序(*.exe)",
																			 "请选择子系统相应模块的可执行程序！", VAL_SELECT_BUTTON, 0,
																			 1, 1, 1, SystemMsg);
		  if(nReturnStatus>0){
		  	SetActiveCtrl (panel, ITEMINFO_STRING_SEQEDITFILE);
		  	SetCtrlVal (panel, ITEMINFO_STRING_SEQEDITFILE, SystemMsg);
		    };
		  break;
		};
  return 0;
}

//子系统信息编辑面板回调函数：系统校准文件选择按钮
int CVICALLBACK ItemInfoPanelSyscalFileCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  int nLength;//保存字符串长度

  switch (event){
    case EVENT_COMMIT:
			nReturnStatus=GetCtrlVal (panel, ITEMINFO_STRING_SYSCALFILE, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_PATHNAME_LEN-1)){
		    sprintf(SystemMsg,"您输入的文件字符数需要在允许范围内(0～%d),请修改！",MAX_PATHNAME_LEN);
				ShowSystemErrorMsg(1,1,SystemMsg);
		    SetActiveCtrl (panel, ITEMINFO_STRING_SYSCALFILE);
		    return -1;
		    };
  
			nReturnStatus = FileSelectPopup (ExecuteBeginDir, SystemMsg, "可执行程序(*.exe)",
																			 "请选择子系统相应模块的可执行程序！", VAL_SELECT_BUTTON, 0,
																			 1, 1, 1, SystemMsg);
		  if(nReturnStatus>0){
		  	SetActiveCtrl (panel, ITEMINFO_STRING_SYSCALFILE);
		  	SetCtrlVal (panel, ITEMINFO_STRING_SYSCALFILE, SystemMsg);
		    };
		  break;
		};
  return 0;
}

//子系统信息编辑面板回调函数：自动检测文件选择按钮
int CVICALLBACK ItemInfoPanelAutocheckFileCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  int nLength;//保存字符串长度

  switch (event){
    case EVENT_COMMIT:
			nReturnStatus=GetCtrlVal (panel, ITEMINFO_STRING_AUTOCHECKFILE, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_PATHNAME_LEN-1)){
		    sprintf(SystemMsg,"您输入的文件字符数需要在允许范围内(0～%d),请修改！",MAX_PATHNAME_LEN);
				ShowSystemErrorMsg(1,1,SystemMsg);
		    SetActiveCtrl (panel, ITEMINFO_STRING_AUTOCHECKFILE);
		    return -1;
		    };
  
			nReturnStatus = FileSelectPopup (ExecuteBeginDir, SystemMsg, "可执行程序(*.exe)",
																			 "请选择子系统相应模块的可执行程序！", VAL_SELECT_BUTTON, 0,
																			 1, 1, 1, SystemMsg);
		  if(nReturnStatus>0){
		  	SetActiveCtrl (panel, ITEMINFO_STRING_AUTOCHECKFILE);
		  	SetCtrlVal (panel, ITEMINFO_STRING_AUTOCHECKFILE, SystemMsg);
		    };
		  break;
		};
  return 0;
}

//子系统信息编辑面板回调函数：数据分析文件选择按钮
int CVICALLBACK ItemInfoPanelDataanaFileCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  int nLength;//保存字符串长度

  switch (event){
    case EVENT_COMMIT:
			nReturnStatus=GetCtrlVal (panel, ITEMINFO_STRING_DATAANAFILE, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_PATHNAME_LEN-1)){
		    sprintf(SystemMsg,"您输入的文件字符数需要在允许范围内(0～%d),请修改！",MAX_PATHNAME_LEN);
				ShowSystemErrorMsg(1,1,SystemMsg);
		    SetActiveCtrl (panel, ITEMINFO_STRING_DATAANAFILE);
		    return -1;
		    };
  
			nReturnStatus = FileSelectPopup (ExecuteBeginDir, SystemMsg, "可执行程序(*.exe)",
																			 "请选择子系统相应模块的可执行程序！", VAL_SELECT_BUTTON, 0,
																			 1, 1, 1, SystemMsg);
		  if(nReturnStatus>0){
		  	SetActiveCtrl (panel, ITEMINFO_STRING_DATAANAFILE);
		  	SetCtrlVal (panel, ITEMINFO_STRING_DATAANAFILE, SystemMsg);
		    };
		  break;
		};
  return 0;
}

//子系统信息编辑面板回调函数：系统搭建LED
int CVICALLBACK ItemInfoPanelSysmakeFileLEDCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nValue;//保存控件当前的数值
  
	switch (event) {
		case EVENT_VAL_CHANGED:
			GetCtrlVal (panel, control, &nValue);
			SetCtrlAttribute (panel, ITEMINFO_STRING_SYSMAKEFILE, ATTR_DIMMED,!nValue);
			SetCtrlAttribute (panel, ITEMINFO_CB_SYSMAKEFILE, ATTR_DIMMED,!nValue);
			break;
		}
	return 0;
}

//子系统信息编辑面板回调函数：序列生成LED
int CVICALLBACK ItemInfoPanelSeqeditFileLEDCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nValue;//保存控件当前的数值
  
	switch (event) {
		case EVENT_VAL_CHANGED:
			GetCtrlVal (panel, control, &nValue);
			SetCtrlAttribute (panel, ITEMINFO_STRING_SEQEDITFILE, ATTR_DIMMED,!nValue);
			SetCtrlAttribute (panel, ITEMINFO_CB_SEQEDITFILE, ATTR_DIMMED,!nValue);
			break;
		}
	return 0;
}

//子系统信息编辑面板回调函数：系统校准LED
int CVICALLBACK ItemInfoPanelSyscalFileLEDCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nValue;//保存控件当前的数值
	switch (event) {
		case EVENT_VAL_CHANGED:
			GetCtrlVal (panel, control, &nValue);
			SetCtrlAttribute (panel, ITEMINFO_STRING_SYSCALFILE, ATTR_DIMMED,!nValue);
			SetCtrlAttribute (panel, ITEMINFO_CB_SYSCALFILE, ATTR_DIMMED,!nValue);
			break;
		}
	return 0;
}

//子系统信息编辑面板回调函数：自动检测LED
int CVICALLBACK ItemInfoPanelAutocheckFileLEDCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nValue;//保存控件当前的数值
  
	switch (event) {
		case EVENT_VAL_CHANGED:
			GetCtrlVal (panel, control, &nValue);
			SetCtrlAttribute (panel, ITEMINFO_STRING_AUTOCHECKFILE, ATTR_DIMMED,!nValue);
			SetCtrlAttribute (panel, ITEMINFO_CB_AUTOCHECKFILE, ATTR_DIMMED,!nValue);
			break;
		}
	return 0;
}

//子系统信息编辑面板回调函数：数据分析LED
int CVICALLBACK ItemInfoPanelDataanaFileLEDCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  
  int nValue;//保存控件当前的数值
	switch (event) {
		case EVENT_VAL_CHANGED:
			GetCtrlVal (panel, control, &nValue);
			SetCtrlAttribute (panel, ITEMINFO_STRING_DATAANAFILE, ATTR_DIMMED,!nValue);
			SetCtrlAttribute (panel, ITEMINFO_CB_DATAANAFILE, ATTR_DIMMED,!nValue);
			break;
		}
	return 0;
}

//清空新添加的子测试系统
void BlankItemSystem(ItemsDataStruct *CurrSet,int num)
{
  strcpy(CurrSet->Items[num].Name,"未知的系统软件");
  strcpy(CurrSet->Items[num].SysmakeFilename,"sysmake.exe");
  strcpy(CurrSet->Items[num].SeqeditFilename,"seqedit.exe");
  strcpy(CurrSet->Items[num].SyscalFilename,"syscal.exe");
  strcpy(CurrSet->Items[num].AutomeasFilename,"autocheck.exe");
  strcpy(CurrSet->Items[num].DataanaFilename,"dataana.exe");
	CurrSet->Items[num].nSysmakeEnabled=1;//是否有效
	CurrSet->Items[num].nSeqeditEnabled=1;//是否有效
	CurrSet->Items[num].nSyscalEnabled=1;//是否有效
	CurrSet->Items[num].nAutomeasEnabled=1;//是否有效
	CurrSet->Items[num].nDataanaEnabled=1;//是否有效
	return;
}

////////////////////////////////////////////Begin of ZXCPassword V0.1
//给权限控制信息赋缺省值
void SetCheckInfosToDefault(void)
{
	LoginCheck.nCurrentNum=0;
	LoginCheck.nTotalNum=3;
	strcpy(LoginCheck.Users[0].Username,"zxc");
	strcpy(LoginCheck.Users[0].Password,"petrel");
	LoginCheck.Users[0].nLevel=1;
	strcpy(LoginCheck.Users[1].Username,"911");
	strcpy(LoginCheck.Users[1].Password,"911");
	LoginCheck.Users[1].nLevel=0;
	strcpy(LoginCheck.Users[2].Username,"Admin");
	strcpy(LoginCheck.Users[2].Password,"Admin");
	LoginCheck.Users[2].nLevel=2;
  return;
}

//检查当前的配置信息是否符合要求
int CheckLoginCheckInfos(ZXCCHECK *pLoginCheck)
{
  int i;//临时循环变量
  int nLength;//保存字符串长度
  
  if(pLoginCheck->nTotalNum<=0||pLoginCheck->nTotalNum>MAX_USERS_NUM){
  	return -1;
  	};
  if(pLoginCheck->nCurrentNum<0||pLoginCheck->nCurrentNum>=pLoginCheck->nTotalNum){
    return -1;
  	};
  for(i=0;i<pLoginCheck->nTotalNum;i++){
  	nLength=strlen(pLoginCheck->Users[i].Username);
  	if((nLength<=0)||nLength>MAX_USERNAME_CHARS)
  	  return -1;
  	nLength=strlen(pLoginCheck->Users[i].Password);
  	if((nLength<=0)||nLength>MAX_POSSIBLE_PASSWORD_LENGTH)
  	  return -1;
  	if(pLoginCheck->Users[i].nLevel<0||pLoginCheck->Users[i].nLevel>2)
  	  return -1;
  	};
  return 0;
}

//装入用户权限配置文件
void LoadLoginCheckInfos(void)
{
  int i;//临时循环变量
  FILE *fpr;//保存读文件指针
  int nLength;//保存内容长度
  int nReturnStatus;//保存调用返回状态
	ZXCCHECK LocalLoginCheck;//权限信息备份
	char LocalFilename[MAX_PATHNAME_LEN];//保存临时文件名称

	sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,USERSFILENAME);
  fpr=fopen(LocalFilename,"rb");//打开配置文件。
  if(fpr==NULL){
    //sprintf(SystemMsg,"不能够打开用户权限配置文件〖%s〗，系统将使用缺省权限配置信息！",LocalFilename);
		//ShowSystemErrorMsg(1,1,SystemMsg);
    SetCheckInfosToDefault();//给权限控制信息赋缺省值
    SaveLoginCheckInfos();//保存用户权限配置文件
    return;
    };

  nReturnStatus = fread(&LocalLoginCheck , sizeof(ZXCCHECK), 1, fpr);//用户权限管理
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"处理用户权限配置文件〖%s〗出现错误，系统将使用缺省权限配置信息！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
  	fclose(fpr);//关闭句柄
  	SetCheckInfosToDefault();//给权限控制信息赋缺省值
  	SaveLoginCheckInfos();//保存用户权限配置文件
  	return;
    }
  
  //解密并核查信息
  nLength=sizeof(ZXCCHECK);
  for(i=0;i<nLength;i++){
    ((char *)(&LocalLoginCheck))[i]=((char *)(&LocalLoginCheck))[i]^'$';
    };
  nReturnStatus=CheckLoginCheckInfos(&LocalLoginCheck);//检查当前的配置信息是否符合要求
  if(nReturnStatus<0){//不符合要求
    sprintf(SystemMsg,"处理用户权限配置文件〖%s〗出现错误，您的信息异常！\n系统将使用缺省权限配置信息！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
  	fclose(fpr);//关闭句柄
  	SetCheckInfosToDefault();//给权限控制信息赋缺省值
  	SaveLoginCheckInfos();//保存用户权限配置文件
  	return;
    };
  LoginCheck=LocalLoginCheck;
  fclose(fpr);
  return;
}

//保存用户权限配置文件
void SaveLoginCheckInfos(void)
{
  int i;//临时循环变量
  FILE *fpw;//保存写文件指针
  int nLength;//保存内容长度
  int nReturnStatus;//保存调用返回状态
	ZXCCHECK LocalLoginCheck;//权限信息备份
	char LocalFilename[MAX_PATHNAME_LEN];//保存临时文件名称

	sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,USERSFILENAME);
  fpw=fopen(LocalFilename,"wb");//打开配置文件。
  if(fpw==NULL){
    sprintf(SystemMsg,"不能够打开用户权限配置文件〖%s〗,无法继续保存信息！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
    return;
    };

  LocalLoginCheck=LoginCheck;
  //加密
  nLength=sizeof(ZXCCHECK);
  for(i=0;i<nLength;i++){
    ((char *)(&LocalLoginCheck))[i]=((char *)(&LocalLoginCheck))[i]^'$';
    };
  
  nReturnStatus = fwrite(&LocalLoginCheck, sizeof(ZXCCHECK), 1, fpw);//用户权限管理
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"不能保存用户权限配置设置到文件〖%s〗！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(fpw);
    return;
    };
  fclose(fpw);
  return;
}

//登录面板回调函数：确定按钮
int CVICALLBACK LoginPanelCancelCBCallback(int panel, int control, int event,
                              void *callbackData, int eventData1,
                              int eventData2)
{
	if (event == EVENT_COMMIT){
	  QuitUserInterface(0);//合法用户返回1
	  };
	return 0;
}

//是否存在当前用户名称
int ExistCurrentUserOrnot(char *username)
{
	int i;//临时循环变量
	int nReturnStatus;//保存调用返回状态
	
  if(LoginCheck.nTotalNum<0||LoginCheck.nTotalNum>=MAX_USERS_NUM){
  	return -1;
  	};
	
	for(i=0;i<LoginCheck.nTotalNum;i++){
		nReturnStatus=strcmp (username, LoginCheck.Users[i].Username);
		if(nReturnStatus==0){//是否有此用户
			return i;
			};
		};
	return -1;
}

//是否存在一个专家级管理员用户
int ExistOneManagerOrnot(void)
{
	int i;//临时循环变量
	
  if(LoginCheck.nTotalNum<0||LoginCheck.nTotalNum>=MAX_USERS_NUM){
  	return -1;
  	};
	for(i=0;i<LoginCheck.nTotalNum;i++){
		if(LoginCheck.Users[i].nLevel==2){//是否为专家级管理员用户
			return i;
			};
		};
	return -1;
}

//登录面板回调函数：确定按钮
int CVICALLBACK LoginPanelOkCBCallback (int panel, int control, int event,
                                  void *callbackData, int eventData1,
                                  int eventData2)
{
	int nReturnStatus;//保存函数调用返回状态
	int nLength;//保存字符串长度
	int nCurrentNum;//保存当前用户位置
	
	switch (event){
		case EVENT_COMMIT:
			//取得用户名称
			nReturnStatus = GetCtrlVal (panel, LOGIN_STRING_USERNAME, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
			nLength=strlen(SystemMsg);
			if(nLength<=0||nLength>MAX_USERNAME_CHARS){
				sprintf(TempOutputBuf,"用户名称字符串长度不符合要求！");
				ShowSystemErrorMsg(1,1,TempOutputBuf);
				SetActiveCtrl (panel, LOGIN_STRING_USERNAME);
				break;
				};
			strcpy(CurrentUser.Username,SystemMsg);//保存用户名称

			//取得口令
			nReturnStatus=PasswordCtrl_GetAttribute (panel, LOGIN_STRING_PASSWORD, ATTR_PASSWORD_VAL, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
			nLength=strlen(SystemMsg);
			if(nLength<=0||nLength>MAX_POSSIBLE_PASSWORD_LENGTH){
				sprintf(TempOutputBuf,"用户口令字符串长度不符合要求！");
				ShowSystemErrorMsg(1,1,TempOutputBuf);
				SetActiveCtrl (panel, LOGIN_STRING_PASSWORD);
				break;
				};
			strcpy(CurrentUser.Password,SystemMsg);//保存用户口令

			nReturnStatus=ExistCurrentUserOrnot(CurrentUser.Username);//是否存在当前用户名称
			if(nReturnStatus<0){//是否有此用户
				ShowSystemErrorMsg(1,1,"不存在该用户！");
				SetActiveCtrl (panel, LOGIN_STRING_USERNAME);
				break;
				};
			CurrentUser.nLevel=LoginCheck.Users[nReturnStatus].nLevel;//保存该用户的权限
			nCurrentNum=nReturnStatus;//保存当前用户
			
			nReturnStatus=strcmp (CurrentUser.Password,LoginCheck.Users[nCurrentNum].Password);
			if(nReturnStatus!=0){//是否有此用户
				ShowSystemErrorMsg(1,1,"您的口令有误，请重新输入！");
				SetActiveCtrl (panel, LOGIN_STRING_PASSWORD);
				break;
				};
			LoginCheck.nCurrentNum=nCurrentNum;//改变了
			SaveLoginCheckInfos();//保存用户权限配置文件
			QuitUserInterface(1);//合法用户返回1
		  break;
		}

	return 0;
}

//检查用户名称与口令:0,非法；1,合法；<0，错误。
int CheckUsernameAndPassword(char *uirpFilename,char *msg)
{
	int nLocalPanelHandle;//局部临时窗口句柄，保存当前仪器设备编辑窗口句柄
	int nReturnStatus;//保存函数调用返回状态
	
	nLocalPanelHandle = LoadPanel (0, uirpFilename, LOGIN);
	if(nLocalPanelHandle < 0){
	  ShowSystemErrorMsg(1,1,"装入登录面板失败！");//显示系统出错信息
	  return -1;
	  };

	nPasswordCtrlID = PasswordCtrl_ConvertFromString (nLocalPanelHandle, LOGIN_STRING_PASSWORD);
	if(nPasswordCtrlID<0){
		ShowSystemErrorMsg(1,1,"处理口令控件出现错误！");//显示系统出错信息
		DiscardPanel (nLocalPanelHandle);
		return -1;
		};
	SetPanelAttribute (nLocalPanelHandle, ATTR_TITLE, msg);//显示标题
	if((LoginCheck.nCurrentNum>=0)&&(LoginCheck.nCurrentNum<LoginCheck.nTotalNum)) {//有效范围内
		SetCtrlVal (nLocalPanelHandle, LOGIN_STRING_USERNAME,LoginCheck.Users[LoginCheck.nCurrentNum].Username);//保存当前用户
		};
	//显示登录窗口
	nReturnStatus=InstallPopup(nLocalPanelHandle);
	if(nReturnStatus == 0){
	  nReturnStatus=RunUserInterface();
		RemovePopup (0);
	  return nReturnStatus;
	  };
	//出现错误
  ShowSystemErrorMsg(1,0,NULL);//显示系统出错信息
	DiscardPanel (nLocalPanelHandle);
	return -1;
}

//添加登录注销信息到记录文件中！
int SaveLogMsgToHistory(char * pFilename,char *msg)
{
  FILE *fpw;//写文件指针
  int nReturnStatus;//保存调用返回状态
  int nMonth,nDay,nYear,nHours, nMinutes, nSeconds;//系统时间变量
  
	fpw = fopen (pFilename, "a+");
  if(fpw==NULL) {
    sprintf(SystemMsg,"打开登录注销记录文件〖%s〗出错！",pFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
    return -1;
    };
  GetSystemDate (&nMonth, &nDay, &nYear);
  GetSystemTime (&nHours, &nMinutes, &nSeconds);
  nReturnStatus=fprintf (fpw,"%02d:%02d:%02d %02d-%02d-%d——%s\n",nHours,nMinutes,nSeconds,nDay,nMonth,nYear,msg);
  if(nReturnStatus<0){
    sprintf(SystemMsg,"保存数据到登录注销记录文件〖%s〗出错！",pFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
		fclose (fpw);
		return -1;
  	};
  fclose(fpw);
  return 0;
}
////////////////////////////////////////////End of ZXCPassword V0.1

//用户权限管理窗口回调函数：编辑按钮
int CVICALLBACK MUsersPanelEditCBCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nValue;//保存当前仪器号
  int nLocalPanelHandle;//保存当前仪器编辑窗口句柄
  int nReturnStatus;//保存返回状态
  
  switch (event) {
    case EVENT_COMMIT:
      GetCtrlIndex (panel, M_USERS_LISTBOX_LIST, &nValue);
      if(nValue<-1||nValue>=LoginCheck.nTotalNum){//出现错误
				ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	return -1;
      	}
      else if(nValue==-1){//为空
				ShowSystemErrorMsg(1,1,"当前列表没有任何用户存在了！");
        return 0;
      	};

      CurrentUser=LoginCheck.Users[nValue];
      
      nLocalPanelHandle = LoadPanel (panel, MainUirFilename, EDITUSER);
      if(nLocalPanelHandle < 0){
      	ShowSystemErrorMsg(1,1,"仪器信息编辑面板失败！");//显示系统出错信息
        return -1;
        };
      
      //显示当前信息
		  sprintf(SystemMsg,"用户权限信息编辑【%s】",CurrentUser.Username);
		  SetPanelAttribute(nLocalPanelHandle,ATTR_TITLE,SystemMsg);

			SetCtrlVal(nLocalPanelHandle,EDITUSER_STRING_NAME,CurrentUser.Username);
      SetCtrlVal(nLocalPanelHandle,EDITUSER_STRING_PASSWORD,CurrentUser.Password);
			SetCtrlIndex (nLocalPanelHandle, EDITUSER_RING_TYPE, CurrentUser.nLevel);
      
      //显示编辑窗口
		  nReturnStatus=InstallPopup(nLocalPanelHandle);
		  if(nReturnStatus == 0){
        nReturnStatus=RunUserInterface();
        if(nReturnStatus==1){//修改过了
	        LoginCheck.Users[nValue]=CurrentUser;//更新内存
    			GetUserDisplayMsg(&CurrentUser,SystemMsg);//获取用户显示信息
	        ReplaceListItem (panel, M_USERS_LISTBOX_LIST, nValue,SystemMsg,nValue);//刷新显示
	        };
        RemovePopup (0);
        }
      else{
				ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
        DiscardPanel (nLocalPanelHandle);
		    };
      break;
    }
  return 0;
}

//用户权限管理窗口回调函数：确定按钮
int CVICALLBACK MUsersPanelOKCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  
	switch (event) {
		case EVENT_COMMIT:
			nReturnStatus=ExistOneManagerOrnot();//是否存在一个专家级管理员用户
      if(nReturnStatus<0){
				ShowSystemErrorMsg(1,1,"请至少保留一个专家级管理员用户！");
      	return -1;
      	};
      SaveLoginCheckInfos();//保存用户权限配置文件
			QuitUserInterface(0);
			break;
		}
	return 0;
}

//用户权限管理窗口回调函数：取消按钮
int CVICALLBACK MUsersPanelCancelCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			LoginCheck=LoginCheckBak;//恢复备份
			QuitUserInterface(0);
			break;
		};
	return 0;
}

//用户权限编辑面板回调函数：确定按钮
int CVICALLBACK EditUserPanelOKCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存返回状态
  int nValue;//保存返回整型数值
  int nLength;//保存取得字符串的长度
  
	switch (event) {
		case EVENT_COMMIT:
			nReturnStatus = GetCtrlVal (panel, EDITUSER_STRING_NAME, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_USERNAME_CHARS)){
		    sprintf(SystemMsg,"您输入的字符串数目需要在允许范围内(0～%d),请修改！",MAX_USERNAME_CHARS);
				ShowSystemErrorMsg(1,1,SystemMsg);
				SetActiveCtrl (panel, EDITUSER_STRING_NAME);
		    return -1;
		    };
			strcpy(CurrentUser.Username,SystemMsg);

			nReturnStatus = GetCtrlVal (panel, EDITUSER_STRING_PASSWORD, SystemMsg);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
		  nLength=strlen(SystemMsg);
		  if((nLength<0)||(nLength > MAX_POSSIBLE_PASSWORD_LENGTH)){
		    sprintf(SystemMsg,"您输入的字符串数目需要在允许范围内(0～%d),请修改！",MAX_POSSIBLE_PASSWORD_LENGTH);
				ShowSystemErrorMsg(1,1,SystemMsg);
				SetActiveCtrl (panel, EDITUSER_STRING_PASSWORD);
		    return -1;
		    };
			strcpy(CurrentUser.Password,SystemMsg);
			
			nReturnStatus = GetCtrlVal (panel, EDITUSER_RING_TYPE, &nValue);
		  if(nReturnStatus<0){
		  	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		  	return -1;
		  	};
			CurrentUser.nLevel=nValue;
			
			QuitUserInterface(1);
			break;
		}
	return 0;
}

//用户权限编辑面板回调函数：取消按钮
int CVICALLBACK EditUserPanelCancelCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			QuitUserInterface(0);
			break;
		}
	return 0;
}

//用户权限编辑面板回调函数：列表框
int CVICALLBACK MUsersPanelListCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nIndex;//当前项  
  
  switch (event) {
    case EVENT_LEFT_DOUBLE_CLICK:
      MUsersPanelEditCBCallback (panel, control, EVENT_COMMIT,NULL, 0, 0);
      break;
    case EVENT_VAL_CHANGED:
      GetCtrlIndex (panel, M_USERS_LISTBOX_LIST, &nIndex);
      if(nIndex<-1){//异常
      	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	break;
      	}
      else if(nIndex==-1){//为空
      	break;
      	};
			LoginCheck.nCurrentNum=nIndex;
      SetCtrlVal (panel, M_USERS_NUMERIC_CURRENT,LoginCheck.nCurrentNum);
      break;
    }
  return 0;
}

//用户权限编辑面板回调函数：添加一个列表项到所有列表项的后面,并选中
int CVICALLBACK MUsersPanelAppendCBCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  switch (event) {
    case EVENT_COMMIT:
      if(LoginCheck.nTotalNum>=MAX_USERS_NUM-1) {
				ShowSystemErrorMsg(1,1,"用户数目太多了！");
        return -1;
        };
      if(LoginCheck.nTotalNum<0){//预防错误
      	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	return -1;
      	};
			CurrentUser.nLevel=0;
			strcpy(CurrentUser.Password,"zxc");
			strcpy(CurrentUser.Username,"新用户");
			LoginCheck.nTotalNum++;
			LoginCheck.Users[LoginCheck.nTotalNum-1]=CurrentUser;
			LoginCheck.nCurrentNum=LoginCheck.nTotalNum-1;

			//显示信息添加到列表的最后
    	GetUserDisplayMsg(&CurrentUser,SystemMsg);//获取用户显示信息
	    InsertListItem (panel, M_USERS_LISTBOX_LIST, -1, SystemMsg, LoginCheck.nTotalNum);
			
      SetCtrlVal (panel, M_USERS_NUMERIC_TOTAL, LoginCheck.nTotalNum);
      SetCtrlVal (panel, M_USERS_NUMERIC_CURRENT,LoginCheck.nCurrentNum);
			SetCtrlIndex (panel, M_USERS_LISTBOX_LIST, LoginCheck.nCurrentNum);//选中当前项
			SetActiveCtrl (panel,M_USERS_LISTBOX_LIST);
      break;
    }
  return 0;
}

//用户权限编辑面板回调函数：插入一个用户到当前用户的前面，当前项后移
int CVICALLBACK MUsersPanelInsertCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int i;//临时循环变量
  int nIndex;//当前项
  
  switch (event) {
    case EVENT_COMMIT:
      if(LoginCheck.nTotalNum>=MAX_USERS_NUM) {
				ShowSystemErrorMsg(1,1,"用户数目太多了！");
        return -1;
        };
      if(LoginCheck.nTotalNum<0){//预防错误
      	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	return -1;
      	};
      GetCtrlIndex (panel, M_USERS_LISTBOX_LIST, &nIndex);
			CurrentUser.nLevel=0;
			strcpy(CurrentUser.Password,"zxc");
			strcpy(CurrentUser.Username,"新用户");

      if(nIndex<-1||nIndex>=LoginCheck.nTotalNum){//出现错误
				ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	return -1;
      	}
      else if(nIndex==-1){//为空
				LoginCheck.Users[0]=CurrentUser;
				LoginCheck.nTotalNum=1;
				LoginCheck.nCurrentNum=0;
      	}
      else{//有内容
				for(i=LoginCheck.nTotalNum;i>nIndex;i--){//移位
					LoginCheck.Users[i]=LoginCheck.Users[i-1];
					};
				LoginCheck.Users[nIndex]=CurrentUser;
				LoginCheck.nTotalNum++;
				LoginCheck.nCurrentNum=nIndex+1;
				};

			//显示信息添加到当前项的最后
			GetUserDisplayMsg(&CurrentUser,SystemMsg);//获取用户显示信息
			InsertListItem (panel, M_USERS_LISTBOX_LIST, nIndex, SystemMsg, nIndex);
			
      SetCtrlVal (panel, M_USERS_NUMERIC_TOTAL, LoginCheck.nTotalNum);
      SetCtrlVal (panel, M_USERS_NUMERIC_CURRENT,LoginCheck.nCurrentNum);
			SetActiveCtrl (panel,M_USERS_LISTBOX_LIST);
      break;
    }
  return 0;
}

//用户权限编辑面板回调函数：删除当前用户
int CVICALLBACK MUsersPanelDeleteCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int i;//临时循环变量
  int nIndex;//当前项
  int nReturnStatus;//函数调用返回状态
  
  switch (event) {
    case EVENT_COMMIT:
      if(LoginCheck.nTotalNum==0){//预防错误
				ShowSystemErrorMsg(1,1,"已经没有用户存在了！");
      	return -1;
      	};
      if(LoginCheck.nTotalNum<0){//预防错误
      	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	return -1;
      	};
      GetCtrlIndex (panel, M_USERS_LISTBOX_LIST, &nIndex);
      if(nIndex<0||nIndex>=LoginCheck.nTotalNum){//出现错误
				ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	return -1;
      	};
		  sprintf (SystemMsg, "真的要删除用户【%s】吗？", LoginCheck.Users[nIndex].Username);
			nReturnStatus = GenericMessagePopup ("询问", SystemMsg, "是(__Y)", "否(__N)", "", 0, 0, 0,
																					 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1,
																					 VAL_GENERIC_POPUP_BTN2);
		  
		  if(nReturnStatus!=VAL_GENERIC_POPUP_BTN1) break;
      	
			for(i=nIndex;i<LoginCheck.nTotalNum-1;i++){
				LoginCheck.Users[i]=LoginCheck.Users[i+1];//前移一个
				};
			LoginCheck.nTotalNum--;
			if(nIndex==LoginCheck.nTotalNum){//最末一个
				LoginCheck.nCurrentNum=nIndex-1;
				}
			else{//非最末
				LoginCheck.nCurrentNum=nIndex;
				};
			
			//更新显示内容
			DeleteListItem (panel, M_USERS_LISTBOX_LIST, nIndex, 1);
      SetCtrlVal (panel, M_USERS_NUMERIC_TOTAL, LoginCheck.nTotalNum);
			SetCtrlVal (panel, M_USERS_NUMERIC_CURRENT,LoginCheck.nCurrentNum);
			SetActiveCtrl (panel,M_USERS_LISTBOX_LIST);
      break;
    }
  return 0;
}

//用户权限编辑面板回调函数：上移按钮，移动当前项到上一个位置
int CVICALLBACK MUsersPanelUpCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nValue;//保存列表的当前索引
  
  switch (event) {
    case EVENT_COMMIT:
      GetCtrlIndex (panel, M_USERS_LISTBOX_LIST, &nValue);
      if(nValue<=0){
				ShowSystemErrorMsg(1,1,"已经到列表顶部了！");
        return 0;
        };
      CurrentUser=LoginCheck.Users[nValue];
      LoginCheck.Users[nValue]=LoginCheck.Users[nValue-1];
      LoginCheck.Users[nValue-1]=CurrentUser;
      LoginCheck.nCurrentNum=nValue-1;

	    CurrentUser=LoginCheck.Users[nValue];
	    GetUserDisplayMsg(&CurrentUser,SystemMsg);//获取用户显示信息
      ReplaceListItem (panel, M_USERS_LISTBOX_LIST, nValue,SystemMsg,nValue);
      
      CurrentUser=LoginCheck.Users[nValue-1];
	    GetUserDisplayMsg(&CurrentUser,SystemMsg);//获取用户显示信息
      ReplaceListItem (panel, M_USERS_LISTBOX_LIST, nValue-1,SystemMsg,nValue-1);
      
      //处理当前号码
      SetCtrlIndex (panel, M_USERS_LISTBOX_LIST, LoginCheck.nCurrentNum);
      SetCtrlVal (panel, M_USERS_NUMERIC_CURRENT, LoginCheck.nCurrentNum);
			SetActiveCtrl (panel,M_USERS_LISTBOX_LIST);
      break;
    }
  return 0;
}

//用户权限编辑面板回调函数：下移按钮，移动当前项到下一个位置
int CVICALLBACK MUsersPanelDownCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nValue;//保存列表的当前索引
  
  switch (event) {
    case EVENT_COMMIT:
      GetCtrlIndex (panel, M_USERS_LISTBOX_LIST, &nValue);
      if(nValue==(LoginCheck.nTotalNum-1)) {
				ShowSystemErrorMsg(1,1,"已经到列表的末尾了！");
        return 0;
        };
      CurrentUser=LoginCheck.Users[nValue];
      LoginCheck.Users[nValue]=LoginCheck.Users[nValue+1];
      LoginCheck.Users[nValue+1]=CurrentUser;
      LoginCheck.nCurrentNum=nValue+1;

			CurrentUser=LoginCheck.Users[nValue];
	    GetUserDisplayMsg(&CurrentUser,SystemMsg);//获取用户显示信息
      ReplaceListItem (panel, M_USERS_LISTBOX_LIST, nValue,SystemMsg,nValue);
      
      CurrentUser=LoginCheck.Users[nValue+1];
      GetUserDisplayMsg(&CurrentUser,SystemMsg);//获取用户显示信息
      ReplaceListItem (panel, M_USERS_LISTBOX_LIST, nValue+1,SystemMsg,nValue+1);
      
      //处理当前号码
      SetCtrlIndex (panel, M_USERS_LISTBOX_LIST, LoginCheck.nCurrentNum);
      SetCtrlVal (panel, M_USERS_NUMERIC_CURRENT, LoginCheck.nCurrentNum);
			SetActiveCtrl (panel,M_USERS_LISTBOX_LIST);
      break;
    };
  return 0;
}

//用户权限编辑面板回调函数：清空用户信息
int CVICALLBACK MUsersPanelClearCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;//返回状态
	
  switch (event) {
    case EVENT_COMMIT:
      if(LoginCheck.nTotalNum==0){//预防错误
				ShowSystemErrorMsg(1,1,"已经没有用户存在了！");
      	return -1;
      	};
      if(LoginCheck.nTotalNum<0){//预防错误
      	ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
      	return -1;
      	};
			nReturnStatus = GenericMessagePopup ("提示", "您真地要删除所有的用户信息吗？", "是(__Y)",
																					 "否(__N)", "", 0, 0, 0, VAL_GENERIC_POPUP_BTN1,
																					 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN2);
			
			if(nReturnStatus==VAL_GENERIC_POPUP_BTN2){//否
				return 0;
				};
			LoginCheck.nTotalNum=0;
			LoginCheck.nCurrentNum=-1;
			
			//更新显示内容
      SetCtrlVal (panel, M_USERS_NUMERIC_TOTAL, LoginCheck.nTotalNum);
      SetCtrlVal (panel, M_USERS_NUMERIC_CURRENT,LoginCheck.nCurrentNum);
			ClearListCtrl (panel, M_USERS_LISTBOX_LIST);
			SetActiveCtrl (panel,MANAGE_LISTBOX_LIST);
      break;
    }
  return 0;
}

//处理注册表中自动运行的信息
int DowithRegKeyAutoRun(char *pSubKey,char *pRunMsg,char *pErrMsg)
{
  int nReturnStatus;//保存函数调用返回状态
  int nRealSize;//读回数据的实际大小
	char LocalRegMsg[MAX_PATHNAME_LEN];//保存注册文件路径
	
  nReturnStatus=GetModuleDir (__CVIUserHInst,ExecuteBeginDir);
  if(nReturnStatus<0) {
		sprintf(pErrMsg,"系统路径初始化出错！");
    return -1;
    };
	sprintf(LocalRegMsg,"%s\\%s",ExecuteBeginDir,pRunMsg);
	
	nReturnStatus = RegReadString (REGKEY_HKLM,
																 "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Run", pSubKey,
																 pErrMsg, MAX_BUF_CHARS, &nRealSize);
  if(nReturnStatus<0){//错误了
		nReturnStatus = RegWriteString (REGKEY_HKLM,
																		"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Run", pSubKey,
																		LocalRegMsg);
  	if(nReturnStatus<0){//错误了
  		sprintf(pErrMsg,"写入注册表信息出现错误！");//显示系统出错信息
  		return -1;
  		};
  	return 0;
  	};
	nReturnStatus = strcmp (LocalRegMsg, pErrMsg);
  if(nReturnStatus!=0){//不等，需要修正
		char LocalDriveName[MAX_PATHNAME_LEN], LocalDirName[MAX_PATHNAME_LEN], LocalFilename[MAX_PATHNAME_LEN];//保存文件信息
		SplitPath (pErrMsg, LocalDriveName, LocalDirName, LocalFilename);
	  if(LocalDriveName[0]!=0x0){//有盘符，定绝对路径
	  	sprintf(pErrMsg,"%s\\%s",LocalDriveName, LocalDirName);
	  	}
	  else{
	  	sprintf(pErrMsg,"%s",LocalDirName);
	  	};
	  nReturnStatus=SetDir(pErrMsg);
	  if(nReturnStatus<0) {
  		sprintf(pErrMsg,"根据注册表信息设置路径出错！");//显示系统出错信息
  		return -1;
	    };
	  strcpy(ExecuteBeginDir,pErrMsg);//修改
  	};
  //ShowSystemErrorMsg(1,1,ExecuteBeginDir);
  return 0;
}

//强制注册自动运行的信息
int ForceRegKeyAutoRun(char *pSubKey,char *pRunMsg,char *pErrMsg)
{
  /*
	int nReturnStatus;//保存函数调用返回状态
	
	nReturnStatus = RegWriteString (REGKEY_HKLM,
																	"SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Run", pSubKey,
																	pRunMsg);
	if(nReturnStatus<0){//错误了
		sprintf(pErrMsg,"写入注册表信息出现错误！");//显示系统出错信息
		return -1;
		};*/
  return 0;
}

//执行外部应用程序
int ExecuteExternalProgram(char *pFilename)
{
	int nReturnStatus;//保存调用返回状态
	char LocalDriveName[MAX_PATHNAME_LEN], LocalDirName[MAX_PATHNAME_LEN], LocalFilename[MAX_PATHNAME_LEN];//保存文件信息
	char LocalBeginDir[MAX_PATHNAME_LEN];//保存当前路径
	int nChangedDirOrnot;//目录是否改变了

  //处理执行前路径
  nReturnStatus=GetModuleDir (__CVIUserHInst,LocalBeginDir);
  if(nReturnStatus<0) {
  	ShowSystemErrorMsg(1,1,"记录当前路径出错！");//显示系统出错信息
    return -1;
    };

	SplitPath (pFilename, LocalDriveName, LocalDirName, LocalFilename);
  if(LocalDriveName[0]!=0x0){//有盘符，定绝对路径
  	sprintf(SystemMsg,"%s\\%s",LocalDriveName, LocalDirName);
  	}
  else{
  	sprintf(SystemMsg,"%s",LocalDirName);
  	};
  if(SystemMsg[0]!=0x0){//非空，有路径
	  nReturnStatus=SetDir(SystemMsg);
	  if(nReturnStatus<0) {
	    ShowSystemErrorMsg(1,1,"系统路径设置出错！");
	    };
	  nChangedDirOrnot=1;
	  }
	else{
		nChangedDirOrnot=0;
		};

  TimerRocketOnOff(0);//关闭时钟
	MouseMoveConfigOff();//关闭鼠标移动显示
	nReturnStatus = system (LocalFilename);
	//nReturnStatus = LaunchExecutableEx (LocalFilename, LE_SHOWMINNOACTIVE, NULL);
  if(nReturnStatus<0){
  	DisplayErrorMsg(nReturnStatus);
  	};
  SystemMode=MODENONE;
  MouseMoveConfigOn();//打开鼠标移动显示
  TimerRocketOnOff(1);//打开时钟
  
  //恢复路径
  if(nChangedDirOrnot==1){
	  nReturnStatus=SetDir(LocalBeginDir);
	  if(nReturnStatus<0) {
	    ShowSystemErrorMsg(1,1,"设定当前路径出错！");
	    return -1;
	    };
	  };
  return 0;
}

//执行外部应用程序
int ExecuteExternalProgram2(char *pFilename,char *pParam)
{
	int nReturnStatus;//保存调用返回状态
	char LocalDriveName[MAX_PATHNAME_LEN], LocalDirName[MAX_PATHNAME_LEN], LocalFilename[MAX_PATHNAME_LEN];//保存文件信息
	char LocalBeginDir[MAX_PATHNAME_LEN];//保存当前路径
	int nChangedDirOrnot;//目录是否改变了
	int i,len,j;
	char tempfilename[256];

  //处理执行前路径
  nReturnStatus=GetModuleDir (__CVIUserHInst,LocalBeginDir);
  if(nReturnStatus<0) {
  	ShowSystemErrorMsg(1,1,"记录当前路径出错！");//显示系统出错信息
    return -1;
    };

	SplitPath (pFilename, LocalDriveName, LocalDirName, LocalFilename);
  if(LocalDriveName[0]!=0x0){//有盘符，定绝对路径
  	sprintf(SystemMsg,"%s\\%s",LocalDriveName, LocalDirName);
  	}
  else{
  	sprintf(SystemMsg,"%s",LocalDirName);
  	};
  if(SystemMsg[0]!=0x0){//非空，有路径
	  nReturnStatus=SetDir(SystemMsg);
	  if(nReturnStatus<0) {
	    ShowSystemErrorMsg(1,1,"系统路径设置出错！");
	    };
	  nChangedDirOrnot=1;
	  }
	else{
		nChangedDirOrnot=0;
		};

  TimerRocketOnOff(0);//关闭时钟
	MouseMoveConfigOff();//关闭鼠标移动显示
	
	//SplitPath (pFilename, LocalDriveName, LocalDirName, LocalFilename); 

//    len = strlen(pParam);
//	for(i=len-1; i>0; i--)
//	{
//		if(pParam[i]=='\\')
//			break;
//	}
//	memset(tempfilename,0,256);   
//	if(i==0)
//	   tempfilename[0]=0;
//	else
//	{
//		for(j=i+1; j<len; j++)
//			tempfilename[j-i-1]= pParam[j];
//		
//		tempfilename[len]=0;
//			
//	}
    
	sprintf(SystemMsg,"%s %s",LocalFilename,pParam);
	nReturnStatus = system (SystemMsg);
	//nReturnStatus = LaunchExecutableEx (LocalFilename, LE_SHOWMINNOACTIVE, NULL);
  if(nReturnStatus<0){
  	DisplayErrorMsg(nReturnStatus);
  	};
  SystemMode=MODENONE;
  MouseMoveConfigOn();//打开鼠标移动显示
  TimerRocketOnOff(1);//打开时钟
  
  //恢复路径
  if(nChangedDirOrnot==1){
	  nReturnStatus=SetDir(LocalBeginDir);
	  if(nReturnStatus<0) {
	    ShowSystemErrorMsg(1,1,"设定当前路径出错！");
	    return -1;
	    };
	  };
  return 0;
}

//执行外部应用程序
int LaunchExecutableProgram(char *pFilename)
{
	int nReturnStatus;//保存调用返回状态
	char LocalDriveName[MAX_PATHNAME_LEN], LocalDirName[MAX_PATHNAME_LEN], LocalFilename[MAX_PATHNAME_LEN];//保存文件信息
	char LocalBeginDir[MAX_PATHNAME_LEN];//保存当前路径
	int nChangedDirOrnot;//目录是否改变了

  //处理执行前路径
  nReturnStatus=GetModuleDir (__CVIUserHInst,LocalBeginDir);
  if(nReturnStatus<0) {
  	ShowSystemErrorMsg(1,1,"记录当前路径出错！");//显示系统出错信息
    return -1;
    };

	SplitPath (pFilename, LocalDriveName, LocalDirName, LocalFilename);
  if(LocalDriveName[0]!=0x0){//有盘符，定绝对路径
  	sprintf(SystemMsg,"%s\\%s",LocalDriveName, LocalDirName);
  	}
  else{
  	sprintf(SystemMsg,"%s",LocalDirName);
  	};
  if(SystemMsg[0]!=0x0){//非空，有路径
	  nReturnStatus=SetDir(SystemMsg);
	  if(nReturnStatus<0) {
	    ShowSystemErrorMsg(1,1,"系统路径设置出错！");
	    };
	  nChangedDirOrnot=1;
	  }
	else{
		nChangedDirOrnot=0;
		};

  TimerRocketOnOff(0);//关闭时钟
	MouseMoveConfigOff();//关闭鼠标移动显示
    
	nReturnStatus = LaunchExecutableEx (LocalFilename, LE_HIDE, NULL);
  if(nReturnStatus<0){
  	DisplayErrorMsg(nReturnStatus);
  	};
  SystemMode=MODENONE;
  MouseMoveConfigOn();//打开鼠标移动显示
  TimerRocketOnOff(1);//打开时钟
  
  //恢复路径
  if(nChangedDirOrnot==1){
	  nReturnStatus=SetDir(LocalBeginDir);
	  if(nReturnStatus<0) {
	    ShowSystemErrorMsg(1,1,"设定当前路径出错！");
	    return -1;
	    };
	  };
  return 0;
}

//退出系统并关机
int MyShutdownWindows(void)
{
	HANDLE hToken; 
	TOKEN_PRIVILEGES tkp; 
	int nReturnStatus;//函数调用返回状态
	
	// Get a token for this process. 
	nReturnStatus=OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken);
	if (!nReturnStatus) {
	  ShowSystemErrorMsg(1,1,"OpenProcessToken!"); 
	  return -1;
	  };
 
	// Get the LUID for the shutdown privilege. 
	LookupPrivilegeValue(NULL, SE_SHUTDOWN_NAME,&tkp.Privileges[0].Luid); 
 
	tkp.PrivilegeCount = 1;  // one privilege to set    
	tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED; 
 
	// Get the shutdown privilege for this process. 
 
	AdjustTokenPrivileges(hToken, FALSE, &tkp, 0, (PTOKEN_PRIVILEGES)NULL, 0); 
	// Cannot test the return value of AdjustTokenPrivileges. 
	nReturnStatus=GetLastError();
	if (nReturnStatus!= ERROR_SUCCESS){
	  ShowSystemErrorMsg(1,1,"AdjustTokenPrivileges!"); 
	  return -1;
	  };
 
	// Shut down the system and force all applications to close. 
	nReturnStatus=ExitWindowsEx(EWX_POWEROFF | EWX_FORCE, 0);
	if (!nReturnStatus) {
	  ShowSystemErrorMsg(1,1,"ExitWindowsEx"); 
	  return -1;
	  };
	return 0;
}

//选项面板回调函数：子系统维护
int CVICALLBACK OptionsPanelSubSysTitlesCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  
	switch (event) {
		case EVENT_COMMIT:
			nReturnStatus=ManageSubSystemTitles(panel);//子系统标题管理
			if(nReturnStatus<0){//有错误产生，已经处理了显示消息
				return -1;
				};
			break;
		};
	return 0;
}

//选项面板回调函数：取消按钮
int CVICALLBACK OptionsPanelCancelCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			QuitUserInterface(1);
			break;
		}
	return 0;
}

//选项面板回调函数：确定按钮
int CVICALLBACK OptionsPanelOKCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  switch (event){
    case EVENT_COMMIT:
    	GetCtrlVal (panel, OPTIONS_CHECKBOX_SHUTDOWN,&nShutDownOnoff);//退出后是否强制关机
    	GetCtrlVal (panel, OPTIONS_RING_CHECKSTART,&nCheckStartOnoff);//运行后身份核查方式
    	GetCtrlVal (panel, OPTIONS_CHECKBOX_BIT,&nBitStartOnoff);//运行后是否进行自检测
			QuitUserInterface(0);
			break;
		}
	return 0;
}

//提取起始目录
/*int GetBeginPath(char *pPath)
{
  FILE *pfr;//保存读文件指针
  //int nReturnStatus;//保存调用返回状态
	char LocalFilename[MAX_PATHNAME_LEN];//保存临时文件路径
	char *pStr;//临时指针
  
  sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,PATHINITFILENAME);
  pfr=fopen(LocalFilename,"rt");//打开配置文件。
  if(pfr==NULL){
    //sprintf(SystemMsg,"不能够打开配置文件〖%s〗！",LocalFilename);
		//ShowSystemErrorMsg(1,1,SystemMsg);
    return -1;
    };
	pStr = fgets (pPath, MAX_PATHNAME_LEN, pfr);//fscanf (fpr, "\"%s\"", pPath);
  if(pStr==NULL){
    sprintf(SystemMsg,"无法读取配置文件〖%s〗！",LocalFilename);
		ShowSystemErrorMsg(1,1,SystemMsg);
		fclose(pfr);
		return -1;
    };

	fclose(pfr);
  return 0;
}	 */

//操作员向导面板回调函数：取消按钮
int CVICALLBACK Wizard0PanelCBCanelCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			HidePanel(panel);
			QuitUserInterface(0);
			break;
		}
	return 0;
}

//操作员向导面板回调函数：自检测
int CVICALLBACK Wizard0PanelCBSysCheckCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			//ExecuteSysCheck();//执行系统自检测
			break;
		}
	return 0;
}

//操作员向导面板回调函数：下一步按钮
int CVICALLBACK Wizard0PanelCBNextCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;//函数调用返回句柄
	
	switch (event) {
		case EVENT_COMMIT:
			HidePanel(panel);
			//QuitUserInterface(1);
			nReturnStatus=DisplayOperatorWizard1Panel();//显示操作员向导1
			if(nReturnStatus<0){//出现错误
				DisplayPanel(panel);
				//DisplayOperatorWizard0Panel(0);//显示操作员向导0
				break;
				};
			break;
		}
	return 0;
}

//操作员向导1面板回调函数：UUT选择
int CVICALLBACK Wizard1PanelRingUUTSCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nIndex;//控件数值
	int nReturnStatus;//函数调用返回句柄
	
	switch (event) {
		case EVENT_COMMIT:
			GetCtrlVal (panel, control, &nIndex);
			nReturnStatus=GetUUTsInfosFromDatabaseTable(nIndex,&CurrentUUT);//根据索引数值从数据库表信息中获取UUT信息
			if(nReturnStatus<0){
				ShowDatabaseErrMsg();
				break;
				};
			nReturnStatus=GetSeqFilenameFromUUTInfos(nWorkMode,&CurrentUUT,SystemMsg);//根据工作模式与UUT信息获取对应的测试序列名称
			if(nReturnStatus<0){
				break;
				};
			SetCtrlVal (panel, WIZARD1_STRING_SEQFILENAME,SystemMsg);
			//DisplayImageFile (panel, WIZARD1_PICTURE_UUT, CurrentUUT.BitmapFilename);
			nUUTIndex=nIndex;
			break;
		}
	return 0;
}

//操作员向导1面板回调函数：下一步按钮
int CVICALLBACK Wizard1PanelCBNextCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;//函数调用返回句柄

	switch (event) {
		case EVENT_COMMIT:
			switch(nWorkMode){//工作模式选择
				case E_ALONE://仪器独立使用方式
					{
					char LocalFilename[MAX_PATHNAME_LEN];//保存文件名称
					nReturnStatus=GetUUTsInfosFromDatabaseTable(nUUTIndex,&CurrentUUT);//根据索引数值从数据库表信息中获取UUT信息
					if(nReturnStatus<0){
						ShowDatabaseErrMsg();
						return -1;
						};
					strcpy(LocalFilename,CurrentUUT.AutomaticSeqFilename);
		      nReturnStatus=ExecuteExternalProgram2(CurrSet->Items[CurrSet->nCurrentNum].SeqeditFilename,LocalFilename);//执行外部应用程序
				  if(nReturnStatus<0){
				  	return -1;
				  	};
					}		
					break;
				default://其他执行方式的处理
					HidePanel(panel);
					nReturnStatus=DisplayOperatorWizard2Panel();//显示操作员向导1
					if(nReturnStatus<0){//出现错误
						DisplayPanel(panel);
						break;
						}
					break;
				};
			break;
		}
	return 0;
}

//操作员向导1面板回调函数：上一步按钮
int CVICALLBACK Wizard1PanelCBPrevCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			InstallPopup(nWizard0PanelHandle);
			HidePanel(panel);
			SetActivePanel (nWizard0PanelHandle);
			/*
			QuitUserInterface(1);
			DisplayOperatorWizard0Panel(0);//显示操作员向导0*/
			break;
		}
	return 0;
}

//操作员向导1面板回调函数：取消按钮
int CVICALLBACK Wizard1PanelCBCanelCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			HidePanel(panel);
			QuitUserInterface(0);
			break;
		}
	return 0;
}

//〖函数功能〗：显示操作员向导1，返回：0,正确;else,错误.
int DisplayOperatorWizard1Panel(void)
{
 // int i;//临时循环变量
  int nReturnStatus;//函数调用返回句柄

  //提取UUT信息并显示
	SetWaitCursor (0);
//    nReturnStatus=ExtractAndShowUUTsInfos(nWizard1PanelHandle,WIZARD1_RING_UUTS);//提取UUT信息并显示
//    SetWaitCursor (0);
//	if(nReturnStatus<0){
//		ShowDatabaseErrMsg(); 
//		return -1;
//		};

	if(nWorkMode<0) nWorkMode=0;
	else if(nWorkMode>=MAX_WORKMODE_NUM) nWorkMode=MAX_WORKMODE_NUM-1;
	//ResetTextBox(nWizard1PanelHandle, WIZARD1_TEXTMSG_TIPS, WorkModes[nWorkMode].Msg);//帮助提示	
	SetCtrlVal (nWizard1PanelHandle, WIZARD1_TEXTMSG_TIPS, WorkModes[nWorkMode].Msg);//帮助提示
	switch(nWorkMode){
		case E_AUTOMATIC://自动测试方式
		case E_TIME://时间表执行方式
		default:
			switch(nDiagMode){
				case DIAG_ONLINE://在线
					SetCtrlAttribute (nWizard1PanelHandle, WIZARD1_CB_DIAG, ATTR_DIMMED, 1);//诊断按钮无效
					break;
				case DIAG_OFFLINE://离线
				default:
					SetCtrlAttribute (nWizard1PanelHandle, WIZARD1_CB_DIAG, ATTR_DIMMED, 0);//诊断按钮有效
				  break;
				};
			break;
		case E_ALONE:
			SetCtrlAttribute (nWizard1PanelHandle, WIZARD1_CB_DIAG, ATTR_DIMMED, 1);//诊断按钮无效
			break;
		};

	Wizard1PanelRingUUTSCallback(nWizard1PanelHandle,WIZARD1_RING_UUTS,EVENT_COMMIT,NULL,0,0);
  //DisplayPanel(nWizard1PanelHandle);
  nReturnStatus = InstallPopup(nWizard1PanelHandle);
	SetActivePanel (nWizard1PanelHandle);
	//RunUserInterface();
  return 0;
}

//小向导2面板回调函数：输入UUT序列号信息
int CVICALLBACK Wizard2PanelStringUUTSerialNumCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nLength;//保存输入字符串长度
	switch (event) {
		case EVENT_COMMIT:
			GetCtrlVal (panel, control, SystemMsg);
			nLength=strlen(SystemMsg);
			if(nLength<=0){
				ShowSystemErrorMsg(1,1,"请输入UUT序列号信息！");
				SetActiveCtrl(panel,control);
				break;
				}
			else if(nLength>=MAX_UUT_MSG){
				ShowSystemErrorMsg(1,1,"您输入的UUT序列号字符串信息太长了！");
				break;
				};
			strcpy(MetricInfos.UUTSerialNum,SystemMsg);
			break;
		}
	return 0;
}

//小向导2面板回调函数：输入测试地点信息
int CVICALLBACK Wizard2PanelStringPlaceCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nLength;//保存输入字符串长度
	switch (event) {
		case EVENT_COMMIT:
			GetCtrlVal (panel, control, SystemMsg);
			nLength=strlen(SystemMsg);
			if(nLength<=0){
				ShowSystemErrorMsg(1,1,"请输入测试地点信息！");
				SetActiveCtrl(panel,control);
				break;
				}
			else if(nLength>=MAX_PLACENAME_CHARS){
				ShowSystemErrorMsg(1,1,"您输入的测试地点字符串信息太长了！");
				break;
				};
			strcpy(MetricInfos.Place,SystemMsg);
			break;
		}
	return 0;
}

//小向导2面板回调函数：输入温度信息
int CVICALLBACK Wizard2PanelStringTemperatureCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nLength;//保存输入字符串长度
	switch (event) {
		case EVENT_COMMIT:
			GetCtrlVal (panel, control, SystemMsg);
			nLength=strlen(SystemMsg);
			if(nLength<=0){
				ShowSystemErrorMsg(1,1,"请输入温度信息！");
				SetActiveCtrl(panel,control);
				break;
				}
			else if(nLength>=MAX_TEMPERATURE_CHARS){
				ShowSystemErrorMsg(1,1,"您输入的温度字符串信息太长了！");
				break;
				};
			MetricInfos.Temperature=atof(SystemMsg);//strcpy(MetricInfos.Temperature,SystemMsg);
			break;
		}
	return 0;
}

//小向导2面板回调函数：输入湿度信息
int CVICALLBACK Wizard2PanelStringHumidityCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nLength;//保存输入字符串长度
	switch (event) {
		case EVENT_COMMIT:
			GetCtrlVal (panel, control, SystemMsg);
			nLength=strlen(SystemMsg);
			if(nLength<=0){
				ShowSystemErrorMsg(1,1,"请输入湿度信息！");
				SetActiveCtrl(panel,control);
				break;
				}
			else if(nLength>=MAX_HUMIDITY_CHARS){
				ShowSystemErrorMsg(1,1,"您输入的湿度字符串信息太长了！");
				break;
				};
			MetricInfos.Humidity = atof(SystemMsg);
			//strcpy(MetricInfos.Humidity,SystemMsg);
			break;
		}
	return 0;
}

//小向导2面板回调函数：输入部队名称信息
int CVICALLBACK Wizard2PanelStringArmyNameCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nLength;//保存输入字符串长度
	
	switch (event) {
		case EVENT_COMMIT:
			GetCtrlVal (panel, control, SystemMsg);
			nLength=strlen(SystemMsg);
			if(nLength<=0){
				ShowSystemErrorMsg(1,1,"请输入部队名称信息！");
				SetActiveCtrl(panel,control);
				break;
				}
			else if(nLength>=MAX_ARMYNAME_LEN){
				ShowSystemErrorMsg(1,1,"您输入的部队名称字符串信息太长了！");
				break;
				};
			strcpy(MetricInfos.ArmyName,SystemMsg);
			break;
		}
	return 0;
}


//小向导2面板回调函数：输入装备编号信息
int CVICALLBACK Wizard2PanelStringPlaneNumCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nLength;//保存输入字符串长度
	switch (event) {
		case EVENT_COMMIT:
			GetCtrlVal (panel, control, SystemMsg);
			nLength=strlen(SystemMsg);
			if(nLength<=0){
				ShowSystemErrorMsg(1,1,"请输入装备编号信息！");
				SetActiveCtrl(panel,control);
				break;
				}
			else if(nLength>=MAX_PLANENUM_LEN){
				ShowSystemErrorMsg(1,1,"您输入的装备编号字符串信息太长了！");
				break;
				};
			strcpy(MetricInfos.PlaneNum,SystemMsg);
			break;
		}
	return 0;
}

//保存所有的计量信息
int SaveAllMetricInfosWithNoMsg(void)
{
  FILE *fpw;//保存写文件指针
  int nReturnStatus;//保存调用返回状态
	char LocalFilename[MAX_PATHNAME_LEN];//保存临时文件路径

  sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,METRICINFOSTFILENAME);

  fpw=fopen(LocalFilename,"wb");
  if(fpw==NULL){
    return -1;
    };

  nReturnStatus = fwrite(&MetricInfos, sizeof(METRICINFOS), 1, fpw);//用户计量信息
  if(nReturnStatus!=1){
    fclose(fpw);
    return -1;
    };
  nReturnStatus = fwrite(&CurrentUUT, sizeof(UUTINFO), 1, fpw);//当前UUT的信息
  if(nReturnStatus!=1){
    fclose(fpw);
    return -1;
    };
  nReturnStatus = fwrite(&nWorkMode, sizeof(EXECUTEMODE), 1, fpw);//当前UUT的信息
  if(nReturnStatus!=1){
    fclose(fpw);
    return -1;
    };
  nReturnStatus = fwrite(&nDiagMode, sizeof(DIAGMODE), 1, fpw);//当前UUT的信息
  if(nReturnStatus!=1){
    fclose(fpw);
    return -1;
    };
	fclose(fpw);
  return 0;
}

//检查所有的输入项是否符合要求
int CheckAllMetricInfos(int panel)
{
  int nLength;//保存输入字符串长度

	GetCtrlVal (panel,WIZARD2_STRING_ARMYNAME, SystemMsg);
	nLength=strlen(SystemMsg);
	if(nLength<=0){
		ShowSystemErrorMsg(1,1,"请输入部队名称信息！");
		SetActiveCtrl(panel,WIZARD2_STRING_PLANENUM);
		return -1;
		}
	else if(nLength>=MAX_ARMYNAME_LEN){
		ShowSystemErrorMsg(1,1,"您输入的部队名称字符串信息太长了！");
		return -1;
		};
	strcpy(MetricInfos.ArmyName,SystemMsg);
	
	GetCtrlVal (panel,WIZARD2_STRING_PLANENUM, SystemMsg);
	nLength=strlen(SystemMsg);
	if(nLength<=0){
		ShowSystemErrorMsg(1,1,"请输入装备编号信息！");
		SetActiveCtrl(panel,WIZARD2_STRING_PLANENUM);
		return -1;
		}
	else if(nLength>=MAX_PLANENUM_LEN){
		ShowSystemErrorMsg(1,1,"您输入的装备编号字符串信息太长了！");
		return -1;
		};
	strcpy(MetricInfos.PlaneNum,SystemMsg);
  
	GetCtrlVal (panel, WIZARD2_STRING_UUT_SN, SystemMsg);
	nLength=strlen(SystemMsg);
	if(nLength<=0){
		ShowSystemErrorMsg(1,1,"请输入UUT序列号信息！");
		SetActiveCtrl(panel,WIZARD2_STRING_UUT_SN);
		return -1;
		}
	else if(nLength>=MAX_UUT_MSG){
		ShowSystemErrorMsg(1,1,"您输入的UUT序列号字符串信息太长了！");
		return -1;
		};
	strcpy(MetricInfos.UUTSerialNum,SystemMsg);
  
	GetCtrlVal (panel, WIZARD2_STRING_SHIDU, SystemMsg);
	nLength=strlen(SystemMsg);
	if(nLength<=0){
		ShowSystemErrorMsg(1,1,"请输入湿度信息！");
		SetActiveCtrl(panel,WIZARD2_STRING_SHIDU);
		return -1;
		}
	else if(nLength>=MAX_HUMIDITY_CHARS){
		ShowSystemErrorMsg(1,1,"您输入的湿度字符串信息太长了！");
		return -1;
		};
	MetricInfos.Humidity=atof(SystemMsg);//strcpy(MetricInfos.Humidity,SystemMsg);
  
	GetCtrlVal (panel, WIZARD2_STRING_WENDU, SystemMsg);
	nLength=strlen(SystemMsg);
	if(nLength<=0){
		ShowSystemErrorMsg(1,1,"请输入温度信息！");
		SetActiveCtrl(panel,WIZARD2_STRING_WENDU);
		return -1;
		}
	else if(nLength>=MAX_TEMPERATURE_CHARS){
		ShowSystemErrorMsg(1,1,"您输入的温度字符串信息太长了！");
		return -1;
		};
	//strcpy(MetricInfos.Temperature,SystemMsg);
	MetricInfos.Temperature=atof(SystemMsg);

	GetCtrlVal (panel, WIZARD2_STRING_PLACE, SystemMsg);
	nLength=strlen(SystemMsg);
	if(nLength<=0){
		ShowSystemErrorMsg(1,1,"请输入测试地点信息！");
		SetActiveCtrl(panel,WIZARD2_STRING_PLACE);
		return -1;
		}
	else if(nLength>=MAX_PLACENAME_CHARS){
		ShowSystemErrorMsg(1,1,"您输入的测试地点字符串信息太长了！");
		return -1;
		};
	strcpy(MetricInfos.Place,SystemMsg);
  
  return 0;
}

//小向导2面板回调函数：下一步按钮
int CVICALLBACK Wizard2PanelCBNextCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;//函数调用返回状态
	
	switch (event) {
		case EVENT_COMMIT:
		  nReturnStatus=CheckAllMetricInfos(panel);//检查所有的输入项是否符合要求
		  if(nReturnStatus<0){
		  	break;
		  	};
			nReturnStatus=SaveAllMetricInfosWithNoMsg();//保存所有的计量信息
		  if(nReturnStatus<0){
		  	break;
		  	};
			switch(nWorkMode){//工作模式选择
				default:
					ShowSystemErrorMsg(1,1,"Not ready!");
					break;
				case E_AUTOMATIC://自动测试方式
					//HidePanel(panel);
				  sprintf(ThreadBuf,"%s %d",CurrentUUT.AutomaticSeqFilename,nWorkMode);
		      nReturnStatus=ExecuteExternalProgram2(CurrSet->Items[CurrSet->nCurrentNum].AutomeasFilename,ThreadBuf);//执行外部应用程序
				  if(nReturnStatus<0){
				  	return -1;
				  	};
					if(nDiagMode==DIAG_ONLINE){//在线模式
						nReturnStatus=CommandButtonDataAnalyzeCallback (nMainPanelHandle,MAINPANEL_CB_DATAANA,EVENT_COMMIT,NULL,0,0);//调用分析处理软件。
						if(nReturnStatus<0){
							//MinimizeAllWindows();//关闭当前进程的所有窗口
							//DisplayPanel(panel);
							break;
							};
						};
					//MinimizeAllWindows();//关闭当前进程的所有窗口
					//DisplayPanel(panel);
					break;
				case E_TIME://时间表执行方式
					//HidePanel(panel);
					//nReturnStatus=DisplayOperatorTimeSeqPanel();//显示时间序列模式执行面板
					/*if(nReturnStatus<0){
						DisplayPanel(panel);
						return -1;
						};*/
					sprintf(ThreadBuf,"%s %d",CurrentUUT.AutomaticSeqFilename,nWorkMode);
		      nReturnStatus=ExecuteExternalProgram2(CurrSet->Items[CurrSet->nCurrentNum].AutomeasFilename,ThreadBuf);//执行外部应用程序
				  if(nReturnStatus<0){
				  	return -1;
				  	};
					break;
				};
			break;
		}
	return 0;
}

//小向导2面板回调函数：上一步按钮
int CVICALLBACK Wizard2PanelCBPrevCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			InstallPopup(nWizard1PanelHandle);
			HidePanel(panel);
			SetActivePanel (nWizard1PanelHandle);
			break;
		}
	return 0;
}

//小向导2面板回调函数：关闭按钮
int CVICALLBACK Wizard2PanelCBCloseCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			HidePanel(panel);
			QuitUserInterface(0);
			break;
		}
	return 0;
}

//操作员向导1面板回调函数：故障诊断
int CVICALLBACK Wizard1PanelCBDiagCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			CommandButtonDataAnalyzeCallback (nMainPanelHandle,MAINPANEL_CB_DATAANA,EVENT_COMMIT,NULL,0,0);//调用分析处理软件
			break;
		}
	return 0;
}

//操作员向导1面板回调函数：诊断模式选择
int CVICALLBACK Wizard1PanelRingDiagCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nValue;//返回控件变量
	
	switch (event) {
		case EVENT_COMMIT:
			GetCtrlVal (panel, control, &nValue);
			nDiagMode=nValue;
			switch(nDiagMode){
				case DIAG_ONLINE://在线
					SetCtrlAttribute (panel, WIZARD1_CB_DIAG, ATTR_DIMMED, 1);//诊断按钮无效
					break;
				case DIAG_OFFLINE://离线
				default:
					SetCtrlAttribute (panel, WIZARD1_CB_DIAG, ATTR_DIMMED, 0);//诊断按钮无效
				  break;
				};
			break;
		}
	return 0;
}

//操作员向导1面板回调函数：工作模式选择
int CVICALLBACK Wizard1PanelRingWorkModeCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nValue;//返回数值
	int nReturnStatus;//函数调用返回状态
	
	switch (event) {
		case EVENT_VAL_CHANGED:
			GetCtrlVal (panel, control, &nValue);
			nWorkMode=nValue;
			if(nWorkMode<0) nWorkMode=0;
			else if(nWorkMode>=MAX_WORKMODE_NUM) nWorkMode=MAX_WORKMODE_NUM-1;
			SetCtrlVal (panel, WIZARD1_TEXTMSG_TIPS, WorkModes[nWorkMode].Msg);//帮助提示
			nReturnStatus=GetSeqFilenameFromUUTInfos(nWorkMode,&CurrentUUT,SystemMsg);//根据工作模式与UUT信息获取对应的测试序列名称
			if(nReturnStatus<0){
				break;
				};
			SetCtrlVal (panel, WIZARD1_STRING_SEQFILENAME,SystemMsg);
			
			switch(nWorkMode){
				case E_AUTOMATIC://自动测试方式
				case E_TIME://时间表执行方式
				default:
					SetCtrlAttribute (panel, WIZARD1_RING_UUTS, ATTR_DIMMED, 0);//UUT可选
					
					//诊断模式有效
					switch(nDiagMode){
						case DIAG_ONLINE://在线
							SetCtrlAttribute (panel, WIZARD1_CB_DIAG, ATTR_DIMMED, 1);//诊断按钮无效
							break;
						case DIAG_OFFLINE://离线
						default:
							SetCtrlAttribute (panel, WIZARD1_CB_DIAG, ATTR_DIMMED, 0);//诊断按钮有效
						  break;
						};
					break;
				case E_ALONE://仪器独立使用
					SetCtrlAttribute (panel, WIZARD1_RING_UUTS, ATTR_DIMMED, 1);//UUT不可选
					SetCtrlAttribute (panel, WIZARD1_CB_DIAG, ATTR_DIMMED, 1);//诊断按钮无效
					break;
				};
			break;
		}
	return 0;
}

//〖函数功能〗：显示操作员向导2，返回：0,正常;else,错误.
int DisplayOperatorWizard2Panel(void)
{
	int nReturnStatus;//保存函数调用返回状态	
	
	SetCtrlVal (nWizard2PanelHandle, WIZARD2_STRING_ARMYNAME,MetricInfos.ArmyName);//部队名称
	SetCtrlVal (nWizard2PanelHandle, WIZARD2_STRING_PLANENUM,MetricInfos.PlaneNum);//装备编号
	
	strcpy(MetricInfos.UUTTitle,CurrentUUT.Title);
	SetCtrlVal (nWizard2PanelHandle, WIZARD2_STRING_UUT_NAME,MetricInfos.UUTTitle);//UUT名称,只读
	SetCtrlVal (nWizard2PanelHandle, WIZARD2_STRING_UUT_SN,MetricInfos.UUTSerialNum);//UUT序列号
	
	strcpy(MetricInfos.Username,CurrentUser.Username);
	SetCtrlVal (nWizard2PanelHandle, WIZARD2_STRING_USER,MetricInfos.Username);//用户名称,只读
	
	{
	int nMonth,nDay,nYear;//系统日期变量
	GetSystemDate (&nMonth, &nDay, &nYear);
	sprintf(MetricInfos.Date,"%d年%d月%d日",nYear,nMonth,nDay);
	};
	
	SetCtrlVal (nWizard2PanelHandle, WIZARD2_STRING_MEASDATE,MetricInfos.Date);//测试日期,只读
	SetCtrlVal (nWizard2PanelHandle, WIZARD2_STRING_PLACE,MetricInfos.Place);//当前测试地点
	SetCtrlVal (nWizard2PanelHandle, WIZARD2_STRING_WENDU,MetricInfos.Temperature);//当前测试温度
	SetCtrlVal (nWizard2PanelHandle, WIZARD2_STRING_SHIDU,MetricInfos.Humidity);//当前测试湿度
	//DisplayPanel(nWizard2PanelHandle);
	nReturnStatus = InstallPopup(nWizard2PanelHandle);
	SetActivePanel (nWizard2PanelHandle);
  return 0;
}

//〖函数功能〗：显示数据访问错误信息
void ShowDatabaseErrMsg(void)
{
  ShowSystemErrorMsg(1,1,DBErrorMessage());
  return;
}

//根据工作模式与UUT信息获取对应的测试序列名称
int GetSeqFilenameFromUUTInfos(int nLocalWorkMode,UUTINFO *pUUT,char *pFilename)
{
	if(nLocalWorkMode==0){//自动测试
		sprintf(pFilename,"%s\\user\\%s",ExecuteBeginDir,pUUT->AutomaticSeqFilename);
		//strcpy(pFilename,pUUT->AutomaticSeqFilename);
		}
	
	return 0;
}

//根据索引数值从数据库表信息中获取UUT信息
int GetUUTsInfosFromDatabaseTable(int nIndex,UUTINFO *pUUT)
{
/*	int hStatement = 0;//Handle to SQL statement
	int nReturnStatus;//保存函数调用返回状态

  nReturnStatus = DBAllowFetchAnyDirection (hUUTsDBC, 1);
  if (nReturnStatus < 0){
  	return -1;
  	};

	sprintf (SystemMsg,"SELECT AutomaticSeqFilename,BitmapFilename,Title FROM UUTS WHERE nIndex=%d",nIndex);//Execute the statement
  hStatement = DBActivateSQL(hUUTsDBC, SystemMsg);//执行SQL语句
  if(hStatement <= 0) {
  	return -1;
  	};
   nReturnStatus = DBGetColCharBuffer (hStatement, 1, pUUT->AutomaticSeqFilename, MAX_UUT_MSG, "");
  if (nReturnStatus < 0){
  	DBDeactivateSQL (hStatement);//使SQL语句无效
  	return -1;
  	};
  nReturnStatus = DBGetColCharBuffer (hStatement, 2, pUUT->BitmapFilename, MAX_UUT_MSG, "");
  if (nReturnStatus < 0){
  	DBDeactivateSQL (hStatement);//使SQL语句无效
  	return -1;
  	};

  nReturnStatus = DBGetColCharBuffer (hStatement, 3, pUUT->Title, MAX_UUT_MSG, "");
  if (nReturnStatus < 0){
  	DBDeactivateSQL (hStatement);//使SQL语句无效
  	return -1;
  	};

  nReturnStatus = DBDeactivateSQL (hStatement);//使SQL语句无效
  if(nReturnStatus != DB_SUCCESS){
  	return -1;
  	};
  		 */
  return 0;
}

//提取UUT信息并显示
int ExtractAndShowUUTsInfos(int panel,int control)
{
	int i;
	int hStatement = 0;//Handle to SQL statement
	int nReturnStatus;//保存函数调用返回状态
	int nRecsNum;//记录的总个数
	char UUTName[MAX_STR_LENGTH];//UUT名称
	int nIndex;//索引数值
	int nDBReturnStatus;//返回状态
	int nActiveIndex;//记忆需要激活的位置

  nReturnStatus = DBAllowFetchAnyDirection (hUUTsDBC, 1);
  if (nReturnStatus < 0){
  	return -1;
  	};

	sprintf (SystemMsg,"SELECT Title,nIndex FROM UUTS ORDER BY nIndex DESC");//Execute the statement
  hStatement = DBActivateSQL(hUUTsDBC, SystemMsg);//执行SQL语句
  if(hStatement <= 0) {
  	return -1;
  	};
	nReturnStatus = DBBindColChar (hStatement, 1, MAX_STR_LENGTH, UUTName, &nDBReturnStatus, "");//名称
  if (nReturnStatus < 0){
  	DBDeactivateSQL (hStatement);//使SQL语句无效
  	return -1;
  	};
	nReturnStatus = DBBindColInt (hStatement, 2, &nIndex, &nDBReturnStatus);//编号
  if (nReturnStatus < 0){
  	DBDeactivateSQL (hStatement);//使SQL语句无效
  	return -1;
  	};

  nRecsNum=DBNumberOfRecords(hStatement);
  if(nRecsNum==0){
	  DBDeactivateSQL(hStatement);//使SQL语句无效
  	return 1;//数据库为空!
  	};
  
  nReturnStatus=DBFetchRandom(hStatement, nRecsNum);
  if(nReturnStatus != DB_SUCCESS){
  	DBDeactivateSQL (hStatement);//使SQL语句无效
  	return -1;
  	};
  ClearListCtrl (panel,control);//清除已有列表内容
  nActiveIndex=0;
	for(i=0; i<nRecsNum; i++){//所有记录
		InsertListItem (panel, control, -1, UUTName, nIndex);
    nReturnStatus=DBFetchPrev(hStatement);
    if(nReturnStatus == DB_EOF){
    	break;
    	};
    if(nReturnStatus != DB_SUCCESS){
    	DBDeactivateSQL (hStatement);//使SQL语句无效
    	return -1;
    	};
    if(nIndex==nUUTIndex){
    	nActiveIndex=i;
    	};
    };
	SetCtrlVal (panel, control, nUUTIndex);//选择位置
	
  nReturnStatus = DBDeactivateSQL (hStatement);//使SQL语句无效
  if(nReturnStatus != DB_SUCCESS){
  	return -1;
  	};
  return 0;
}

//主窗口回调函数：操作员向导
int CVICALLBACK CommandButtonOperatorCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;//保存调用返回状态
	
	switch (event) {
		case EVENT_COMMIT:
			if(nWizardOnoff==1){//记录向导是否已经在执行
				break;
				};
			MouseMoveConfigOff();//关闭鼠标移动显示
			nWizardOnoff=1;//记录向导是否已经在执行
			nReturnStatus=DisplayOperatorWizard0Panel(panel);//显示操作员向导0
			if(nReturnStatus==1){//引导正常
				};
			RunUserInterface();				
			nWizardOnoff=0;//记录向导是否已经在执行
			MouseMoveConfigOn();//打开鼠标移动显示
			break;
		}
	return 0;
}

//主窗口回调函数：在线帮助
int CVICALLBACK CommandButtonOnlineHelpCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//函数调用返回状态
	unsigned char LocalFilename[MAX_PATHNAME_LEN];//保存临时文件名称
	
	switch (event) {
		case EVENT_COMMIT:
			MouseMoveConfigOff();//关闭鼠标移动显示
			sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,ONLINEHELPFILE);
		  //nReturnStatus = ShowHtmlHelp (LocalFilename, HH_HELP_CONTEXT,(void *)HTMLHELPFILE_ID_MAIN);
			nReturnStatus = ShowHtmlHelp ("help\\help.chm", HH_DISPLAY_TOPIC, 0); //add0919
		  if(nReturnStatus !=0){
		    sprintf(SystemMsg,"调用帮助文件〖%s〗出错！",LocalFilename);
		    ShowSystemErrorMsg(1,1,SystemMsg);//显示系统出错信息
		    MouseMoveConfigOn();//打开鼠标移动显示
		    return -1;
		    };
			MouseMoveConfigOn();//打开鼠标移动显示
			break;
		};
	return 0;
}

//获取用户显示信息
void GetUserDisplayMsg(ZXCPASSWORD *pOneUser,char *pMsg)
{
	switch(pOneUser->nLevel){
		default:
		case 0:
			sprintf(pMsg,"〖%s〗:%s","操作员用户",pOneUser->Username);
			break;
		case 1:
			sprintf(pMsg,"〖%s〗:%s","管理员用户",pOneUser->Username);
			break;
		case 2:
			sprintf(pMsg,"〖%s〗:%s","专家级用户",pOneUser->Username);
			break;
		};
	return;
}

//操作平台窗口回调函数
int CVICALLBACK MainPanelCallback (int panel, int event, void *callbackData,
    int eventData1, int eventData2)
{
  switch (event) {
    case EVENT_KEYPRESS:
      switch(eventData1){
        case VAL_F1_VKEY://调用系统搭建软件。
          CommandButtonSysMakeCallback (nMainPanelHandle,MAINPANEL_CB_SYSMAKE,EVENT_COMMIT,NULL,0,0);
          break;
        case VAL_F2_VKEY://调用序列生成软件。
          CommandButtonSequenceEditCallback (nMainPanelHandle,MAINPANEL_CB_SEQEDIT,EVENT_COMMIT,NULL,0,0);
          break;
        case VAL_F3_VKEY://调用系统校准软件。
          CommandButtonSystemCalibrationCallback (nMainPanelHandle,MAINPANEL_CB_SYSCAL,EVENT_COMMIT,NULL,0,0);
          break;
        case VAL_F4_VKEY://调用自动检测软件。
          CommandButtonAutoCheckCallback (nMainPanelHandle,MAINPANEL_CB_AUTOCHECK,EVENT_COMMIT,NULL,0,0);
          break;
        case VAL_F5_VKEY://调用分析处理软件。
        	CommandButtonDataAnalyzeCallback (nMainPanelHandle,MAINPANEL_CB_DATAANA,EVENT_COMMIT,NULL,0,0);
        	break;
        case VAL_F6_VKEY://用户权限管理
          CommandButtonMUsersgCallback (nMainPanelHandle,MAINPANEL_CB_MUSERS,EVENT_COMMIT,NULL,0,0);
          break;
        case VAL_F7_VKEY://操作平台维护
        	CommandButtonOptionsCallback (nMainPanelHandle,MAINPANEL_CB_OPTIONS,EVENT_COMMIT,NULL,0,0);
          break;
        case VAL_F8_VKEY://系统性能检验
          CommandButtonSelftestCallback (nMainPanelHandle,MAINPANEL_CB_SELFTEST,EVENT_COMMIT,NULL,0,0);
          break;
        case VAL_F9_VKEY://操作员向导
          CommandButtonOperatorCallback  (nMainPanelHandle,MAINPANEL_CB_OPERATOR,EVENT_COMMIT,NULL,0,0);
	        break;
        case VAL_F10_VKEY://在线帮助
          CommandButtonOnlineHelpCallback  (nMainPanelHandle,MAINPANEL_CB_ONLINEHELP,EVENT_COMMIT,NULL,0,0);
	        break;
        case VAL_F11_VKEY://演示启动
          CommandButtonDemoCallback  (nMainPanelHandle,MAINPANEL_CB_DEMO,EVENT_COMMIT,NULL,0,0);
	        break;
        case VAL_ESC_VKEY://退出当前测试系统软件。
          CommandButtonQuitSystemCallback (nMainPanelHandle,MAINPANEL_CB_QUIT,EVENT_COMMIT,NULL,0,0);
          break;
        };
      break;
    }
  return 0;
}

//创建一个数据源，返回数值：0，失败；1，成功。
int CreateDataSource(char *pDataSourceName,char *pDescription,char *pDatabaseFilename,char *pDefaultPath)
{
	RETCODE retcode;//保存返回结果
	UCHAR *szDriver = "Microsoft Access Driver (*.mdb)";//保存驱动程序的名称
	
	sprintf(SystemMsg,"%s;DESCRIPTION=%s;DBQ=%s;DefaultDir=%s;",pDataSourceName,pDescription,pDatabaseFilename,pDefaultPath);
	retcode = SQLConfigDataSource(NULL,ODBC_ADD_SYS_DSN,szDriver,SystemMsg);
	return retcode;
}

//自动创建所有的数据源
int AutomaticCreateAllDataSources(void)
{
	int nReturnStatus;//函数调用返回状态
    sprintf(SystemMsg,"%s;DATABASE=mixerdaq;PORT=3306;SERVER=Localhost;UID=root;PWD=1;",DATA_DATABASE_SOURCE);
   	nReturnStatus=SQLConfigDataSource(NULL,ODBC_ADD_SYS_DSN, "MySQL ODBC 5.1 Driver",SystemMsg);
	  if(nReturnStatus==0){
    return -1;
    };
   Delay(1.0);
   nReturnStatus=CreateDataSource(SWITCH_DATABASE_SOURCE,"开关配置信息数据源","switch.mdb",ExecuteBeginDir);//创建数据源
   if(nReturnStatus==0){
    return -1;
    };
	  
	nReturnStatus=CreateDataSource(RESOURES_DATABASE_SOURCE,"测试资源信息数据源","resources.mdb",ExecuteBeginDir);//创建数据源
   if(nReturnStatus==0){
    return -1;
    }; 
	Delay(1.0);
    nReturnStatus=CreateDataSource(PARAMS_DATABASE_SOURCE,"测试参数数据库数据源","params.mdb",ExecuteBeginDir);//创建数据源
   if(nReturnStatus==0){
    return -1;
    };
	return 0;
}

//选项面板回调函数：重新注册
int CVICALLBACK OptionsPanelRegisterCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  
  switch (event){
    case EVENT_COMMIT:
    	nReturnStatus=ForceRegKeyAutoRun(EXECUTE_SUBKEY,ExecuteFilename,SystemMsg);//强制注册自动运行的信息
		  if(nReturnStatus<0){
				ShowSystemErrorMsg(1,1,SystemMsg);//显示系统出错信息
		    return -1;
		    };
			sprintf(TempOutputBuf,"已经以原始路径注册了：%s=\"%s\"！",EXECUTE_SUBKEY,ExecuteFilename);
			GenericMessagePopup ("提示", TempOutputBuf, "确定(__O)", NULL, NULL, 0, 0, 0,
													 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
      break;
    }
  return 0;
}

//选项面板回调函数：系统自检
int CVICALLBACK OptionsPanelSysCheckCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			//ExecuteSysCheck();//执行系统自检测
			break;
		}
	return 0;
}

//选项面板回调函数：创建数据源
int CVICALLBACK OptionsPanelDatabsesCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
  int nReturnStatus;//保存调用返回状态
  
	switch (event) {
		case EVENT_COMMIT:
			nReturnStatus=AutomaticCreateAllDataSources();//自动创建所有的数据源
			if(nReturnStatus<0){//有错误产生，已经处理了显示消息
				ShowSystemErrorMsg(1,1,"创建数据源出现错误！");//显示系统出错信息
				return -1;
				};
			GenericMessagePopup ("提示", "数据源创建成功了！", "确定(__O)", NULL, NULL, 0, 0, 0,
													 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
			break;
		};
	return 0;
}

//////////////////////////////////////////////////////////////////////////
//显示系统操作记录
void ShowAction (char *action)
{
  char TempBuf[MAX_MSG_NUM+80];//临时缓冲区
  int nHours,nMinutes,nSeconds;//保存当前的时间信息
  
  if(nShowActionOn == 0)//不显示
  	return;
  GetSystemTime (&nHours, &nMinutes, &nSeconds);
  sprintf (TempBuf,"%02d:%02d:%02d  %s\n",nHours,nMinutes,nSeconds,action);
	SetCtrlVal (nTimeSeqPanelHandle, TIMESEQ_TEXTBOX_HISTORY, TempBuf);
  return;
}

//退出时间序列执行系统
int QuitTimeSeqSystem(void)
{
  CloseSocket();//退出Socket
  DiscardMenuBar (nHistoryPopupMenuHandle);//删除弹出菜单
  DiscardPanel (nTimeSeqPanelHandle);//释放PANEL资源
  return 0;
}

//时间序列执行系统初始化
int InitTimeSeqSystem(int panel)
{
  nTimeSeqPanelHandle = LoadPanel(panel, MainUirFilename, TIMESEQ);
  if (nTimeSeqPanelHandle<0){
		ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
    return -1;
    };

  nHistoryPopupMenuHandle = LoadMenuBar (0, MainUirFilename, POPUPHIS);//装入TEXTBOX HISTORY弹出菜单
  if(nHistoryPopupMenuHandle <= 0){
    sprintf(SystemMsg,"装入TEXTBOX HISTORY弹出菜单错误，代码：%d",nHistoryPopupMenuHandle);
		ShowSystemErrorMsg(1,1,SystemMsg);
    DiscardPanel(nTimeSeqPanelHandle);
    return -1;
    };
	return 0;
}

//时间序列窗口回调函数：停止服务
int CVICALLBACK TimeSeqPanelStopServicesCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			if(nExecuteCommandsRunning==0){//指示状态
				ShowAction("正在停止中，请稍等···");
				return -1;
				};
			nExecuteCommandsRunning=0;//指示状态
			DowithThreadControls(0);//根据服务状态处理相应的控件
		  CloseSocket();//退出Socket
		  ShowAction("正在停止中···");
			break;
		}
	return 0;
}

//当停止线程时处理
void CVICALLBACK TimeSeqCleanupCallback(int poolHandle,int functionID, unsigned int event, int value,
                        void *callbackData)
{
  int nUsedSeconds;//使用的时间
  char LocalBuf[MAX_MSG_NUM];//临时缓冲区

  GetSystemTime(&nDaqStopHours, &nDaqStopMinutes, &nDaqStopSeconds);//获取结束时刻
  GetSystemDate(&nDaqStopMonth, &nDaqStopDays,&nDaqStopYear);
  nUsedSeconds=ComputeUsedTime(nDaqBeginHours,nDaqBeginMinutes,nDaqBeginSeconds,nDaqBeginYear,nDaqBeginMonth,nDaqBeginDays,
								nDaqStopHours,nDaqStopMinutes,nDaqStopSeconds,nDaqStopYear,nDaqStopMonth,nDaqStopDays);//计算耗时
  sprintf(LocalBuf,"时间序列线程结束，共耗时%d秒！",nUsedSeconds);
  ShowAction(LocalBuf);
    
  //下面允许用户显示一些信息
	DowithThreadControls(nExecuteCommandsRunning);//根据服务状态处理相应的控件
	nExecuteThreadStopOrnot=1;//指示已经执行的线程处理是否停止了，0:未停止;1,已停止
  return;
}

//时间序列窗口回调函数：启动服务
int CVICALLBACK TimeSeqPanelBeginServicesCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;//保存函数调用状态

	switch (event) {
		case EVENT_COMMIT:
			if(nExecuteCommandsRunning==1){//指示状态
				ShowAction("已经存在用户通信服务！");
				return -1;
				};
			if(nExecuteThreadStopOrnot==0){//指示已经执行的线程处理是否停止了，0:未停止;1,已停止			
				ShowAction("尚存在用户通信服务，正在停止中···");
				return -1;
				};
			nExecuteCommandsRunning=1;//指示状态
			DowithThreadControls(1);//根据服务状态处理相应的控件
			nReturnStatus = CmtScheduleThreadPoolFunctionAdv (DEFAULT_THREAD_POOL_HANDLE,
																												ThreadExecuteCommandsFunction, NULL,
																												THREAD_PRIORITY_NORMAL,
																												TimeSeqCleanupCallback,
																												EVENT_TP_THREAD_FUNCTION_END, NULL,
																												CmtGetCurrentThreadID(),
																												&ThreadExecuteCommandsFunctionID);
			if(nReturnStatus<0){
				ShowAction("启动用户通信失败了!");
				nExecuteCommandsRunning=0;//指示状态
				DowithThreadControls(0);//根据服务状态处理相应的控件
				return -1;
				};
			break;
		}
	return 0;
}

//时间序列执行窗口回调函数：历史纪录
int CVICALLBACK TimeSeqPanelTextboxHistoryCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nPanelX,nPanelY;//记录位置
  int nMenuSelected;//返回选择项
  
  switch (event) {
    case EVENT_RIGHT_CLICK:
      GetRelativeMouseState (panel, 0, &nPanelX, &nPanelY, NULL, NULL, NULL);
			nMenuSelected = RunPopupMenu (nHistoryPopupMenuHandle, POPUPHIS_ACTIONS,
																	 nTimeSeqPanelHandle, nPanelY, nPanelX, 0, 0, 0, 0);
      break;
    };
  return 0;
}

//历史记录菜单回调函数：历史纪录另存
void CVICALLBACK TextboxHistorySaveasCallback (int menuBar, int menuItem, void *callbackData,
    int panel)
{
  int nReturnStatus;//保存函数调用状态
  char LocalFilename[MAX_PATHNAME_LEN];//保存临时文件名称
  
	nReturnStatus = FileSelectPopup (ExecuteBeginDir, HistoryFilename,
																	 "历史记录文件(*.his);校准数据文件(*.cal);",
																	 "请选择校准数据保存文件名称？", VAL_OK_BUTTON, 0, 1, 1, 1,
																	 LocalFilename);
  if(nReturnStatus == 2){//选择了新的文件名,同时打开该文件
  	nReturnStatus=SaveHistoryInfosToFilename(LocalFilename);
    if(nReturnStatus < 0) {
      sprintf(SystemMsg,"保存历史记录：打开文件〖%s〗出错！",LocalFilename);
      ShowAction(SystemMsg);
      return;
      };
    sprintf(SystemMsg,"历史记录信息成功地保存到文件〖%s〗中！",LocalFilename);
		GenericMessagePopup ("提示", SystemMsg, "确定(__O)", NULL, NULL, 0, 0, 0,
												 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
    ShowAction(SystemMsg);
    strcpy(HistoryFilename,LocalFilename);//保存文件名称
    }
  else if(nReturnStatus == 1){//选择了已经存在的文件
    sprintf(SystemMsg,"覆盖已经存在的文件〖%s〗吗？",LocalFilename);
		nReturnStatus = GenericMessagePopup ("提示", SystemMsg, "取消(__C)", "确定(__O)", NULL,
																				 0, 0, 0, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1,
																				 VAL_GENERIC_POPUP_BTN1);
    if(nReturnStatus==2){//选择确定
      nReturnStatus=SaveHistoryInfosToFilename(LocalFilename);
    	if(nReturnStatus < 0) {
        sprintf(SystemMsg,"保存历史记录：打开文件〖%s〗出错！",LocalFilename);
        ShowAction(SystemMsg);
        return;
        };
      sprintf(SystemMsg,"历史记录信息成功地保存到文件〖%s〗中！",LocalFilename);
			GenericMessagePopup ("提示", SystemMsg, "确定(__O)", NULL, NULL, 0, 0, 0,
													 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
      ShowAction(SystemMsg);
      strcpy(HistoryFilename,LocalFilename);//保存文件名称
      }
    else
      ShowAction("历史记录保存:用户取消了覆盖选择文件！");
    }
  else
    ShowAction("历史记录保存:用户取消了选择文件！");
  return;
}

//历史记录菜单回调函数：清除系统历史记录显示
void CVICALLBACK TextboxHistoryClearCallback (int menuBar, int menuItem, void *callbackData,
    int panel)
{
  ResetTextBox (nTimeSeqPanelHandle, TIMESEQ_TEXTBOX_HISTORY, "");
  ShowAction("清除系统历史记录信息！");
  return;
}

//历史记录菜单回调函数：系统历史记录显示开关
void CVICALLBACK TextboxHistoryShowOnoffCallback (int menuBar, int menuItem, void *callbackData,
    int panel)
{
  if(nShowActionOn == 0) {
    nShowActionOn = 1;
    ShowAction("系统历史记录显示打开！");
    }
  else{
    ShowAction("系统历史记录显示关闭！");
    nShowActionOn = 0;
    };
  SetMenuBarAttribute (nHistoryPopupMenuHandle,POPUPHIS_ACTIONS_SHOWONOFF, ATTR_CHECKED, nShowActionOn);
  return;
}

/*
系统状态历史已经保存到历史记录文件automeas.his中！
return:0，成功；-1，失败。
本函数必须保证MeasPanelHandle有效
*/
int SaveHistoryInfosToFilename(char * filename)
{
  int nLinesCount;//文件行数
  int i;//临时循化变量
  FILE *pfr;//读文件指针
  int nMonth,nDay,nYear,nHours, nMinutes, nSeconds;//系统时间变量

  pfr=fopen(filename,"wt");
  if(pfr==NULL) {
    sprintf(SystemMsg,"打开历史记录文件〖%s〗出错！",filename);
    ShowSystemErrorMsg(1,1,SystemMsg);
    return -1;
    };
  fprintf (pfr,"---------历史记录文件开始  Author:ZhaoXiucai");
  GetNumTextBoxLines (nTimeSeqPanelHandle, TIMESEQ_TEXTBOX_HISTORY, &nLinesCount);
  for(i=0;i<nLinesCount;i++){
    GetTextBoxLine (nTimeSeqPanelHandle, TIMESEQ_TEXTBOX_HISTORY, i,SystemMsg);
    fprintf(pfr,"\n%s",SystemMsg);
    };
  /* Format the time information into a displayable string */
  GetSystemDate (&nMonth, &nDay, &nYear);
  GetSystemTime (&nHours, &nMinutes, &nSeconds);
  fprintf (pfr,"\n---------历史记录文件结束，保存时间：%02d:%02d:%02d %02d-%02d-%d",nHours,nMinutes,nSeconds,nDay,nMonth,nYear);
  fclose(pfr);
  return 0;
}

//处理控制选项
int DowithTimeSeqOptions(void)
{
  int nLocalPanelHandle;//临时窗口控制句柄
  int nReturnStatus;//保存函数调用返回状态
  
	ShowAction("用户操作:处理选项控制！");
  nLocalPanelHandle = LoadPanel (nTimeSeqPanelHandle, MainUirFilename, TIMESEQOPT);
  if(nLocalPanelHandle < 0){
		ShowSystemErrorMsg(1,1,"不能分配内存！");
    return -1;
    };
	
	SetCtrlVal (nLocalPanelHandle,TIMESEQOPT_BS_DISPMSG,nDispMsgOrnot);//是否显示提示信息
	SetCtrlVal (nLocalPanelHandle,TIMESEQOPT_BS_SHUTDOWNCONFIRM,nShutdownConfirm);////自动关机确认开关	
	SetCtrlVal (nLocalPanelHandle,TIMESEQOPT_NUMERIC_DELAY,dDelayValue);//增加延时以降低CPU使用率
	SetCtrlVal (nLocalPanelHandle,TIMESEQOPT_STRING_SERVERHOSTIP,RemoteHostIP);
	SetCtrlVal (nLocalPanelHandle,TIMESEQOPT_NUMERIC_SERVERPORTNUM,nRemotePortNum);
	SetCtrlVal (nLocalPanelHandle,TIMESEQOPT_STRING_LOCALHOSTIP,LocalHostIP);
	SetCtrlVal (nLocalPanelHandle,TIMESEQOPT_NUMERIC_LOCALPORTNUM,nLocalPortNum);
  SetCtrlVal (nLocalPanelHandle,TIMESEQOPT_RING_CHECKSTART,nCheckStartOnoff);//运行后身份核查方式

  //显示窗口
  nReturnStatus=InstallPopup(nLocalPanelHandle);
  if(nReturnStatus != 0){
		ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
		DiscardPanel(nLocalPanelHandle);
		return -1;
    };
  nReturnStatus=RunUserInterface();
  RemovePopup (0);
	return nReturnStatus;
}

//时间序列执行窗口回调函数：处理选项控制
int CVICALLBACK TimeSeqPanelOptionsCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			DowithTimeSeqOptions();//处理控制选项
			break;
		}
	return 0;
}

//时间序列执行窗口回调函数：关闭按钮
int CVICALLBACK TimeSeqPanelCBCloseCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			if(nExecuteCommandsRunning==1){//指示状态
				ShowAction("仍然存在用户通信服务，请先停止！");
				return -1;
				};
			if(nExecuteThreadStopOrnot==0){//指示已经执行的线程处理是否停止了，0:未停止;1,已停止			
				ShowAction("尚存在用户通信服务，正在停止中···");
				return -1;
				};
		  HidePanel(panel);
		  QuitUserInterface (0);//指示完成了
			break;
		}
	return 0;
}

//时间序列执行窗口回调函数：上一步按钮
int CVICALLBACK TimeSeqPanelCBPrevCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			if(nExecuteCommandsRunning==1){//指示状态
				ShowAction("仍然存在用户通信服务，请先停止！");
				return -1;
				};
			if(nExecuteThreadStopOrnot==0){//指示已经执行的线程处理是否停止了，0:未停止;1,已停止			
				ShowAction("尚存在用户通信服务，正在停止中···");
				return -1;
				};
			InstallPopup(nWizard2PanelHandle);
			HidePanel(panel);
			SetActivePanel (nWizard2PanelHandle);
			break;
		}
	return 0;
}

//选项控制窗口回调函数：确定按钮
int CVICALLBACK OptionPanelCBOKCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nLength;//保存字符串长度
	int nReturnStatus;//保存函数调用状态
	int nTempDispMsgOrnot;//临时开关控制变量
	int nTempShutdownConfirm;//临时关机确认控制变量
	double dTempDelay;//临时变量
	int nTempRemotePortNum=5050;//服务器端口号
	int nTempLocalPortNum=5151;//本地端口号
	char TempRemoteHostIP[MAX_IP_CHARS]=DEFAULTREMOTEIP;//服务器主机地址
	//char TempLocalHostIP[MAX_IP_CHARS]=DEFAULTLOCALIP;//本地主机地址
	
	switch (event) {
		case EVENT_COMMIT:
			//服务器通信地址
			nReturnStatus=GetCtrlVal (panel, TIMESEQOPT_STRING_SERVERHOSTIP,SystemMsg);
			if(nReturnStatus<0){
				ShowAction("获取服务器地址控件信息出现错误！");
				return -1;
				};
			nLength=strlen(SystemMsg);
			if(nLength<=MAX_IP_CHARS){//对的
				strcpy(TempRemoteHostIP,SystemMsg);
				}
			else{
				ShowAction("服务器地址字符串太长了，请修改!");
				SetActiveCtrl (panel, TIMESEQOPT_STRING_SERVERHOSTIP);
				};
			
			//服务器端口处理
			nReturnStatus=GetCtrlVal (panel, TIMESEQOPT_NUMERIC_SERVERPORTNUM,&nTempRemotePortNum);
			if(nReturnStatus<0){
				ShowAction("获取服务器端口控件信息出现错误！");
				return -1;
				};

			//本地通信地址
			/*
			nReturnStatus=GetCtrlVal (panel, TIMESEQOPT_STRING_LOCALHOSTIP,SystemMsg);
			if(nReturnStatus<0){
				ShowAction("获取本地地址控件信息出现错误！");
				return -1;
				};
			nLength=strlen(SystemMsg);
			if(nLength<=MAX_IP_CHARS){//对的
				strcpy(TempLocalHostIP,SystemMsg);
				}
			else{
				ShowAction("本地地址字符串太长了，请修改!");
				SetActiveCtrl (panel, TIMESEQOPT_STRING_LOCALHOSTIP);
				};*/
			
			//本地端口处理
			nReturnStatus=GetCtrlVal (panel, TIMESEQOPT_NUMERIC_LOCALPORTNUM,&nTempLocalPortNum);
			if(nReturnStatus<0){
				ShowAction("获取本地端口控件信息出现错误！");
				SetActiveCtrl (panel, TIMESEQOPT_NUMERIC_LOCALPORTNUM);
				return -1;
				};
			

			//是否显示通信详细数据
			nReturnStatus=GetCtrlVal (panel, TIMESEQOPT_BS_DISPMSG,&nTempDispMsgOrnot);
			if(nReturnStatus<0){
				ShowAction("获取开关控件信息出现错误！");
				SetActiveCtrl (panel, TIMESEQOPT_BS_DISPMSG);
				return -1;
				};

			//空闲延时数值
			nReturnStatus=GetCtrlVal (panel, TIMESEQOPT_NUMERIC_DELAY,&dTempDelay);
			if(nReturnStatus<0){
				ShowAction("获取空闲延时数值信息出现错误！");
				SetActiveCtrl (panel, TIMESEQOPT_NUMERIC_DELAY);
				return -1;
				};

			//是否自动关机确认
			nReturnStatus=GetCtrlVal (panel, TIMESEQOPT_BS_SHUTDOWNCONFIRM,&nTempShutdownConfirm);
			if(nReturnStatus<0){
				ShowAction("获取自动关机确认开关控件信息出现错误！");
				SetActiveCtrl (panel, TIMESEQOPT_BS_SHUTDOWNCONFIRM);
				return -1;
				};
    	
    	GetCtrlVal (panel, TIMESEQOPT_RING_CHECKSTART,&nCheckStartOnoff);//运行后身份核查方式
			
			//更新新的信息
			nDispMsgOrnot=nTempDispMsgOrnot;//是否显示提示信息
			nShutdownConfirm=nTempShutdownConfirm;//是否确认
			dDelayValue=dTempDelay;//增加延时以降低CPU使用率
	
			nRemotePortNum=nTempRemotePortNum;//服务器端口号
			nLocalPortNum=nTempLocalPortNum;//本地端口号
			strcpy(RemoteHostIP,TempRemoteHostIP);//服务器主机地址
			//strcpy(LocalHostIP,TempLocalHostIP);//本地主机地址
			
			//更新屏幕信息
			sprintf(SystemMsg,"时间序列控制台%s%s - 〖%s:%d〗",SYSVERSION,PRODUCTION_VERSION,LocalHostIP,nLocalPortNum);
			SetPanelAttribute (nTimeSeqPanelHandle, ATTR_TITLE, SystemMsg);
			QuitUserInterface(0);
			break;
		}
	return 0;
}

//选项控制窗口回调函数：取消按钮
int CVICALLBACK OptionPanelCBCancelCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			QuitUserInterface(0);
			break;
		}
	return 0;
}

/*
装入模块的保留状态参数
原则：1，如果出错，按照系统缺省值进行处理！
      2，顺序很重要，一定要与保存时的匹配！
*/
int LoadTimeSeqModuleStatus(void)
{
  FILE *pfr;//读文件指针
  int nReturnStatus;//保存函数调用状态
	char LocalFilename[MAX_PATHNAME_LEN];//保存临时文件名称
	
	sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,TIMESEQINIFILENAME);
  pfr=fopen(LocalFilename,"rb");
  if(pfr==NULL){
    //sprintf(SystemMsg,"不能够打开保存配置文件〖%s〗！",LocalFilename);
    //ShowSystemErrorMsg(1,1,SystemMsg);
    nShowActionOn=1;//是否显示系统历史记录内容开关
    nDispMsgOrnot=0;//是否显示提示信息
    dDelayValue=10;//增加延时以降低CPU使用率
		nShutdownConfirm=1;////自动关机确认开关	
		nRemotePortNum=5050;//服务器端口号
		nLocalPortNum=5151;//本地端口号
		strcpy(RemoteHostIP,DEFAULTREMOTEIP);//服务器主机地址
		//strcpy(LocalHostIP,DEFAULTLOCALIP);//本地主机地址
		GetTCPHostAddr (LocalHostIP, MAX_IP_CHARS);//可能保存的不准，故更新
    }
  else{//有文件
	  nReturnStatus = fread (&nShowActionOn, sizeof(int), 1, pfr);
	  if(nReturnStatus!=1) 
	  	nShowActionOn=1;
	  nReturnStatus = fread (&nDispMsgOrnot, sizeof(int), 1, pfr);
	  if(nReturnStatus!=1) 
	  	nDispMsgOrnot=0;
	  nReturnStatus = fread (&dDelayValue, sizeof(double), 1, pfr);
	  if(nReturnStatus!=1) 
	  	dDelayValue=10;
	  nReturnStatus = fread (&nShutdownConfirm, sizeof(int), 1, pfr);
	  if(nReturnStatus!=1) 
	  	nShutdownConfirm=1;//nDispMsgOrnot=1; add20080708
	  nReturnStatus = fread (&nRemotePortNum, sizeof(int), 1, pfr);
	  if(nReturnStatus!=1) {
	  	nRemotePortNum=5050;
	  	};
	  nReturnStatus = fread (&nLocalPortNum, sizeof(int), 1, pfr);
	  if(nReturnStatus!=1) {
	  	nLocalPortNum=5151;
	  	};
	  nReturnStatus = fread (RemoteHostIP, MAX_IP_CHARS, 1, pfr);
	  if(nReturnStatus!=1) {
	  	strcpy(RemoteHostIP,DEFAULTREMOTEIP);
	  	};
	  nReturnStatus = fread (LocalHostIP, MAX_IP_CHARS, 1, pfr);
	  if(nReturnStatus!=1) {
	  	//strcpy(LocalHostIP,DEFAULTLOCALIP);
	  	GetTCPHostAddr (LocalHostIP, MAX_IP_CHARS);//可能保存的不准，故更新
	  	};
    fclose (pfr);
		};
  return 0;
}

//保存模块的保留状态参数
int SaveTimeSeqModuleStatus(void)
{
  FILE *pfw;//写文件指针
  int nReturnStatus;//保存函数调用状态
	char LocalFilename[MAX_PATHNAME_LEN];//保存临时文件名称
	
	sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,TIMESEQINIFILENAME);
  pfw=fopen(LocalFilename,"wb");
  if(pfw==NULL){
    sprintf(SystemMsg,"不能够打开保存配置文件〖%s〗！",LocalFilename);
    ShowSystemErrorMsg(1,1,SystemMsg);
    return -1;
    };
  nReturnStatus = fwrite(&nShowActionOn, sizeof(int), 1, pfw);
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"写入文件〖%s〗出现错误！",LocalFilename);
    ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(pfw);
    return -1;
    };
  nReturnStatus = fwrite(&nDispMsgOrnot, sizeof(int), 1, pfw);
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"写入文件〖%s〗出现错误！",LocalFilename);
    ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(pfw);
    return -1;
    };
  nReturnStatus = fwrite(&dDelayValue, sizeof(double), 1, pfw);
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"写入文件〖%s〗出现错误！",LocalFilename);
    ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(pfw);
    return -1;
    };
  nReturnStatus = fwrite(&nShutdownConfirm, sizeof(int), 1, pfw);
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"写入文件〖%s〗出现错误！",LocalFilename);
    ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(pfw);
    return -1;
    };
  nReturnStatus = fwrite(&nRemotePortNum, sizeof(int), 1, pfw);
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"写入文件〖%s〗出现错误！",LocalFilename);
    ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(pfw);
    return -1;
    };
  nReturnStatus = fwrite(&nLocalPortNum, sizeof(int), 1, pfw);
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"写入文件〖%s〗出现错误！",LocalFilename);
    ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(pfw);
    return -1;
    };
  nReturnStatus = fwrite(RemoteHostIP, MAX_IP_CHARS, 1, pfw);
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"写入文件〖%s〗出现错误！",LocalFilename);
    ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(pfw);
    return -1;
    };
  nReturnStatus = fwrite(LocalHostIP, MAX_IP_CHARS, 1, pfw);
  if(nReturnStatus!=1){
    sprintf(SystemMsg,"写入文件〖%s〗出现错误！",LocalFilename);
    ShowSystemErrorMsg(1,1,SystemMsg);
    fclose(pfw);
    return -1;
    };
  fclose(pfw);
  return 0;
}

//发送一个执行命令数据包，格式:指令+命令信息
int SendOneCommandPacket(char *pCommandStr)
{
	int nReturnStatus;//保存函数调用状态
	int nLocalTransmitNum;//保存发送数据包字节数目
	unsigned char *LocalTransmitBuf;//发送数据包指针

	memset(&SendPacketData, 0, sizeof(PACKET));
	SendPacketData.command=CTRL_COMMAND;
	//memcpy(SendPacketData.Data.bytes,pItem,sizeof(ZXCONEITEM));
	strcpy(SendPacketData.msg,pCommandStr);
	nLocalTransmitNum=strlen(pCommandStr)+1;//命令信息
	LocalTransmitBuf=(unsigned char *)(&SendPacketData);
	if(nLocalTransmitNum>sizeof(PACKET)){
  	ShowAction("命令信息数据内容太多了！");
  	return -1;
		};
	
	nReturnStatus=SendTo(LocalTransmitBuf,nLocalTransmitNum,RemoteHostIP,nRemotePortNum);//发送数据
  if(nReturnStatus < 0){
  	ShowAction("发送命令信息数据报出现错误！");
  	return -1;
  	};
	if(nDispMsgOrnot==1){//显示提示信息
		ThreadDisplaySendDataInfo(LocalTransmitBuf,nLocalTransmitNum);//线程中处理函数：显示数据内容
	  };
  return 0;
}

//处理接收到的数据包
int DowithReceivePacket(void)			
{
	int nReturnCode;//保存通信调用的返回状态
	int nLength;//字节数目
	
	switch(ReceivePacketData.command){
		case CTRL_MESSAGE:
			nLength=strlen(ReceivePacketData.msg);
			if(nLength>=MAX_MSG_NUM-20){
				ReceivePacketData.msg[MAX_MSG_NUM-1]=0x0;
				};
			sprintf(SystemMsg,"服务器消息：%s",ReceivePacketData.msg);
			ShowAction(SystemMsg);
			break;
		case CTRL_DATASTATUS:
			memcpy (&nReturnCode, ReceivePacketData.msg, sizeof(int));
			return nReturnCode;
		default:
		  ShowAction("出现无法识别的状态返回码!");
		  return -1;
		};
	return STATUS_MESSAGE;//返回消息时特殊处理
}

//根据服务状态处理相应的控件
int DowithThreadControls(int nOnoff)
{
	switch(nOnoff){
		case 1://启动状态下:所有编辑控制均无效，只是可以停止
			SetCtrlAttribute (nTimeSeqPanelHandle, TIMESEQ_CB_STOP, ATTR_DIMMED, 0);
			SetCtrlAttribute (nTimeSeqPanelHandle, TIMESEQ_CB_BEGIN, ATTR_DIMMED, 1);
			SetCtrlAttribute (nTimeSeqPanelHandle, TIMESEQ_CB_OPTIONS, ATTR_DIMMED, 1);
			SetCtrlAttribute (nTimeSeqPanelHandle, TIMESEQ_CB_CLOSE, ATTR_DIMMED, 1);
			SetCtrlAttribute (nTimeSeqPanelHandle, TIMESEQ_CB_PREV, ATTR_DIMMED, 1);
			break;
		case 0://停止状态下
		default:
			SetCtrlAttribute (nTimeSeqPanelHandle, TIMESEQ_CB_STOP, ATTR_DIMMED, 1);
			SetCtrlAttribute (nTimeSeqPanelHandle, TIMESEQ_CB_BEGIN, ATTR_DIMMED, 0);
			SetCtrlAttribute (nTimeSeqPanelHandle, TIMESEQ_CB_OPTIONS, ATTR_DIMMED, 0);
			SetCtrlAttribute (nTimeSeqPanelHandle, TIMESEQ_CB_CLOSE, ATTR_DIMMED, 0);
			SetCtrlAttribute (nTimeSeqPanelHandle, TIMESEQ_CB_PREV, ATTR_DIMMED, 0);
			break;
		};
  return 0;
}

//线程中处理函数：处理发送命令功能
int DowithSendCommandFunction(char *pCommand)
{
	int nReturnStatus;//保存函数调用状态

	nReturnStatus=InitSocket();//初始化
	if(nReturnStatus<0){
		ShowAction("SOCKET初始化出现错误了！");
    return -1;
		};
	nReturnStatus = ConfigSocket(nLocalPortNum);//配置信息
	if(nReturnStatus<0){
		ShowAction("设置SOCKET出现错误了！");
		CloseSocket();
		return -1;
		};
	
	nReturnStatus=SendOneCommandPacket(pCommand);//发送一个执行命令数据包,格式:指令+命令信息
	if(nReturnStatus<0){//发送数据包出现异常，没有发送出去！
		ShowAction("发送命令信息出现错误！");
		CloseSocket();
		return -1;
		};
	
	/*
	nReturnStatus=ReceiveOnePacket(RemoteHostIP,&nRemotePortNum);//接收一个数据包
	if(nReturnStatus<0){
		ShowAction("无法取得回应信息，可能是服务器认证服务还没有启动，请稍候再试！");
		CloseSocket();
		return -1;
		};
	
	nReturnStatus=DowithReceivePacket();//处理接收到的数据包
	if(nReturnStatus<0){
		ShowAction("服务器返回异常状态，可能是您已经提交过认证申请了！");
		CloseSocket();
		return -1;
		}
	else if(nReturnStatus==STATUS_MESSAGE){//返回消息了
		CloseSocket();
		return 0;
		};*/
	
	CloseSocket();
	/*
	nReturnStatus=DowithReceivePacket();//处理接收到的数据包
	if(nReturnStatus<0){
		return -1;
		}
	else if(nReturnStatus==STATUS_MESSAGE){//返回消息了
		return 0;
		};*/
	ShowAction("用户提交命令成功了!");
	return 0;
}

//线程中处理函数：显示数据内容
void ThreadDisplaySendDataInfo(unsigned char *pBuf,int nNum)
{
	int i;
  sprintf(ThreadBuf,"发送%d个字节：",nNum);
  for(i=0;i<nNum;i++){
  	if(i>30){//防止字节缓冲区溢出
  		break;
  		};
  	sprintf(ThreadBuf+strlen(ThreadBuf),"%02X ",pBuf[i]);
  	};
  ShowAction(ThreadBuf);
  return;
}

/*----------------------------------------------------------------------------*/
/* 公用函数定义                                                               */
/*----------------------------------------------------------------------------*/
//UDP协议通信函数：初始化SOCKET
int InitSocket(void)
{
	int nReturnStatus;//保存函数调用返回状态
	WSADATA wsaData;//保存通信控制数据
	
	nReturnStatus=WSAStartup(MAKEWORD(2,2),&wsaData);
	if(nReturnStatus!=0){//Failed to load winsock!
		return -1;
		};
	sSocket=socket(AF_INET,SOCK_DGRAM,0);
	if(sSocket==INVALID_SOCKET){//socket() failed!
		return -1;
		};
  return 0;
}

//UDP协议通信函数：退出Socket
int CloseSocket(void)
{
	closesocket(sSocket);
	WSACleanup();
	return 0;
}

//UDP协议通信函数：配置信息SOCKET
int ConfigSocket(int nPortNum)
{
  int nReturnStatus;//保存函数调用返回状态
  struct sockaddr_in zxcAddr;//网络格式的数据
  
	zxcAddr.sin_family=AF_INET;
	zxcAddr.sin_port=htons(nPortNum);
	zxcAddr.sin_addr.s_addr=htonl(INADDR_ANY);
	nReturnStatus=bind(sSocket,(LPSOCKADDR)&zxcAddr,sizeof(zxcAddr));
	if(nReturnStatus==SOCKET_ERROR){
		return -1;
		};
	return 0;
}

//UDP协议通信函数：发送数据
int SendTo(char *pBuf,int nNum,char *pRemoteAddr,int nPortNum)
{
	struct sockaddr_in ser;//保存通信地址信息
  int nSendNum;//发送字节数目

	ser.sin_family=AF_INET;
	ser.sin_port=htons(nPortNum);
	ser.sin_addr.s_addr=inet_addr(pRemoteAddr);
	nSendNum=sendto(sSocket,pBuf,nNum,0,(struct sockaddr *)&ser,sizeof(ser));
	if(nSendNum==SOCKET_ERROR){
		return -1;
		}
	else if(nSendNum==0){
		return -1;
		};
	return 0;
}

//UDP协议通信函数：接收数据
int RecvFrom(char *pBuf,int *pnNum,int nMaxNum,char *pRemoteAddr,int *pnPortNum)
{
  struct sockaddr_in From;//保存通信地址信息
	int nFromLen;//发送字节总数目
  int nLocalNum;//接收字节数目

  nFromLen=sizeof(From);
	nLocalNum=recvfrom(sSocket,pBuf,nMaxNum,0,(struct sockaddr *)&From,&nFromLen);
	if(nLocalNum==SOCKET_ERROR){
		return -1;	
	  }
	else if(nLocalNum==0){
		return -1;
	  }
  sprintf(pRemoteAddr,"%s",inet_ntoa(From.sin_addr));
	(*pnPortNum)=ntohs(From.sin_port);
	(*pnNum)=nLocalNum;
	return 0;
}

//接收一个数据包
int ReceiveOnePacket(char *pIPStr,int *pnPortNum)
{
	int nReturnStatus;//保存函数调用状态
	int nReceiveNum;//接收数据的个数
	unsigned char *pReceiveBuf;//接收数据缓冲区
	
	pReceiveBuf=(unsigned char *)(&ReceivePacketData);
	nReturnStatus=RecvFrom(pReceiveBuf,&nReceiveNum,MAX_SERVER_BUF_CHARS,pIPStr,pnPortNum);//接收数据
	if(nReturnStatus!=0) 
		return -1;
	ReceivePacketData.msg[nReceiveNum]=0x0;//特殊规定，因为可能会数据超过
	return 0;
}

//提取时间序列信息并显示
int ExtractAndShowTimeSeqInfos(int panel,int control,char *pErrMsg)
{
	int i;//临时循环变量
	int hStatement = 0;//Handle to SQL statement
	int nReturnStatus;//保存函数调用返回状态
	int nRecsNum;//记录的总个数
	char CommandStr[MAX_COMMAND_LENGTH];//命令信息
	char CommentStr[MAX_COMMAND_LENGTH];//备注信息
	int nItemIndex;//索引数值
	int nDBReturnStatus;//返回状态
	int nSiblingIndex;//关联项索引

  nReturnStatus = DBAllowFetchAnyDirection (hUUTsDBC, 1);
  if (nReturnStatus < 0){
		strcpy(pErrMsg,DBErrorMessage());
  	return -1;
  	};

	sprintf (CommandStr,"SELECT Command,nIndex,Comment FROM TIMESEQ ORDER BY nIndex DESC");//Execute the statement
  hStatement = DBActivateSQL(hUUTsDBC, CommandStr);//执行SQL语句
  if(hStatement <= 0) {
  	strcpy(pErrMsg,DBErrorMessage());
  	return -1;
  	};
	nReturnStatus = DBBindColChar (hStatement, 1, MAX_COMMAND_LENGTH, CommandStr, &nDBReturnStatus, "");//名称
  if (nReturnStatus < 0){
  	strcpy(pErrMsg,DBErrorMessage());
  	DBDeactivateSQL (hStatement);//使SQL语句无效
  	return -1;
  	};
	nReturnStatus = DBBindColInt (hStatement, 2, &nItemIndex, &nDBReturnStatus);//编号
  if (nReturnStatus < 0){
  	strcpy(pErrMsg,DBErrorMessage());
  	DBDeactivateSQL (hStatement);//使SQL语句无效
  	return -1;
  	};
	nReturnStatus = DBBindColChar (hStatement, 3, MAX_COMMAND_LENGTH, CommentStr, &nDBReturnStatus, "");//备注
  if (nReturnStatus < 0){
  	strcpy(pErrMsg,DBErrorMessage());
  	DBDeactivateSQL (hStatement);//使SQL语句无效
  	return -1;
  	};

  nRecsNum=DBNumberOfRecords(hStatement);
  if(nRecsNum==0){
	  DBDeactivateSQL(hStatement);//使SQL语句无效
  	return 1;//数据库为空!
  	};
  
  nReturnStatus=DBFetchRandom(hStatement, nRecsNum);
  if(nReturnStatus != DB_SUCCESS){
  	strcpy(pErrMsg,DBErrorMessage());
  	DBDeactivateSQL (hStatement);//使SQL语句无效
  	return -1;
  	};
  //分配所需要的地址空间
	if(pTimeSeq!=NULL){
		free(pTimeSeq);//释放内存空间
		};
	pTimeSeq=(TIME_CMD_ITEM *)malloc(sizeof(TIME_CMD_ITEM)*nRecsNum);
  if(pTimeSeq==NULL){//分配内存失败
		sprintf(pErrMsg,"分配内存空间出现错误！");
		DBDeactivateSQL (hStatement);//使SQL语句无效
		return -1;
    };
	nTimeSeqNum=nRecsNum;
	SetCtrlAttribute (panel, control, ATTR_VISIBLE, 0);//隐藏
	ClearListCtrl (panel, control);
	SetCtrlAttribute (panel, control, ATTR_SHOW_MARKS, 0);
  HideBuiltInCtrlMenuItem (panel, control, VAL_SEARCH);
  HideBuiltInCtrlMenuItem (panel, control, VAL_SORT);
	HideBuiltInCtrlMenuItem (panel, control, VAL_EXPAND_SUBTREE);
	HideBuiltInCtrlMenuItem (panel, control, VAL_COLLAPSE_SUBTREE);
	HideBuiltInCtrlMenuItem (panel, control, VAL_EXPAND_ALL);
	HideBuiltInCtrlMenuItem (panel, control, VAL_COLLAPSE_ALL);
	nSiblingIndex = 0;//第一个
	for(i=0; i<nRecsNum; i++){//所有记录
		nReturnStatus = InsertTreeItem (panel, control, VAL_SIBLING, nSiblingIndex, VAL_NEXT,CommandStr, NULL, NULL, nItemIndex);
		if (nReturnStatus < 0){
			SetCtrlAttribute (panel, control, ATTR_VISIBLE, 1); //显示
	  	strcpy(pErrMsg,DBErrorMessage());
	  	DBDeactivateSQL (hStatement);//使SQL语句无效
	  	free(pTimeSeq);//释放内存空间
	  	nTimeSeqNum=0;
			return -1;
			};		
		nSiblingIndex = i;//记录兄弟索引
		//保存信息
		pTimeSeq[i].nIndex=nItemIndex;
		strcpy(pTimeSeq[i].Command,CommandStr);
		strcpy(pTimeSeq[i].Comment,CommentStr);
		
    nReturnStatus=DBFetchPrev(hStatement);
    if(nReturnStatus == DB_EOF){//结束了
    	break;
    	};
    if(nReturnStatus != DB_SUCCESS){
    	SetCtrlAttribute (panel, control, ATTR_VISIBLE, 1); //显示
	  	DBDeactivateSQL (hStatement);//使SQL语句无效
	  	free(pTimeSeq);//释放内存空间
	  	nTimeSeqNum=0;
    	return -1;
    	};
    };
	SetCtrlVal (panel, control, 0);//选择位置
	SetCtrlAttribute (panel, control, ATTR_MARK_REFLECT, 1);
	SetCtrlAttribute (panel, control, ATTR_VISIBLE, 1); //显示
	
  nReturnStatus = DBDeactivateSQL (hStatement);//使SQL语句无效
  if(nReturnStatus != DB_SUCCESS){
  	strcpy(pErrMsg,DBErrorMessage());
  	free(pTimeSeq);//释放内存空间
  	nTimeSeqNum=0;
  	return -1;
  	};
  return 0;
}
/////////////////////////////////////////////////////////////////////////
//循环处理执行命令
int CVICALLBACK ThreadExecuteCommandsFunction (void *functionData)
{
	int nReturnStatus;//保存函数调用状态
	int nLoopCounter;//记录循环数目
	int nCurrYear,nCurrMonth,nCurrDays,nCurrHours,nCurrMinutes,nCurrSeconds;//记录当前时间
  char LocalBuf[MAX_BUF_CHARS];//临时缓冲区

  GetSystemTime(&nCurrHours, &nCurrMinutes, &nCurrSeconds);
  GetSystemDate(&nCurrMonth, &nCurrDays,&nCurrYear);
  nDaqBeginHours=nCurrHours;
  nDaqBeginMinutes=nCurrMinutes;
  nDaqBeginSeconds=nCurrSeconds;
  nDaqBeginYear=nCurrYear;
  nDaqBeginMonth=nCurrMonth;
  nDaqBeginDays=nCurrDays;//记录当前时间

	//初始化信息
	nLoopCounter=0;
	nExecuteThreadStopOrnot=0;//指示已经执行的线程处理是否停止了，0:未停止;1,已停止
	
  while(nExecuteCommandsRunning){//处理中···
		//sprintf(LocalBuf,"处理命令串：%s···",pTimeSeq[nLoopCounter].Command);
		//ShowAction(LocalBuf);
  	SetActiveTreeItem (nTimeSeqPanelHandle,TIMESEQ_TREE_TIMESEQ, nLoopCounter, VAL_REPLACE_SELECTION_WITH_ITEM);//选中序列树的节点
  	nReturnStatus=AnalyzeAndExecuteCommands(pTimeSeq[nLoopCounter].Command,LocalBuf);//分析执行命令字符串
		if(nReturnStatus<0){//异常，退出
			ShowAction(LocalBuf);
			nExecuteCommandsRunning=0;//指示状态
			DowithThreadControls(0);//根据服务状态处理相应的控件
			break;
			};
		Delay(dDelayValue);
    nLoopCounter++;//下一个处理
    if(nLoopCounter>=nTimeSeqNum){//处理结束了
    	nExecuteCommandsRunning=0;
    	};
    };
  return 0;
}

//在字符串中查找遇到字符后的第一个匹配子字符串
char *GetMatchItemFromStrWhenEncounterChar(int skipnum,char *inbuf,char *outbuf,char code)
{
  int i,j;//临时循环变量

  i=skipnum;//skip first
  j=0;
  for(;;){
    if(inbuf[i]==code) {//找到了匹配
    	outbuf[j]=0x0;
    	return (inbuf+i+1);//返回剩余的串首地址
    	}
    else if(inbuf[i]==0x0){
    	//没有找到
    	break;
    	};
    outbuf[j]=inbuf[i];
    j++;
    i++;
    };
  outbuf[j]=0x0;
  return NULL;
}

//分析执行命令字符串
int AnalyzeAndExecuteCommands(char *pAllStr,char *pErrMsg)
{
  char *pStr;//字符串处理指针
  int nReturnStatus;//函数返回状态
  char LocalBuf[MAX_BUF_CHARS];//临时缓冲区
  char CmdStr[MAX_COMMAND_LENGTH];//临时命令缓冲区
  char ParamStr[MAX_COMMAND_LENGTH];//临时参数缓冲区
	int nExecuteType;//执行功能类型
	int nItemsNum;//命令字符串的项数目
	
	//提取命令字段字段
	pStr=GetMatchItemFromStrWhenEncounterChar(0,pAllStr,LocalBuf,' ');
	if(pStr==NULL){//只有一个字符串
		strcpy(CmdStr,LocalBuf);//获取命令字符串
		//sprintf(LocalBuf,"单项命令:%s",CmdStr);
		//ShowAction(LocalBuf);
		nItemsNum=1;
		}
	else{//剩余的就是第二个字符串
		strcpy(CmdStr,LocalBuf);//获取命令字符串
		strcpy(ParamStr,pStr);//获取命令字符串
		//sprintf(LocalBuf,"带参数的命令:%s-%s",CmdStr,ParamStr);
		//ShowAction(LocalBuf);
		nItemsNum=2;
		};
	
	//分析命令类型
	if(!stricmp(CmdStr,"GO")){
		nExecuteType=EXEC_SENDCOMMAND;
		}
	else if (!stricmp(CmdStr,"QUIT")){
		nExecuteType=EXEC_SENDCOMMAND;
		}
	else if (!stricmp(CmdStr,"STOP")){
		nExecuteType=EXEC_SENDCOMMAND;
		}
	else if (!stricmp(CmdStr,"SAVE")){
		nExecuteType=EXEC_SENDCOMMAND;
		}
	else if (!stricmp(CmdStr,"AUTOCHECK")){
		nExecuteType=EXEC_AUTOCHECK;
		}
	else if (!stricmp(CmdStr,"SHUTDOWN")){
		nExecuteType=EXEC_SHUTDOWN;
		}
	else if (!stricmp(CmdStr,"IDLE")){
		nExecuteType=EXEC_IDLE;
		}
	else{//不执行
		nExecuteType=EXEC_NONE;
		};
	
	//执行命令
	switch(nExecuteType){
		case EXEC_SENDCOMMAND:
			sprintf(LocalBuf,"发送命令:%s!",CmdStr);
			ShowAction(LocalBuf);
			nReturnStatus=DowithSendCommandFunction(CmdStr);//线程中处理函数：处理发送命令功能
			if(nReturnStatus<0){
				return -1;
				};
			break;
		case EXEC_SHUTDOWN://自动关机
			ShowAction("自动关机");
			if(nShutdownConfirm==1){
				nReturnStatus = GenericMessagePopup ("询问", "您真地要进行系统关机吗？", "是(__Y)", "否(__N)", "", 0, 0, 0,
																						 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1,
																						 VAL_GENERIC_POPUP_BTN2);
				if(nReturnStatus==VAL_GENERIC_POPUP_BTN1){
					ExecuteAutoShutdown();//执行自动关机
					};
				}
			else{
				ExecuteAutoShutdown();//执行自动关机
				};
			break;
		case EXEC_AUTOCHECK://自动检测
			ShowAction("运行自动检测");
			nReturnStatus=GetUUTsInfosFromDatabaseTable(nUUTIndex,&CurrentUUT);//根据索引数值从数据库表信息中获取UUT信息
			if(nReturnStatus<0){
				ShowAction("从数据库中获取UUT信息出现错误！");
				return -1;
				};
			nReturnStatus=SaveAllMetricInfosWithNoMsg();//保存所有的计量信息
		  if(nReturnStatus<0){
		  	ShowAction("保存计量信息出现错误！");
		  	return  -1;
		  	};
      nReturnStatus=LaunchExecutableProgram(CurrSet->Items[CurrSet->nCurrentNum].AutomeasFilename);//执行外部应用程序
		  if(nReturnStatus<0){
		  	return -1;
		  	};
			break;
		case EXEC_IDLE://空闲
			{
			int nIdleSeconds; 
			if(nItemsNum!=2){//参数数目不符合要求
				break;
				};
			nReturnStatus=sscanf (ParamStr, "%dS", &nIdleSeconds);
			if(nReturnStatus!=1){//错误了
				break;
				};
			sprintf(LocalBuf,"空闲:%d秒···",nIdleSeconds);
			ShowAction(LocalBuf);
			Delay (nIdleSeconds);
			}
			break;
		case EXEC_NONE://不错任何处理
			sprintf(LocalBuf,"无法处理的命令:%s！",pAllStr);
			ShowAction(LocalBuf);
		  break;
		};
	return 0;
}

//时间序列执行窗口回调函数：定时器测试
int CVICALLBACK TimeSeqPanelTimerCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_TIMER_TICK:
			ShowAction("定时器测试开始···");
			TimeSeqPanelBeginServicesCBCallback (nTimeSeqPanelHandle, 0,EVENT_COMMIT,NULL, 0, 0);//时间序列窗口回调函数：启动签名管理服务
			break;
		}
	return 0;
}

//时间序列执行窗口回调函数：测试
int CVICALLBACK TimeSeqPanelTestCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nValue;//保存控件数值
	switch (event){
		case EVENT_COMMIT:
			GetCtrlVal (panel, control, &nValue);
			SetCtrlAttribute (panel, TIMESEQ_TIMER, ATTR_ENABLED, nValue);
			break;
		}
	return 0;
}

//延迟处理函数
void CVICALLBACK PostDeferredCallbackMainControl(void *callbackData)
{
  int nExecuteType;//保存执行类型
  
  nExecuteType=(int)(callbackData);//执行类型装换
  switch(nExecuteType){
  	case MAINPANEL_CB_QUIT:
  		CommandButtonQuitSystemCallback (nMainPanelHandle,MAINPANEL_CB_QUIT,EVENT_COMMIT,NULL,0,0);
  		break;
  	}
  return;
}

//执行自动关机
void ExecuteAutoShutdown(void)
{
	SaveTimeSeqModuleStatus();//保存时间序列模块的状态参数
	SaveMainControlStatus();//退出主界面处理
	DBDisconnect(hUUTsDBC);//关闭数据库连接
	CloseCVIRTE ();
	MyShutdownWindows();//退出系统并关机
	exit (EXIT_SUCCESS);
	return;
}

//时间序列模式执行：返回0，完成需要退出
int ExecuteAsTimeSeqMode(void)
{
	int nReturnStatus;//保存调用返回状态
	
	nReturnStatus=InitTimeSeqSystem(0);//时间序列执行系统初始化
	if(nReturnStatus<0){
		return -1;
		};
	SetCtrlAttribute (nTimeSeqPanelHandle, TIMESEQ_CB_PREV, ATTR_VISIBLE, 0);
	nReturnStatus=DisplayOperatorTimeSeqPanel();//显示时间序列模式执行面板	
	if(nReturnStatus<0){
		QuitTimeSeqSystem();//时间序列执行系统退出
		return -1;
		}
	else{
		ShowAction("时间序列执行引擎已经就绪了！");
		RunUserInterface ();
		};
  QuitTimeSeqSystem();//时间序列执行系统退出
	return nReturnStatus;
}


//执行系统自检测：以当前系统搭建信息来初始化仪器设备，以确定仪器设备是否正常。
int ExecuteSysCheck(void)
{
/*  int nReturnStatus;//函数返回状态
	unsigned char LocalFilename[MAX_PATHNAME_LEN];//保存当前文件名
	
	sprintf(LocalFilename,"%s\\%s",ExecuteBeginDir,DEFAULTITEMSSETFILENAME);
	nReturnStatus=LoadInstrsInfoFromTxtFilename(LocalFilename,&pAllInstrs,&nMaxInstrsNum);//装入仪器设备的库信息到临时数据区
	if(nReturnStatus<0){//返回错误，无法继续
		if(pAllInstrs!=NULL){
			free(pAllInstrs);//释放内存空间
			pAllInstrs=NULL;
			nMaxInstrsNum=0;
			};
		return -1;
		};
  nReturnStatus=SysCheckPanelAddMakeInfoToTable(nSysCheckPanelHandle,SYSCHECK_TABLE_MAKE);//添加该仪器设备信息到TABLE控件中
  if(nReturnStatus<0){
    free(pAllInstrs);//释放内存空间
		pAllInstrs=NULL;
		nMaxInstrsNum=0;
    return -1;
    };
  SetSysCheckPanelControlsPos(nSysCheckPanelHandle);//根据窗口HEIGHT、WIDTH重新设定当前各个控件的位置坐标	
	InstallPopup(nSysCheckPanelHandle);//显示窗口
	SysCheckPanelCheckCBCallback (nSysCheckPanelHandle,SYSCHECK_CB_CHECK, EVENT_COMMIT,NULL, 0, 0);//检验按钮回调函数  
	RunUserInterface();
  free(pAllInstrs);//释放内存空间
	pAllInstrs=NULL;
	nMaxInstrsNum=0;  */
  return 0;
}

//自检测窗口：打印结果按钮回调函数
int CVICALLBACK SysCheckPanelPrintCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			PrintBitResult(panel,SYSCHECK_TABLE_MAKE);//打印当前轨迹图形
			break;
		}
	return 0;
}

//自检测窗口：检验按钮回调函数
int CVICALLBACK SysCheckPanelCheckCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nNum;//临时循环变量
	int nRowsNum;//保存行号
	int nReturnStatus;//函数返回状态
	
	switch (event){
		case EVENT_COMMIT:
			SetActiveCtrl (panel,SYSCHECK_TABLE_MAKE);
		  nRowsNum=0;
		  for(nNum=0;nNum<nMaxInstrsNum;nNum++){
  			if(pAllInstrs[nNum].nEnabled==0)  
  			  continue;
				SysCheckDisplayExecuteStatus(panel, SYSCHECK_TABLE_MAKE,nRowsNum,RUNNING);//显示运行状态
				nReturnStatus=SysCheckPanelCheckOne (pAllInstrs+nNum);//搭建信息分仪器检查
				if(nReturnStatus<0){//失败
					SysCheckDisplayExecuteStatus(panel, SYSCHECK_TABLE_MAKE,nRowsNum,FAILED);
					}
				else{//成功
					SysCheckDisplayExecuteStatus(panel, SYSCHECK_TABLE_MAKE,nRowsNum,SUCCESSFUL);
					};
				nRowsNum++;
				};
			break;
		};
	return 0;
}

//自检测窗口：退出按钮回调函数
int CVICALLBACK SysCheckPanelQuitCBCallback(int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  switch (event){
    case EVENT_COMMIT:
			HidePanel (panel);
			QuitUserInterface(0);
      break;
  	};
  return 0;
}

//装入图标资源信息
int LoadBitmaps(void)
{
  int nReturnStatus;//函数返回状态
  
  //装入状态进度显示所需图标
  nReturnStatus=GetBitmapFromFile (IMAGE_STATUS_SUCCEED, &g_hSuccessfulBmp);
  if(nReturnStatus){
    return -1;
    };
  nReturnStatus=GetBitmapFromFile (IMAGE_STATUS_FAIL, &g_hFailedBmp);
  if(nReturnStatus){
    DiscardBitmap (g_hSuccessfulBmp);
    return -1;
    };
  nReturnStatus=GetBitmapFromFile (IMAGE_STATUS_BLANK, &g_hBlankBmp);
  if(nReturnStatus){
    DiscardBitmap (g_hSuccessfulBmp);
    DiscardBitmap (g_hFailedBmp);
    return -1;
    };
  nReturnStatus=GetBitmapFromFile (IMAGE_STATUS_RUNNING, &g_hRunningBmp);
  if(nReturnStatus){
    DiscardBitmap (g_hSuccessfulBmp);
    DiscardBitmap (g_hFailedBmp);
    DiscardBitmap (g_hBlankBmp);
    return -1;
    };
  nReturnStatus=GetBitmapFromFile (IMAGE_STATUS_USERSTOP, &g_hUserstopBmp);
  if(nReturnStatus){
    DiscardBitmap (g_hSuccessfulBmp);
    DiscardBitmap (g_hFailedBmp);
    DiscardBitmap (g_hBlankBmp);
    DiscardBitmap (g_hRunningBmp);
    return -1;
    };
  
  nReturnStatus=GetBitmapFromFile (IMAGE_STATUS_SUCCEED, &g_hItemEnabled);
  if(nReturnStatus){
    DiscardBitmap (g_hSuccessfulBmp);
    DiscardBitmap (g_hFailedBmp);
    DiscardBitmap (g_hBlankBmp);
    DiscardBitmap (g_hRunningBmp);
    DiscardBitmap (g_hUserstopBmp);
    return -1;
    };
  nReturnStatus=GetBitmapFromFile (IMAGE_STATUS_FAIL, &g_hItemDisabled);
  if(nReturnStatus){
    DiscardBitmap (g_hSuccessfulBmp);
    DiscardBitmap (g_hFailedBmp);
    DiscardBitmap (g_hBlankBmp);
    DiscardBitmap (g_hRunningBmp);
    DiscardBitmap (g_hUserstopBmp);
    DiscardBitmap (g_hItemEnabled);
    return -1;
    };
  return 0;
}

//释放图标资源信息
int ReleaseBitmaps(void)
{
  DiscardBitmap (g_hSuccessfulBmp);
  DiscardBitmap (g_hFailedBmp);
  DiscardBitmap (g_hBlankBmp);
  DiscardBitmap (g_hRunningBmp);
  DiscardBitmap (g_hUserstopBmp);
  DiscardBitmap (g_hItemEnabled);
  DiscardBitmap (g_hItemDisabled);
  return 0;
}

//释放窗口资源信息
int DiscardPanels(void)
{
  DiscardPanel(nWizard2PanelHandle);
  DiscardPanel(nWizard1PanelHandle);
  DiscardPanel(nWizard0PanelHandle);
  DiscardPanel(nSplashPanelHandle);
  DiscardPanel(nSysCheckPanelHandle);
  DiscardPanel (nMainPanelHandle);
  return 0;
}

//显示仪器检验的执行状态
void SysCheckDisplayExecuteStatus(int panel, int control,int testNum,EXECSTATUS status)
{
  int ghCurrBmp;//状态图标指针

  SetTableSelection (panel, control, VAL_TABLE_ROW_RANGE(testNum+1));
  SetTableCellAttribute (panel, control, MakePoint (1, testNum+1),ATTR_CELL_TYPE, VAL_CELL_PICTURE);
  switch(status){
    case BLANK:
      ghCurrBmp=g_hBlankBmp;
      break;
    case RUNNING:
      ghCurrBmp=g_hRunningBmp;
      break;
    case SUCCESSFUL:
      ghCurrBmp=g_hSuccessfulBmp;
      break;
    case FAILED:
      ghCurrBmp=g_hFailedBmp;
      break;
    case USERSTOP:
      ghCurrBmp=g_hUserstopBmp;
      break;
    };
  SetTableCellVal (panel, control, MakePoint (1, testNum+1),ghCurrBmp);
  return;
}

//添加该仪器设备信息到TABLE控件中
int SysCheckPanelAddMakeInfoToTable(int panel,int control)
{
  return 0;
}

//装入仪器设备的库信息
int LoadInstrsInfoFromTxtFilename(char *filename,ZXCINSTSTRUCT **pLocalInstrs,int *pnLocalMaxInstrsNum)
{
  return 0;
}

//从字符串中提取特定字段对应的整形数值
int GetMatchIntItemFromOneLine(char *pAllStr,char *pItemStr,int *pnValue,int nMinLimit,int nMaxLimit)
{
  char *pStr;//字符串处理指针
  int nReturnStatus;//函数返回状态

	//提取第一个字段
	pStr=GetMatchItemFromStrWhenEncounterChar(0,pAllStr,TempOutputBuf,'=');
	if(pStr==NULL) {
		return -1;
		};
  
  //比较类型
  nReturnStatus=strcmp(TempOutputBuf,pItemStr);
  if(nReturnStatus!=0){//非法字段
  	return -1;
  	};
  
  //提取第二个字段
	pStr=GetMatchItemFromStrWhenEncounterChar(0,pStr,TempOutputBuf,'/');
	if(pStr==NULL) {//没有注释
		return -1;
		};
	
	//整型赋值
	(*pnValue)=atoi(TempOutputBuf);
	if((*pnValue)<=nMinLimit||(*pnValue)>nMaxLimit){//范围限定
	  return -1;
		};
	return 0;
}

//从字符串中提取特定字段对应的字符串数值
int GetMatchStringItemFromOneLine(char *pAllStr,char *pItemStr,char *pStrValue,int nNumLimit)
{
  char *pStr;//字符串处理指针
  int nReturnStatus;//函数返回状态

	//提取第一个字段
	pStr=GetMatchItemFromStrWhenEncounterChar(0,pAllStr,TempOutputBuf,'=');
	if(pStr==NULL) {
		return -1;
		};
  
  //比较类型
  nReturnStatus=strcmp(TempOutputBuf,pItemStr);
  if(nReturnStatus!=0){//非法字段
  	return -1;
  	};
  
  //skip one "
  pStr+=1;
  
  //提取第二个字段
	pStr=GetMatchItemFromStrWhenEncounterChar(0,pStr,TempOutputBuf,'"');
	if(pStr==NULL) {//没有注释
		return -1;
		};
	
	//字符串赋值
	nReturnStatus=strlen(TempOutputBuf);
	if(nReturnStatus<=0||nReturnStatus>=nNumLimit){//范围限定
	  return -1;
		};
	strcpy(pStrValue,TempOutputBuf);
	return 0;
}

//从文件中读取一个仪器类型的信息，使用了SystemMsg
int LoadOneInstrItemFromTxtFile(FILE *pfr,ZXCINSTSTRUCT *pLocalInstrs,char *pErrMsg)
{
/*  int i;//临时循环变量
  char *pStr;//字符串处理指针
  int nReturnStatus;//函数返回状态
  ZXCINSTSTRUCT LocalSet;//保存设备库项的临时数据

	memset (&LocalSet, 0, sizeof(ZXCINSTSTRUCT));//清零
	//第一行，InstrTypeName="功率计"//仪器类型名称
	pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
	if(pStr==NULL){
		sprintf(pErrMsg,"读取[仪器类型名称]-%s",SystemMsg);
		return -1;
		};
	//取得仪器类型名称
	nReturnStatus=GetMatchStringItemFromOneLine(SystemMsg,"InstrTypeName",LocalSet.InstrTypeName,MAX_INSTR_TYPE_NAME_LENGTH);//从字符串中提取特定字段对应的字符串数值
	if(nReturnStatus<0){
		sprintf(pErrMsg,"格式化[仪器类型名称]-%s",SystemMsg);
		return -1;
		};
	//第二行，nInstrType=0//仪器类型编号
	pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
	if(pStr==NULL){
		sprintf(pErrMsg,"读取[仪器类型编号]-%s",SystemMsg);
		return -1;
		};
	//取得仪器设备种类数目
	nReturnStatus=GetMatchIntItemFromOneLine(SystemMsg,"nInstrType",&(LocalSet.nInstrType),-1,MAX_INSTRS_NUM+1);//从字符串中提取特定字段对应的整形数值
	if(nReturnStatus<0){
		sprintf(pErrMsg,"格式化[仪器类型编号]-%s",SystemMsg);
		return -1;
		};
	//第三行，nTotalNum=1//该类仪器设备数目
	pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
	if(pStr==NULL){
		sprintf(pErrMsg,"读取[该类仪器设备数目]-%s",SystemMsg);
		return -1;
		};
	//取得该类仪器设备数目
	nReturnStatus=GetMatchIntItemFromOneLine(SystemMsg,"nTotalNum",&(LocalSet.nTotalNum),0,MAX_MACHINES_NUM);//从字符串中提取特定字段对应的整形数值
	if(nReturnStatus<0){
		sprintf(pErrMsg,"格式化[该类仪器设备数目]-%s",SystemMsg);
		return -1;
		};
	//第四行，nDefaultNum=0//缺省的仪器编号
	pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
	if(pStr==NULL){
		sprintf(pErrMsg,"读取[缺省的仪器编号]-%s",SystemMsg);
		return -1;
		};
	//取得缺省的仪器编号
	nReturnStatus=GetMatchIntItemFromOneLine(SystemMsg,"nDefaultNum",&(LocalSet.nDefaultNum),-1,MAX_MACHINES_NUM);//从字符串中提取特定字段对应的整形数值
	if(nReturnStatus<0){
		sprintf(pErrMsg,"格式化[缺省的仪器编号]-%s",SystemMsg);
		return -1;
		};
	//第五行，nEnabled=0//是否选择使能
	pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
	if(pStr==NULL){
		sprintf(pErrMsg,"读取[是否选择使能]-%s",SystemMsg);
		return -1;
		};
	//取得是否选择使能
	nReturnStatus=GetMatchIntItemFromOneLine(SystemMsg,"nEnabled",&(LocalSet.nEnabled),-1,2);//从字符串中提取特定字段对应的整形数值
	if(nReturnStatus<0){
		sprintf(pErrMsg,"格式化[是否选择使能]-%s",SystemMsg);
		return -1;
		};
	//第六行，nCurrentNum=0//当前仪器设备编号
	pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
	if(pStr==NULL){
		sprintf(pErrMsg,"读取[当前仪器设备编号]-%s",SystemMsg);
		return -1;
		};
	//取得当前仪器设备编号
	nReturnStatus=GetMatchIntItemFromOneLine(SystemMsg,"nCurrentNum",&(LocalSet.nCurrentNum),-1,MAX_MACHINES_NUM);//从字符串中提取特定字段对应的整形数值
	if(nReturnStatus<0){
		sprintf(pErrMsg,"格式化[当前仪器设备编号]-%s",SystemMsg);
		return -1;
		};
	//第七行，nAddress=26//当前逻辑地址
	pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
	if(pStr==NULL){
		sprintf(pErrMsg,"读取[当前逻辑地址]-%s",SystemMsg);
		return -1;
		};
	//取得当前逻辑地址
	nReturnStatus=GetMatchIntItemFromOneLine(SystemMsg,"nAddress",&(LocalSet.nAddress),-1,MAX_VXI_LOGICAL_ADDRESS+1);//从字符串中提取特定字段对应的整形数值
	if(nReturnStatus<0){
		sprintf(pErrMsg,"格式化[当前逻辑地址]-%s",SystemMsg);
		return -1;
		};
	//第八行，nInterfaceNum=26//当前程控接口编号
	pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
	if(pStr==NULL){
		sprintf(pErrMsg,"读取[当前程控接口编号]-%s",SystemMsg);
		return -1;
		};
	//取得当前程控接口编号
	nReturnStatus=GetMatchIntItemFromOneLine(SystemMsg,"nInterfaceNum",&(LocalSet.nInterfaceNum),-1,21);//从字符串中提取特定字段对应的整形数值
	if(nReturnStatus<0){
		sprintf(pErrMsg,"格式化[当前程控接口编号]-%s",SystemMsg);
		return -1;
		};
	for(i=0;i<LocalSet.nTotalNum;i++){//读取当前类型仪器中的仪器设备
		int nLocalMachinesNum;//仪器设备编号
		//第10+i*7行，nMachines=0//仪器设备编号
		pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
		if(pStr==NULL){
			sprintf(pErrMsg,"读取仪器设备%d[仪器设备编号]-%s",i,SystemMsg);
			return -1;
			};
		//取得仪器设备编号
		nReturnStatus=GetMatchIntItemFromOneLine(SystemMsg,"nMachines",&(nLocalMachinesNum),-1,MAX_MACHINES_NUM);//从字符串中提取特定字段对应的整形数值
		if(nReturnStatus<0){
			sprintf(pErrMsg,"格式化仪器设备%d[仪器设备编号]-%s",i,SystemMsg);
			return -1;
			};
		if(nLocalMachinesNum!=i){//编号出现混乱
			sprintf(pErrMsg,"格式化仪器设备%d[仪器设备编号]-%s",i,SystemMsg);
			return -1;
			};
		//第10+i*7+1行，Name="AV43003"//仪器设备名称
		pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
		if(pStr==NULL){
			sprintf(pErrMsg,"读取仪器设备%d[仪器设备名称]-%s",i,SystemMsg);
			return -1;
			};
		//取得仪器设备名称
		nReturnStatus=GetMatchStringItemFromOneLine(SystemMsg,"Name",LocalSet.Machines[i].Name,MAX_INSTR_NAME_LENGTH);//从字符串中提取特定字段对应的字符串数值
		if(nReturnStatus<0){
			sprintf(pErrMsg,"格式化仪器设备%d[仪器设备名称]",i,SystemMsg);
			return -1;
			};
		//第10+i*7+2行，nInterfaceType=1//仪器接口所属的类别:0,GPIB;1,VXI;2,GPIB-VXI;···
		pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
		if(pStr==NULL){
			sprintf(pErrMsg,"读取仪器设备%d[仪器程控接口类别]-%s",i,SystemMsg);
			return -1;
			};
		//取得仪器程控接口类别
		nReturnStatus=GetMatchIntItemFromOneLine(SystemMsg,"nInterfaceType",&(LocalSet.Machines[i].nInterfaceType),-1,MAX_INTERFACETYPE_VALUE);//从字符串中提取特定字段对应的整形数值
		if(nReturnStatus<0){
			sprintf(pErrMsg,"格式化仪器设备%d[仪器程控接口类别]-%s",i,SystemMsg);
			return -1;
			};
		//第10+i*7+3行，nInterfaceNum=0//缺省程控接口编号
		pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
		if(pStr==NULL){
			sprintf(pErrMsg,"读取仪器设备%d[缺省程控接口编号]-%s",i,SystemMsg);
			return -1;
			};
		//取得缺省程控接口编号
		nReturnStatus=GetMatchIntItemFromOneLine(SystemMsg,"nInterfaceNum",&(LocalSet.Machines[i].nInterfaceNum),-1,21);//从字符串中提取特定字段对应的整形数值
		if(nReturnStatus<0){
			sprintf(pErrMsg,"格式化仪器设备%d[缺省程控接口编号]-%s",i,SystemMsg);
			return -1;
			};
		//第10+i*7+4行，nLogicalAddress=26//缺省接口逻辑地址
		pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
		if(pStr==NULL){
			sprintf(pErrMsg,"读取仪器设备%d[缺省接口逻辑地址]-%s",i,SystemMsg);
			return -1;
			};
		//取得缺省接口逻辑地址
		nReturnStatus=GetMatchIntItemFromOneLine(SystemMsg,"nLogicalAddress",&(LocalSet.Machines[i].nLogicalAddress),-1,MAX_VXI_LOGICAL_ADDRESS+1);//从字符串中提取特定字段对应的整形数值
		if(nReturnStatus<0){
			sprintf(pErrMsg,"格式化仪器设备%d[缺省接口逻辑地址]-%s",i,SystemMsg);
			return -1;
			};
		//第10+i*7+5行，TDFilename="AV43003.DLL"//测试驱动程序文件名称
		pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
		if(pStr==NULL){
			sprintf(pErrMsg,"读取仪器设备%d[测试驱动程序文件名称]-%s",i,SystemMsg);
			return -1;
			};
		//取得测试驱动程序文件名称
		nReturnStatus=GetMatchStringItemFromOneLine(SystemMsg,"TDFilename",LocalSet.Machines[i].TDFilename,MAX_PATHNAME_LEN);//从字符串中提取特定字段对应的字符串数值
		if(nReturnStatus<0){
			sprintf(pErrMsg,"格式化仪器设备%d[测试驱动程序文件名称]-%s",i,SystemMsg);
			return -1;
			};
		//第10+i*7+6行，SPFilename="powermeter\av43003.exe"//测试软面板文件名称
		pStr=fgets (SystemMsg, MAX_STR_LENGTH, pfr);
		if(pStr==NULL){
			sprintf(pErrMsg,"读取仪器设备%d[测试软面板文件名称]-%s",i,SystemMsg);
			return -1;
			};
		//取得测试软面板文件名称
		nReturnStatus=GetMatchStringItemFromOneLine(SystemMsg,"SPFilename",LocalSet.Machines[i].SPFilename,MAX_PATHNAME_LEN);//从字符串中提取特定字段对应的字符串数值
		if(nReturnStatus<0){
			sprintf(pErrMsg,"格式化仪器设备%d[测试软面板文件名称]-%s",i,SystemMsg);
			return -1;
			};
		};//end of for(;;)
	(*pLocalInstrs)=LocalSet;  */
	return 0;
}

//搭建信息分仪器检查
int SysCheckPanelCheckOne (ZXCINSTSTRUCT *pInstr)
{
  int nReturnStatus;//函数返回状态
  ViSession nHandle;//仪器设备程控句柄
  HMODULE nDllModule;//动态库控制句柄
  
  //对控制句柄赋初值
  nHandle=-1;//初值
  nDllModule=NULL;//初值
	
	SetWaitCursor (0);
  nReturnStatus=InstrumentInitialize(pInstr,&nDllModule,&(nHandle),SystemMsg);//对仪器进行初始化
  SetWaitCursor (0);
  if(nReturnStatus<0){
    ShowSystemErrorMsg(1,1,SystemMsg);
    return -1;
    };
	SetWaitCursor (0);
  nReturnStatus=InstrumentClose(pInstr,&nDllModule,&(nHandle),SystemMsg);//对仪器进行关闭
  SetWaitCursor (0);
  if(nReturnStatus<0){
    ShowSystemErrorMsg(1,1,SystemMsg);
    return -1;
    };
  return 0;
}

//改变表的行背景
void UpdateRowBackgrounds (int panel, int control, int coloring,int verticalGrid)
{
  int nNumRows;//保存行总数目
  int nRowIndex;//保存临时行索引
    
  SetTableCellRangeAttribute (panel, control, VAL_TABLE_ENTIRE_RANGE,ATTR_VERTICAL_GRID_VISIBLE, verticalGrid);
  GetNumTableRows (panel, control, &nNumRows);
  for (nRowIndex = 1; nRowIndex <= nNumRows; nRowIndex++){
    if ((nRowIndex % 2) || !coloring)
      SetTableCellRangeAttribute (panel, control, VAL_TABLE_ROW_RANGE(nRowIndex), ATTR_TEXT_BGCOLOR,VAL_WHITE);
    else
      SetTableCellRangeAttribute (panel, control, VAL_TABLE_ROW_RANGE(nRowIndex), ATTR_TEXT_BGCOLOR,0xD0D0D0L);
    };
  SetTableSelection (panel,control, VAL_TABLE_ROW_RANGE(1));
  return;
}

//程控函数功能：仪器设备初始化
ViStatus _VI_FUNC InstrumentInitialize (ZXCINSTSTRUCT *pInstr,HMODULE *pnDllModule,ViSession *pnInstrumentHandle,char *pErrMsg)
{

  return 0;
}

//程控函数功能：仪器设备关闭
ViStatus _VI_FUNC InstrumentClose (ZXCINSTSTRUCT *pInstr,HMODULE *pnDllModule,ViSession *pnInstrSession,char *pErrMsg)
{
 
  return 0;
}

//打印当前轨迹图形
int PrintBitResult(int panel,int control)
{
  int nReturnStatus;//函数调用返回状态
	
	nReturnStatus=GetPrintersNum();//取得当前打印机的数目
  if(nReturnStatus<0){//出现错误
    ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);//显示系统出错信息
		return -1;
  	}
  else if(nReturnStatus==0){//没有打印机
		ShowSystemErrorMsg(1,1,"当前打印机为空，请先安装一个打印机！");//显示系统出错信息
		return -1;
    };
	SetPrintAttribute (ATTR_ORIENTATION, VAL_USE_PRINTER_SETTING);
  nReturnStatus = PrintCtrl (panel,control, NULL, 1, 1);
  if(nReturnStatus==0){
		GenericMessagePopup("提示", "输出数据已经送给打印机！", "确定(__O)", NULL, NULL, 0, 0, 0,
													 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
    return 0;
    }
  else if(nReturnStatus>0){
    switch(nReturnStatus){
      case VAL_TOO_MANY_COPIES://              (1<<0)
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"VAL_TOO_MANY_COPIES");
        break;
      case VAL_NO_MULTIPLE_COPIES://           (1<<1)
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"VAL_NO_MULTIPLE_COPIES");
        break;
      case VAL_NO_DUPLEX://                    (1<<2)
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"VAL_NO_DUPLEX");
        break;
      case VAL_NO_LANDSCAPE://                 (1<<3)
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"VAL_NO_LANDSCAPE");
        break;
      case VAL_CANT_FORCE_MONO://              (1<<4)
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"VAL_CANT_FORCE_MONO");
        break;
      case VAL_NO_SUCH_XRESOLUTION://          (1<<5)
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"VAL_NO_SUCH_XRESOLUTION");
        break;
      case VAL_NO_MULTIPLE_XRESOLUTIONS://     (1<<6)
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"VAL_NO_MULTIPLE_XRESOLUTIONS");
        break;
      case VAL_NO_SUCH_YRESOLUTION://          (1<<7)
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"VAL_NO_SUCH_YRESOLUTION");
        break;
      case VAL_NO_MULTIPLE_YRESOLUTIONS://     (1<<8)
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"VAL_NO_MULTIPLE_YRESOLUTIONS");
        break;
      case VAL_NO_SEPARATE_YRESOLUTION://      (1<<9)
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"VAL_NO_SEPARATE_YRESOLUTION");
        break;
      case VAL_USER_CANCEL://                  (1<<10)
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"用户取消了打印！");
        break;
      default:
        sprintf(TempOutputBuf,"返回代码:%X,%s",nReturnStatus,"未知错误！");
        break;
      };
		ShowSystemErrorMsg(1,1,TempOutputBuf);//显示系统出错信息
		return -1;
    };
  sprintf(TempOutputBuf,"返回错误代码：%X,打印处理被取消了！",nReturnStatus);
  ShowSystemErrorMsg(1,1,TempOutputBuf);//显示系统出错信息
  return 0;
}

//取得当前打印机的数目
int GetPrintersNum(void)
{      
  int nPrinterNum,nReadSize;
  int nReturnStatus;//函数调用返回句柄
//  PRINTER_INFO_1 *pCurrentPrinter;
//  int i;//临时整型变量
  nReturnStatus=EnumPrinters(PRINTER_ENUM_LOCAL,"",1,SystemMsg,1024,&nReadSize,&nPrinterNum);
  if(nReturnStatus==0) {
    ShowSystemErrorMsg(1,1,"系统出现错误！");
    return -1;
    };
/*    pCurrentPrinter=(PRINTER_INFO_1 *)SystemMsg;
    TempOutputBuf[0]=0x0;
    for(i=0;i<nPrinterNum;i++){
      sprintf(TempOutputBuf+strlen(TempOutputBuf),"\n%s",pCurrentPrinter[i].pName,pCurrentPrinter[i].pDescription);
      };
    MessagePopup("打印机信息", TempOutputBuf);*/
  return nPrinterNum;
}        

//自检测窗口回调函数
int CVICALLBACK SysCheckPanelCallback (int panel, int event, void *callbackData,
		int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_PANEL_SIZE:
			SetSysCheckPanelControlsPos(panel);//根据窗口HEIGHT、WIDTH重新设定当前各个控件的位置坐标
			break;
		};
	return 0;
}

//根据窗口HEIGHT、WIDTH重新设定当前各个控件的位置坐标
void SetSysCheckPanelControlsPos(int panel)
{
  int nTempHeight,nTempWidth;//保存窗口高度与宽度
  
  //取得屏幕窗口坐标
  GetPanelAttribute (panel, ATTR_HEIGHT, &nTempHeight);
  if(nTempHeight<300) {//高度范围
    nTempHeight=300;
    SetPanelAttribute (panel, ATTR_HEIGHT, nTempHeight);
    };
  GetPanelAttribute (panel, ATTR_WIDTH, &nTempWidth);
  if(nTempWidth<480) {//宽度范围
    nTempWidth=480;
    SetPanelAttribute (panel, ATTR_WIDTH, nTempWidth);
    };
  
  //间隔为10
  SetCtrlAttribute (panel, SYSCHECK_TABLE_MAKE, ATTR_HEIGHT,	nTempHeight-54);//24+10+10+10
	SetCtrlAttribute (panel, SYSCHECK_TABLE_MAKE, ATTR_WIDTH, nTempWidth-20);
	SetCtrlAttribute (panel, SYSCHECK_CB_QUIT, ATTR_LEFT, nTempWidth-87);//77+10
	SetCtrlAttribute (panel, SYSCHECK_CB_QUIT, ATTR_TOP, nTempHeight-34);//10+24
	SetCtrlAttribute (panel, SYSCHECK_CB_CHECK, ATTR_LEFT, nTempWidth-87*2);
	SetCtrlAttribute (panel, SYSCHECK_CB_CHECK, ATTR_TOP, nTempHeight-34);//10+24
	SetCtrlAttribute (panel, SYSCHECK_CB_PRINT, ATTR_LEFT, nTempWidth-87*3);
	SetCtrlAttribute (panel, SYSCHECK_CB_PRINT, ATTR_TOP, nTempHeight-34);//10+24
  return;
}

//UUT选择对话框面板回调函数：确定按钮
int CVICALLBACK WizardUUTPanelOKCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;
	char    FilePath[512];
	FILE* ptr;
	switch (event) {
		case EVENT_COMMIT:
			GetCtrlVal (panel, WIZARDUUT_STRING_SEQFILENAME,TempSeqFile); 
  			GetCtrlVal (panel, WIZARDUUT_ATSCODE,pATSCode);
			sprintf(FilePath,"%s\\%s",ExecuteBeginDir,ATSCODEFILENAME);
			ptr=fopen(FilePath,"w" );
			if(ptr==NULL)
			{
				//return -1;	
			}
			else 
			{
				fwrite(pATSCode,ATSCODE_MAXLEN,1,ptr);	
			}
			fclose(ptr);
			QuitUserInterface(0);
			break;
		}
	return 0;
}

//UUT选择对话框面板回调函数：取消按钮
int CVICALLBACK WizardUUTPanelCancelCBCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	switch (event) {
		case EVENT_COMMIT:
			QuitUserInterface(1);
			break;
		}
	return 0;
}

//UUT选择面板回调函数：UUT选择
int CVICALLBACK WizardUUTPanelRingUUTSCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nIndex;//控件数值
	int nReturnStatus;//函数调用返回句柄
	int count;
	
	switch (event) {
		case EVENT_COMMIT:
			GetNumListItems (panel, control, &count);    
			if(count==0)
			{
				nUUTIndex = -1;
				return 0;
			}
			
			GetCtrlVal (panel, control, &nIndex);
			SetWaitCursor (0);
			nReturnStatus=GetUUTsInfosFromDatabaseTable(nIndex,&CurrentUUT);//根据索引数值从数据库表信息中获取UUT信息
			SetWaitCursor (0);
			if(nReturnStatus<0){
				ShowDatabaseErrMsg();
				break;
				};
			nReturnStatus=GetSeqFilenameFromUUTInfos(nWorkMode,&CurrentUUT,SystemMsg);//根据工作模式与UUT信息获取对应的测试序列名称
			if(nReturnStatus<0){
				break;
				};
			SetCtrlVal (panel, WIZARDUUT_STRING_SEQFILENAME,SystemMsg);
			//DisplayImageFile (panel, WIZARDUUT_PICTURE_UUT, CurrentUUT.BitmapFilename);
			nUUTIndex=nIndex;
			break;
		};
	return 0;
}

//UUT选择面板回调函数：工作模式选择
int CVICALLBACK WizardUUTPanelRingWorkModeCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nValue;//返回数值
	int nReturnStatus;//函数调用返回状态
	
	switch (event) {
		case EVENT_VAL_CHANGED:
			GetCtrlVal (panel, control, &nValue);
			nWorkMode=nValue;
			if(nWorkMode<0) nWorkMode=0;
			else if(nWorkMode>=MAX_WORKMODE_NUM) nWorkMode=MAX_WORKMODE_NUM-1;
			nReturnStatus=GetSeqFilenameFromUUTInfos(nWorkMode,&CurrentUUT,SystemMsg);//根据工作模式与UUT信息获取对应的测试序列名称
			if(nReturnStatus<0){
				break;
				};
			SetCtrlVal (panel, WIZARDUUT_STRING_SEQFILENAME,SystemMsg);
			break;
		}
	return 0;
}

//〖函数功能〗：显示UUT选择向导，返回：0,确定;1,取消;else,错误.
int DisplayWizardUUT(int panel)
{
 // int i;//临时循环变量
  int nReturnStatus;//函数调用返回句柄
  int nLocalPanelHandle;//临时控制句柄
  char FilePath[512];
  FILE *ptr;
  
  nLocalPanelHandle=LoadPanel(panel, MainUirFilename, WIZARDUUT);
  if(nLocalPanelHandle < 0){
		ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
    return -1;
    };
	
	//窗口的控件处理
	SetCtrlAttribute (nLocalPanelHandle, WIZARDUUT_DECORATION, ATTR_FRAME_COLOR, WIZARD_BG_COLOR);
	SetCtrlAttribute (nLocalPanelHandle, WIZARDUUT_RING_UUTS, ATTR_FRAME_COLOR,WIZARD_EDIT_FRAME_COLOR);
	SetCtrlAttribute (nLocalPanelHandle, WIZARDUUT_RING_UUTS, ATTR_TEXT_BGCOLOR,WIZARD_EDIT_BG_COLOR);
	SetCtrlAttribute (nLocalPanelHandle, WIZARDUUT_ATSCODE, ATTR_TEXT_BGCOLOR,WIZARD_EDIT_BG_COLOR);
	
	sprintf(FilePath,"%s\\%s",ExecuteBeginDir,ATSCODEFILENAME);
	ptr=fopen(FilePath,"rt" );
	if(ptr==NULL) 
	{
			sprintf(	pATSCode, "Z0404198");
	  SetCtrlVal (nLocalPanelHandle, WIZARDUUT_ATSCODE,pATSCode );  
	}
	else
	{
	nReturnStatus=fread(pATSCode,ATSCODE_MAXLEN,1,ptr); 
	SetCtrlVal (nLocalPanelHandle, WIZARDUUT_ATSCODE, pATSCode); 
	if(nReturnStatus==-1)
		return -1; 
	fclose(ptr); 
	}
	 
	
  //提取UUT信息并显示
	SetWaitCursor (0);
//  nReturnStatus=ExtractAndShowUUTsInfos(nLocalPanelHandle,WIZARDUUT_RING_UUTS);//提取UUT信息并显示
//  SetWaitCursor (0);
//	if(nReturnStatus<0){
//		ShowDatabaseErrMsg(); 
//		return -1;
//		};

	if(nWorkMode<0) nWorkMode=0;
	else if(nWorkMode>=MAX_WORKMODE_NUM) nWorkMode=MAX_WORKMODE_NUM-1;

	WizardUUTPanelRingUUTSCallback(nLocalPanelHandle,WIZARDUUT_RING_UUTS,EVENT_COMMIT,NULL,0,0);
 	GetCtrlVal (nLocalPanelHandle, WIZARDUUT_STRING_SEQFILENAME,TempSeqFile);  
	nReturnStatus=InstallPopup(nLocalPanelHandle);
  if(nReturnStatus == 0){//成功了
    nReturnStatus=RunUserInterface();
    RemovePopup (0);
    return nReturnStatus;
    };
 
  ShowSystemErrorMsg(1,1,SYS_ERROR_MSG);
  DiscardPanel(nLocalPanelHandle);
  return -1;
}

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemSysmanageCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	CommandButtonSysMakeCallback (nMainPanelHandle,MAINPANEL_CB_SYSMAKE,EVENT_COMMIT,NULL,0,0);
}

//下拉式菜单回调函数：
/*void CVICALLBACK MainMenuItemSelftestCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	CommandButtonSelftestCallback (nMainPanelHandle,MAINPANEL_CB_SELFTEST,EVENT_COMMIT,NULL,0,0);
}	 */

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemSysCalCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	CommandButtonSystemCalibrationCallback (nMainPanelHandle,MAINPANEL_CB_SYSCAL,EVENT_COMMIT,NULL,0,0);
}

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemDatamanageCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	CommandButtonDataAnalyzeCallback (nMainPanelHandle,MAINPANEL_CB_DATAANA,EVENT_COMMIT,NULL,0,0);
}
/*
//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemVIsCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	ShowSystemErrorMsg(1,1,"Not ready!");
}
*/
//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemManageResourcesCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	CommandButtonSysMakeCallback (nMainPanelHandle,MAINPANEL_CB_SYSMAKE,EVENT_COMMIT,NULL,0,0);
}

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemManageOptionsCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	CommandButtonOptionsCallback (nMainPanelHandle,MAINPANEL_CB_OPTIONS,EVENT_COMMIT,NULL,0,0);
}

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemManageUsersCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	CommandButtonMUsersgCallback (nMainPanelHandle,MAINPANEL_CB_MUSERS,EVENT_COMMIT,NULL,0,0);
}

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemQuitallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	CommandButtonQuitSystemCallback (nMainPanelHandle,MAINPANEL_CB_QUIT,EVENT_COMMIT,NULL,0,0);
}

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemHelpCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	//ShowHtmlHelp ("help.chm", HH_DISPLAY_TOPIC, 0); //add0919
	CommandButtonOnlineHelpCallback  (nMainPanelHandle,MAINPANEL_CB_ONLINEHELP,EVENT_COMMIT,NULL,0,0);
}

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemAboutCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
  InitDisplayCopyrightMsg();
  if(nRegisterOn==0){//如果没有注册，需要如下处理：
    SetCtrlAttribute (nSplashPanelHandle, SPLASH_TIMER_REGISTER, ATTR_ENABLED, 1);
    };
  SetCtrlAttribute (nSplashPanelHandle, SPLASH_TIMER_COPYRIGHT, ATTR_ENABLED, 1);//打开显示COPYRIGHT时钟计数器
  DisplayPanel (nSplashPanelHandle);
  SetCtrlAttribute (nSplashPanelHandle, SPLASH_CANVAS_COPYRIGHT,ATTR_VISIBLE, 1);//显示CANVAS
  return;
}

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemAutoCheckCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	CommandButtonAutoCheckCallback (nMainPanelHandle,MAINPANEL_CB_AUTOCHECK,EVENT_COMMIT,NULL,0,0);
}

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemOperatorCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	CommandButtonOperatorCallback  (nMainPanelHandle,MAINPANEL_CB_OPERATOR,EVENT_COMMIT,NULL,0,0);
}

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemBitCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	//ExecuteSysCheck();//执行系统自检测
}

//下拉式菜单回调函数：
void CVICALLBACK MainMenuItemSeqeditCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
	CommandButtonSequenceEditCallback (nMainPanelHandle,MAINPANEL_CB_SEQEDIT,EVENT_COMMIT,NULL,0,0);
}
/*----------------------------------------------------------------------------*/
/* 源程序代码结束                                                             */
/*----------------------------------------------------------------------------*/

int CVICALLBACK WizardUUTPanelOpenElseSeqCallback (int panel, int control, int event,
		void *callbackData, int eventData1, int eventData2)
{
	int nReturnStatus;//函数调用返回状态
  unsigned char localSeqeditFilename[MAX_PATHNAME_LEN];//保存临时文件名称
	char ProjectDir[MAX_PATHNAME_LEN];
	
	
	switch (event)
	{
		case EVENT_COMMIT:
			GetProjectDir (ProjectDir);
			strcat(ProjectDir,"\\user");
			nReturnStatus = FileSelectPopup (ProjectDir, "*.seq", "测试序列文件(*.seq)",
																	 "请选择将要打开的另外测试序列文件名称？", VAL_OK_BUTTON, 0, 1,
																	 1, 0, localSeqeditFilename);
  		    if(nReturnStatus==1)
		    {
			  openElseSeqFlag=1;
    		  strcpy(TempSeqFile,localSeqeditFilename);
			  SetWaitCursor (0);  	
			  SetCtrlVal (panel, WIZARDUUT_STRING_SEQFILENAME,localSeqeditFilename);
			}

			break;
	}
	return 0;
}

void CVICALLBACK SftMenuCallback (int menuBar, int menuItem, void *callbackData,
		int panel)
{
		char LocalFileName[MAX_PATHNAME_LEN];//保存文件信息  
		char msg[512];
		int  nReturnStatus;
		switch(menuItem)
		{
			case MAINMENU_SFT_PPY:
				sprintf(LocalFileName,"%s\\sfp\\spectrum.EXE",ExecuteBeginDir);
				break;
			case MAINMENU_SFT_SWITCH:
				sprintf(LocalFileName,"%s\\sfp\\SWITCH.EXE",ExecuteBeginDir);
				break;
			case MAINMENU_SFT_SOURCE:
				sprintf(LocalFileName,"%s\\sfp\\SOURCE.EXE",ExecuteBeginDir);
				break;
			case MAINMENU_SFT_POWERMETER:
				sprintf(LocalFileName,"%s\\sfp\\POWERMETER.EXE",ExecuteBeginDir);
				break;
			case MAINMENU_SFT_DC:
				sprintf(LocalFileName,"%s\\sfp\\dcmodule.EXE",ExecuteBeginDir);
				break;
			case MAINMENU_SFT_ANA:
				sprintf(LocalFileName,"%s\\sfp\\VECTOR.EXE",ExecuteBeginDir);
				break;
			case MAINMENU_SFT_BWY:
				sprintf(LocalFileName,"%s\\sfp\\network.EXE",ExecuteBeginDir);
				break;
			case MAINMENU_SFT_PLJ:
				sprintf(LocalFileName,"%s\\sfp\\cymometer.EXE",ExecuteBeginDir);
				break;
			
				
		}
		 nReturnStatus = LaunchExecutable (LocalFileName);// system (LocalFileName);
		  if(nReturnStatus<0){
		  	//DisplayExecuteErrorMsg(nReturnStatus);//显示执行错误信息
			 sprintf(msg,"打开虚拟软面板%s出错！",LocalFileName);
			 MessagePopup ("错误", msg);
		  	};
}
