/*
〖软件名称〗：AV70002软件平台
〖模块名称〗：Splash （如有更改，请及时通知相关人员！）
〖功能说明〗：版本及注册时使用的函数与变量等,包含下列文件：
			1，splach.c,源程序文件；
			2，splash.uir,用户界面文件；
			3，splash.h,用户界面头文件；
			4，splash.icd,程序接口交换文件。
〖输入说明〗：无
〖输出说明〗：无
〖编 写 者〗：赵秀才
〖版权说明〗：版权所有 拷贝必究
〖版 本 号〗：V0.1.0.0
〖代码审查〗：贺稳安
〖开发历史〗： 
		1，2004-7-19 赵秀才
		   完成软件编码调试与单元测试工作。
		2，2004-12-13 赵秀才
			 统一为可公用调用格式。
		3，2005-12-23 赵秀才
			 修改了文件路径处理的缺陷。
			 
〖其他说明〗：
	  1，由于窗口句柄nSplashPanelHandle是全局使用变量，需要最先被装入，方法为：
		  nSplashPanelHandle= LoadPanel (0, SPLASHUIRFILENAME, SPLASH);//装入SPLASH窗口
		  if (nSplashPanelHandle < 0){
				GenericMessagePopup ("错误", "不能分配内存给面板！", "确定(__O)", NULL, NULL, 0, 0, 0,
														 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
			  ···//释放其他的各种资源
		    return -1;
		    };

	  2，需要在软件初始化时检查当前软件是否为合法，调用方法为：
		  if(CheckSerialNumber()==0){
		    nRegisterOn=1;
		    sprintf(SystemMsg,"%s\n%s",Sn.UserName,Sn.CompanyName);
		    SetCtrlVal (nSplashPanelHandle,SPLASH_TEXTMSG_SN,SystemMsg);
		    SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_SNTITLE, ATTR_VISIBLE,1); //使显示有效，以便显示版权信息
		    SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_SN, ATTR_VISIBLE,1);      //使显示有效，以便显示版权信息
		    }
		  else{
		    nRegisterOn=0;
		    strcpy(Sn.UserName,"未注册用户");
		    strcpy(Sn.Number,"xxxxxxxxxxx");
		    SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_REGHINT, ATTR_VISIBLE,1); //使注册提示显示有效，以便用户注册
		    SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_REGISTER, ATTR_VISIBLE,1);//使注册提示显示有效，以便用户注册
		    };
		3，推荐“关于···”的回调函数为：
		  InitDisplayCopyrightMsg();//初始化显示版本信息
		  if(nRegisterOn==0){//如果没有注册，需要如下处理：
		    SetCtrlAttribute (nSplashPanelHandle, SPLASH_TIMER_REGISTER, ATTR_ENABLED, 1);//注册机制使能
		    };
		  SetCtrlAttribute (nSplashPanelHandle, SPLASH_TIMER_COPYRIGHT, ATTR_ENABLED, 1);//打开显示COPYRIGHT时钟计数器
		  DisplayPanel (nSplashPanelHandle);//显示SPLASH面板
		  SetCtrlAttribute (nSplashPanelHandle, SPLASH_CANVAS_COPYRIGHT,ATTR_VISIBLE, 1);//显示CANVAS控件
		4，软件退出时，注意释放窗口控件资源，方法为：
			DiscardPanel (nSplashPanelHandle);//释放PANEL资源
		5，在使用SPLASH的源程序文件中需要包含文件splash.icd，如下：
			#include "splash.icd"//版本信息交换文件
*/

/*----------------------------------------------------------------------------*/
/* 包括头文件（Include files）声明                                            */
/*----------------------------------------------------------------------------*/
#include <windows.h>//Master include file for Windows applications
#include <ansi_c.h>//ANSI Standard C Library
#include <cvirte.h>//CVI Run-Time Engine DLL
#include <userint.h>//LabWindows/CVI User Interface Library
#include <utility.h>//LabWindows/CVI Utility Library
#include "splash.icd"//SPLASH版本信息交换文件

/*----------------------------------------------------------------------------*/
/* 内部变量声明                                                               */
/*----------------------------------------------------------------------------*/
int nRegisterOn = 0;//使用软件是否已经注册
SERIALNUM Sn;//保存软件序列号信息
int nShowSplashFlag = 1;//是否进行启动SPLASH显示 add20070831

int nSplashPanelHandle;//关于窗口句柄
int nRegisterPanelHandle;//注册窗口句柄
char CopyrightFontName[MAX_FONTNAME_CHARS]="秀体";//显示ABOUT信息所使用的字体名称
int nMsgCounter=0;//显示ABOUT信息计数器使用计数
int nMsgCounterTotal;//指示计数器终止值
int nMsgSelect=0;//指示显示的字符串数组
int nMsgNumber=0;//指示显示字符串

//下面是版本及注册时使用的信息	
#define COPYRIGHTMSGNUM1   20//版本显示信息1行数
#define COPYRIGHTMSGNUM2   19//版本显示信息2行数

COPYRIGHTMSG *CopyrightMsg;//指示当前的版本显示信息
COPYRIGHTMSG CopyrightMsg1[COPYRIGHTMSGNUM1]={//版本显示信息1：联系地址信息
//COLOR    Size B   I   U   S
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},                               
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},                               
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},                               
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},                               
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},                               
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},                               
{VAL_BLUE , 14, 1,  0,  0,  0,  "软件开发"},                       
{VAL_BLACK, 14, 0,  0,  0,  0,  "中国电子科技集团公司"},   
{VAL_BLACK, 12, 0,  0,  0,  0,  "第四十一研究所计算中心"},
{VAL_RED,   12, 0,  0,  0,  0,  "版权所有,翻版必究"},              
{VAL_WHITE, 12, 0,  0,  0,  0,  ""},                               
{VAL_BLUE , 14, 1,  0,  0,  0,  "电子信箱"},
{VAL_BLACK, 12, 0,  0,  0,  0,  "eiqd@ei-electro.com"},
{VAL_BLACK, 12, 0,  0,  0,  0,  ""},                               
{VAL_BLUE , 14, 1,  0,  0,  0,  "互联网址"},
{VAL_BLACK, 12, 0,  0,  0,  0,  "http://www.ei41-qd.com.cn"},      
{VAL_BLACK, 12, 0,  0,  0,  0,  ""},                               
{VAL_BLUE , 14, 1,  0,  0,  0,  "联系地址"},
{VAL_BLACK, 12, 0,  0,  0,  0,  "山东省青岛市黄岛区香江路98号"},
{VAL_BLACK, 12, 0,  0,  0,  0,  "邮政编码：266555"},
};

COPYRIGHTMSG CopyrightMsg2[COPYRIGHTMSGNUM2]={//版本显示信息2：软件开发信息
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},
{VAL_BLACK, 14, 0,  0,  0,  0,  "中国电子科技集团公司"},   
{VAL_BLACK, 12, 0,  0,  0,  0,  "第四十一研究所研发七部"},
{VAL_BLACK, 13, 1,  0,  0,  0,  "版权所有,翻版必究"},
{VAL_BLACK, 13, 1,  0,  0,  0,  "2010年5月"},
{VAL_WHITE, 12, 0,  0,  0,  0,  ""},
{VAL_BLUE,  14, 1,  0,  0,  0,  "软件设计"},
{VAL_BLACK, 12, 0,  0,  0,  0,  "王盘伟"},
{VAL_BLUE,  14, 1,  0,  0,  0,  "软件开发"},
{VAL_BLACK, 12, 0,  0,  0,  0,  "王盘伟 关彬"},
{VAL_BLUE,  14, 1,  0,  0,  0,  "软件测试"},
{VAL_BLACK, 12, 0,  0,  0,  0,  "关彬"},
{VAL_BLACK, 12, 0,  0,  0,  0,  ""},
{VAL_WHITE, 20, 0,  0,  0,  0,  ""},
};

/*----------------------------------------------------------------------------*/
/* 内部函数声明                                                               */
/*----------------------------------------------------------------------------*/
int GetSerialNumber(void);//取得硬盘序列号，并且将其放入SystemMsg中！
int CheckSerialNumber(void);//检查是否是合法软件
void InitDisplayCopyrightMsg(void);//初始化显示版本信息

/*----------------------------------------------------------------------------*/
/* 内部函数定义                                                               */
/*----------------------------------------------------------------------------*/
//窗口SPLASH响应,允许用户单击左键隐藏窗口
int CVICALLBACK SplashPanelCallback (int panel, int event, void *callbackData,
        int eventData1, int eventData2)
{
  switch (event){
    case EVENT_LEFT_CLICK:
      if(nRegisterOn==0){//系统没有注册，将处理注册信息
        int nReturnStatus;//保存调用返回状态
        int nNowX,nNowY;//保存当前鼠标位置
        int nCtrTop,nCtrLeft,nCtrHeight,nCtrWidth;//保存控件位置坐标信息
        
        nReturnStatus=GetRelativeMouseState(nSplashPanelHandle,0,&nNowX,&nNowY,NULL,NULL,NULL);
        if(nReturnStatus!=0) 
          return -1;
        nReturnStatus=GetCtrlBoundingRect(nSplashPanelHandle,SPLASH_TEXTMSG_REGISTER,&nCtrTop,&nCtrLeft,&nCtrHeight,&nCtrWidth);
        if(nReturnStatus!=0) 
          return -1;
        if(nNowY>=nCtrTop&&nNowY<=(nCtrTop+nCtrHeight)&&nNowX>=nCtrLeft&&nNowX<=(nCtrLeft+nCtrWidth)){//主窗口进行任何处理如下：
					char LocalFilename[MAX_PATHNAME_LEN];//临时文件名称
					char LocalDir[MAX_PATHNAME_LEN];//保存临时文件路径
				  nReturnStatus=GetModuleDir (__CVIUserHInst,LocalDir);
				  if(nReturnStatus<0){
						GenericMessagePopup ("错误", SysErrorMsg, "确定(__O)", NULL, NULL, 0, 0, 0,
																 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
				  	return -1;
				  	};
					sprintf(LocalFilename,"%s\\%s",LocalDir,SPLASHUIRFILENAME);
        
        	nRegisterPanelHandle = LoadPanel (panel, LocalFilename, REGISTER);
          if (nRegisterPanelHandle < 0){
						GenericMessagePopup ("错误", SysErrorMsg, "确定(__O)", NULL, NULL, 0, 0, 0,
																 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);

            return -1;                         
            };
          
          //计算密码号 ==》Sn.KeyCode
          GetSerialNumber();//取得硬盘序列号，并且将其放入SystemMsg中！
          strcpy(Sn.KeyCode,SystemMsg);
          SetCtrlVal (nRegisterPanelHandle, REGISTER_TEXTBOX_KEYCODE, Sn.KeyCode);
          SetCtrlVal (nRegisterPanelHandle, REGISTER_TEXTBOX_USERNAME, Sn.UserName);
          SetCtrlVal (nRegisterPanelHandle, REGISTER_TEXTBOX_COMPANYNAME, Sn.CompanyName);
          SetCtrlVal (nRegisterPanelHandle, REGISTER_TEXTBOX_NUMBER, Sn.Number);//赋予初值
          
          nReturnStatus=InstallPopup(nRegisterPanelHandle);
          if(nReturnStatus == 0){
            RunUserInterface();
            RemovePopup (0);
            }
          else{
						GenericMessagePopup ("错误", SysErrorMsg, "确定(__O)", NULL, NULL, 0, 0, 0,
																 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);

            DiscardPanel (nRegisterPanelHandle);
            };
          }
        else{//如果没有注册，单击鼠标左键将隐藏窗口
          SetCtrlAttribute (nSplashPanelHandle, SPLASH_TIMER_COPYRIGHT, ATTR_ENABLED, 0);//关闭显示COPYRIGHT时钟计数器
          SetCtrlAttribute (nSplashPanelHandle, SPLASH_CANVAS_COPYRIGHT,ATTR_VISIBLE, 0);//隐藏CANVAS
          SetCtrlAttribute (nSplashPanelHandle, SPLASH_TIMER_REGISTER, ATTR_ENABLED, 0);//关闭时钟计数器
          HidePanel (nSplashPanelHandle);
          };
        }
      else{//如果已经注册，单击鼠标左键将隐藏窗口
        SetCtrlAttribute (nSplashPanelHandle, SPLASH_TIMER_COPYRIGHT, ATTR_ENABLED, 0);//关闭显示COPYRIGHT时钟计数器
        SetCtrlAttribute (nSplashPanelHandle, SPLASH_CANVAS_COPYRIGHT,ATTR_VISIBLE, 0);//隐藏CANVAS
        HidePanel (nSplashPanelHandle);
        };
      break;
    };
  return 0;
}

//用户注册窗口：确定按钮回调函数
int CVICALLBACK RegisterPanelCBOkCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int i;//临时变量
  FILE *fpw;//保存文件指针        
  int nLength,nValue;//保存字节个数与校验和数值
  int nReturnStatus;//保存调用返回状态
  char BaseKey[MAX_KEYS_CHARS];//保存注册信息

  switch (event){
    case EVENT_COMMIT:
      //取得用户名称
      GetCtrlVal(panel,REGISTER_TEXTBOX_USERNAME,SystemMsg);
      if(strlen (SystemMsg) > MAX_USERNAME_CHARS-1){
				GenericMessagePopup ("提示", "您输入的字符数超过允许值,请修改！", "确定(__O)", NULL, NULL, 0,
														 0, 0, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1,
														 VAL_GENERIC_POPUP_BTN1);
        SetActiveCtrl (panel, REGISTER_TEXTBOX_USERNAME);
        break;
        }
      else{
        strcpy(Sn.UserName,SystemMsg);
        };
      //取得公司名称
      GetCtrlVal(panel,REGISTER_TEXTBOX_COMPANYNAME,SystemMsg);
      if(strlen (SystemMsg) > MAX_USERNAME_CHARS-1){
				GenericMessagePopup ("提示", "您输入的字符数超过允许值,请修改！", "确定(__O)", NULL, NULL, 0,
														 0, 0, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1,
														 VAL_GENERIC_POPUP_BTN1);
        SetActiveCtrl (panel, REGISTER_TEXTBOX_COMPANYNAME);
        break;
        }
      else{
        strcpy(Sn.CompanyName,SystemMsg);
        };
			//取得序列号
      GetCtrlVal(panel,REGISTER_TEXTBOX_NUMBER,SystemMsg);
      if(strlen (SystemMsg) > MAX_KEYS_CHARS-1){
				GenericMessagePopup ("提示", "您输入的字符数超过允许值,请修改！", "确定(__O)", NULL, NULL, 0,
														 0, 0, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1,
														 VAL_GENERIC_POPUP_BTN1);
        SetActiveCtrl (panel, REGISTER_TEXTBOX_NUMBER);
        break;
        }
      else{
        strcpy(Sn.Number,SystemMsg);
        };
      
      //取得密匙号
      GetCtrlVal(panel,REGISTER_TEXTBOX_KEYCODE,SystemMsg);//序列号密匙
      if(strlen (SystemMsg) > MAX_KEYS_CHARS-1){
				GenericMessagePopup ("提示", "您输入的字符数超过允许值,请修改！", "确定(__O)", NULL, NULL, 0,
														 0, 0, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1,
														 VAL_GENERIC_POPUP_BTN1);
        SetActiveCtrl (panel, REGISTER_TEXTBOX_KEYCODE);
        break;
        }
      else{
        strcpy(Sn.KeyCode,SystemMsg);
        };

      if(strlen(Sn.KeyCode)!=(MAX_KEYS_CHARS-1)){//一定为11个字节
        GenericMessagePopup ("注册失败！",
                             "您的序列号不正确，请重新输入！\n如果您需要新的软件序列号，请与软件发行者联系，谢谢！",
                             "确定(__O)", NULL, NULL, 0, 0, 0, VAL_GENERIC_POPUP_BTN1,
                             VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
        SetActiveCtrl (nRegisterPanelHandle, REGISTER_TEXTBOX_NUMBER);
        return -1;
        };
      
      //返回用户名数组的ASCII之和
      nValue=0;
      nLength=strlen(Sn.UserName);
      for(i=0;i<nLength;i++){
        nValue+=Sn.UserName[i];
        };//取和
      nLength=strlen(Sn.CompanyName);
      for(i=0;i<nLength;i++){
        nValue+=Sn.CompanyName[i];
        };//取和
      strcpy(BaseKey,Sn.KeyCode);//初始序列号
      nValue=3-nValue%3;//取除数因子
      for(i=0;i<(MAX_KEYS_CHARS-1);i++){//生成序列号
        BaseKey[i]+=BaseKey[i]%nValue;
        };
      nReturnStatus = strcmp (BaseKey, Sn.Number);//比较序列号与根据密匙生成的新序列号是否相同
      if(nReturnStatus==0){//保存序列号入文件
				char LocalFilename[MAX_PATHNAME_LEN];//临时文件名称
				char LocalDir[MAX_PATHNAME_LEN];//保存临时文件路径
	
			  nReturnStatus=GetModuleDir (__CVIUserHInst,LocalDir);
			  if(nReturnStatus<0)
			  	return -1;
				sprintf(LocalFilename,"%s\\%s",LocalDir,REGFILENAME);
      
        fpw=fopen(LocalFilename,"wb");
        if(fpw==NULL){
          GenericMessagePopup ("提示", "打开注册信息文件出错！", "确定(__O)", "", "", NULL, 0, 0,
                               VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
					return -1;
          };
        for(i=0;i<strlen(Sn.UserName);i++){
          Sn.UserName[i]=Sn.UserName[i]^'$';
          };
        for(i=0;i<strlen(Sn.CompanyName);i++){
          Sn.CompanyName[i]=Sn.CompanyName[i]^'$';
          };
        for(i=0;i<strlen(Sn.KeyCode);i++){
          Sn.KeyCode[i]=Sn.KeyCode[i]^'$';
          };
        for(i=0;i<strlen(Sn.Number);i++){
          Sn.Number[i]=Sn.Number[i]^'$';
          };//加密保存
        nReturnStatus = fwrite (&Sn, sizeof(SERIALNUM), 1, fpw);
        if(nReturnStatus!=1){
					GenericMessagePopup ("提示", "写注册信息文件出错！", "确定(__O)", "", "", NULL, 0, 0,
															 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
          fclose(fpw);
          return -1;
          };
        fclose(fpw);
        GenericMessagePopup ("注册成功了！", "谢谢您使用正版软件！", "确定(__O)", NULL, NULL, 0, 0,
                             0, VAL_GENERIC_POPUP_BTN1,
                             VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
        QuitUserInterface(0);//退出此注册对话框
        
        for(i=0;i<strlen(Sn.UserName);i++){
          Sn.UserName[i]=Sn.UserName[i]^'$';
          };
        for(i=0;i<strlen(Sn.CompanyName);i++){
          Sn.CompanyName[i]=Sn.CompanyName[i]^'$';
          };
        for(i=0;i<strlen(Sn.KeyCode);i++){
          Sn.KeyCode[i]=Sn.KeyCode[i]^'$';
          };
        for(i=0;i<strlen(Sn.Number);i++){
          Sn.Number[i]=Sn.Number[i]^'$';
          };//解密使用
        SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_REGHINT, ATTR_VISIBLE,0); //使注册提示显示无效
        SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_REGISTER, ATTR_VISIBLE,0);//使注册提示显示无效
        nRegisterOn=1;
        sprintf(SystemMsg,"%s\n%s",Sn.UserName,Sn.CompanyName);
        SetCtrlVal (nSplashPanelHandle,SPLASH_TEXTMSG_SN,SystemMsg);
        SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_SNTITLE, ATTR_VISIBLE,1); //使显示有效，以便显示版权信息
        SetCtrlAttribute (nSplashPanelHandle, SPLASH_TEXTMSG_SN, ATTR_VISIBLE,1);      //使显示有效，以便显示版权信息
        }
      else{//注册失败了
				GenericMessagePopup ("注册失败！",
														 "您的序列号不正确，请重新输入！\n如果您需要新的软件序列号，请与软件发行者联系，谢谢！",
														 "确定(__O)", NULL, NULL, 0, 0, 0, VAL_GENERIC_POPUP_BTN1,
														 VAL_GENERIC_POPUP_BTN1, VAL_GENERIC_POPUP_BTN1);
        SetActiveCtrl (panel, REGISTER_TEXTBOX_NUMBER);
        };
      break;
    };
  return 0;
}

//用户注册窗口：取消按钮回调函数
int CVICALLBACK RegisterPanelCBCancelCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  switch (event){
    case EVENT_COMMIT:
      QuitUserInterface (0);
      break;
    }
  return 0;
}

//关于SPLASH窗口：关于SPLASH信息回调函数
int CVICALLBACK SplashPanelSelectCopyrightMsgCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  switch (event){
    case EVENT_RIGHT_CLICK:
      nMsgSelect=!nMsgSelect; //取反
      InitDisplayCopyrightMsg();//初始化显示版本信息
      break;
    }
  return 0;
}

//关于SPLASH窗口：计时器回调函数
int CVICALLBACK SplashPanelTimerCallback (int panel, int control, int event,
    void *callbackData, int eventData1, int eventData2)
{
  int nStatus;//保存窗口可见状态
  int nNowX,nNowY;//保存鼠标当前位置 
  int nCtrlTop,nCtrlLeft,nCtrlHeight,nCtrlWidth;//保存控件位置坐标

  switch (event){
    case EVENT_TIMER_TICK:
      GetPanelAttribute(nSplashPanelHandle,ATTR_VISIBLE,&nStatus);
      if(nStatus==1){//可见的
        nStatus=GetRelativeMouseState(nSplashPanelHandle,0,&nNowX,&nNowY,NULL,NULL,NULL);   
        nStatus=GetCtrlBoundingRect(nSplashPanelHandle,SPLASH_TEXTMSG_REGISTER,&nCtrlTop,&nCtrlLeft,&nCtrlHeight,&nCtrlWidth);
        if(nNowY>=nCtrlTop&&nNowY<=(nCtrlTop+nCtrlHeight)&&nNowX>=nCtrlLeft&&nNowX<=(nCtrlLeft+nCtrlWidth)){
          SetMouseCursor(VAL_POINTING_FINGER_CURSOR);
          SetCtrlAttribute(nSplashPanelHandle,SPLASH_TEXTMSG_REGISTER,ATTR_TEXT_COLOR,VAL_RED); 
          }
        else{
          SetMouseCursor(VAL_DEFAULT_CURSOR);
          SetCtrlAttribute(nSplashPanelHandle,SPLASH_TEXTMSG_REGISTER,ATTR_TEXT_COLOR,VAL_BLUE);  
          };
        };
      break;
    }
  return 0;
}

//关于SPLASH窗口：在关于窗口中，显示COPYRIGHT提示信息
int CVICALLBACK SplashPanelCopyrightMessageTimer(int panel, int control, int event,
  void *callbackData, int eventData1, int eventData2)
{
  int nMsgIndex;//保存信息索引数值
  int nReturnStatus;//保存调用返回状态
  int nTop,nLeft,nWidth,nHeight;//保存位置坐标
  int nPosCounter,nArrayCounter;//保存统计信息
  
  switch (event){
    case EVENT_TIMER_TICK:
      nMsgCounter++;
      if(nMsgCounter>nMsgCounterTotal) 
        nMsgCounter=0;
      nArrayCounter=nMsgCounter/16;
      nPosCounter=-nMsgCounter%16;//初始化位置坐标
      CanvasClear (nSplashPanelHandle, SPLASH_CANVAS_COPYRIGHT,VAL_ENTIRE_OBJECT);//清空显示区
      for(nMsgIndex=nArrayCounter;nMsgIndex<nMsgNumber;nMsgIndex++){
        nReturnStatus = CreateMetaFont (CopyrightFontName, "宋体", CopyrightMsg[nMsgIndex].nSize,
																				CopyrightMsg[nMsgIndex].nBold, CopyrightMsg[nMsgIndex].nItalics,
																				CopyrightMsg[nMsgIndex].nUnderlined,
																				CopyrightMsg[nMsgIndex].nStrikeout);//创建字体
        SetCtrlAttribute (nSplashPanelHandle, SPLASH_CANVAS_COPYRIGHT,ATTR_PEN_COLOR, CopyrightMsg[nMsgIndex].nColor);//画线色
        //确定信息显示位置
        GetTextDisplaySize (CopyrightMsg[nMsgIndex].Msg,CopyrightFontName, &nHeight, &nWidth);
        nTop=nPosCounter;
        nLeft=0;
        nWidth=220;
        
        //显示信息
        CanvasDrawText (nSplashPanelHandle, SPLASH_CANVAS_COPYRIGHT, CopyrightMsg[nMsgIndex].Msg,
                        CopyrightFontName, MakeRect (nTop, nLeft, nHeight, nWidth), VAL_CENTER);
        nPosCounter+=16;//位置坐标计算
        if(nPosCounter>118) 
          break;//超出显示范围
        };
      break;
    };
  return 0;
}

//初始化显示版本信息
void InitDisplayCopyrightMsg(void)
{
  int i;//临时变量
  
	SetCtrlVal (nSplashPanelHandle, SPLASH_TEXTMSG_VERSION,PRODUCTION_VERSION);//显示软件产品的版本信息
  SetCtrlAttribute (nSplashPanelHandle, SPLASH_CANVAS_COPYRIGHT,ATTR_PEN_FILL_COLOR, VAL_TRANSPARENT);//画线背景色
  if(nMsgSelect==0){
    CopyrightMsg=CopyrightMsg1;//给显示信息赋值
    nMsgNumber=COPYRIGHTMSGNUM1;//显示信息数
    }
  else{
    CopyrightMsg=CopyrightMsg2;//给显示信息赋值
    nMsgNumber=COPYRIGHTMSGNUM2;//显示信息数
    };
  nMsgCounter=0; //显示信息计数器使用计数
  nMsgCounterTotal=0;//指示计数器终止值
  for(i=0;i<nMsgNumber;i++){
    nMsgCounterTotal+=16;//CopyrightMsg[i].Size+2;//该字体高度为点数加2；
    };
  return ;
}

//在INT数组中转换为CHAR字符串
int GetAsciiFromInt (unsigned int in_data [], int off_start, int off_end,unsigned char *out_char)
{
  int nLoopNum, nLoopNum1;//循环控制变量

  for (nLoopNum = off_start, nLoopNum1 = 0; nLoopNum <= off_end; nLoopNum++){
    out_char [nLoopNum1++] = (unsigned char) (in_data [nLoopNum] / 256);  /* Get High byte */
    out_char [nLoopNum1++] = (unsigned char) (in_data [nLoopNum] % 256);  /* Get Low byte */
    };
  out_char [nLoopNum1] = '\0';  /* Make sure it ends in a NULL character */
  
  return 0;
}

/*
取得硬盘序列号，并且将其放入SystemMsg中！
硬盘序列号:
  英文名 Hard Disk Serial Number, 该号是出厂时生产厂家为区别产品而设
  置的, 是唯一的, 是只读的, 利用硬盘序列号的加密往往是利用其唯一和只
  读的特性, 大多是针对有序列号的IDE HDD而言, 对于没有序列号或SCSI HDD
  硬盘则无能为力,这也是利用它进行加密的局限性.
*/
int GetSerialNumber(void)
{
/*       
  int nOffset;//缓冲区偏移
  int nLength;//数据长度
  int nCounter;//保存循环统计信息
  unsigned int Buffer [256];//数据缓冲区
  nCounter=0;
  while (inp (0x1F7) != 0x50){//等待控制器不忙Wait for controller not busy
    nCounter++;
    if(nCounter>99999){
      sprintf(SystemMsg,"unkown user 8888");
      SystemMsg[11]='\0';
      return -1;
      };
    };
  outp (0x1F6, 0xA0);         // Get first/second drive 
  outp (0x1F7, 0xEC);         // Get drive info data 
  while (inp (0x1F7) != 0x58) // Wait for data ready 
    ;
  for (nOffset = 0; nOffset != 256; nOffset++) //读取数据
    Buffer[nOffset] = inpw (0x1F0);
  GetAsciiFromInt (Buffer, 10, 19,(unsigned char* )SystemMsg);
  nLength=strlen(SystemMsg);
  for(nOffset=0;nOffset<nLength;nOffset++){
    if(SystemMsg[nOffset]==' ') 
      SystemMsg[nOffset]='0';
    };
  if(nLength<11){//只是生成11个字节的数据,如果序列号非11个字节，需要进行处理
    for(nOffset=nLength;nOffset<11;nOffset++)
      SystemMsg[nOffset]='1'+nOffset-nLength;
    };
  SystemMsg[11]='\0';
*/  
  int nYear,nMonth,nDay;
  int nHours,nMinutes,nSeconds;

  GetFileDate (SPLASHUIRFILENAME, &nMonth, &nDay, &nYear);
  GetFileTime (SPLASHUIRFILENAME, &nHours, &nMinutes, &nSeconds);
  sprintf(SystemMsg,"%03d%02d%02d%04d",nSeconds,nMonth,nDay,nYear);
  SystemMsg[11]='\0';
  return 0;
}

//检查是否是合法软件
int CheckSerialNumber(void)
{
  int i;//临时循环变量
  FILE *fpr;//读取文件的指针
  char BaseKey[MAX_KEYS_CHARS];//保存信息
  int nLength;//保存字符串长度
  int nValue;//保存校验和数值
  int nReturnStatus;//保存调用返回状态
	char LocalFilename[MAX_PATHNAME_LEN];//临时文件名称
	char LocalDir[MAX_PATHNAME_LEN];//保存临时文件路径
	
  nReturnStatus=GetModuleDir (__CVIUserHInst,LocalDir);
  if(nReturnStatus<0)
  	return -1;
	sprintf(LocalFilename,"%s\\%s",LocalDir,REGFILENAME);
  
  fpr=fopen(LocalFilename,"rb");
  if(fpr==NULL) 
  	return -1;
  nReturnStatus = fread (&Sn, sizeof(SERIALNUM), 1, fpr);
  if(nReturnStatus!=1) {
    fclose(fpr);
    return -1;
    };
  fclose(fpr);
  //解密
  nLength=strlen(Sn.UserName);
  for(i=0;i<nLength;i++){
    Sn.UserName[i]=Sn.UserName[i]^'$';
    };
  nLength=strlen(Sn.CompanyName);
  for(i=0;i<nLength;i++){
    Sn.CompanyName[i]=Sn.CompanyName[i]^'$';
    };
  nLength=strlen(Sn.KeyCode);
  for(i=0;i<nLength;i++){
    Sn.KeyCode[i]=Sn.KeyCode[i]^'$';
    };
  nLength=strlen(Sn.Number);
  for(i=0;i<nLength;i++){
    Sn.Number[i]=Sn.Number[i]^'$';
    };
  //比较密匙号是否与系统生成的密匙号一致
  GetSerialNumber();//取得硬盘序列号，并且将其放入SystemMsg中！
  nReturnStatus = strcmp (SystemMsg,Sn.KeyCode);//比较序列号与密匙生成的新序列号是否相同
  if(nReturnStatus!=0){
    return -1;
    }
  
  //计算序列号
  nValue=0;
  nLength=strlen(Sn.UserName);
  for(i=0;i<nLength;i++){
    nValue+=Sn.UserName[i];
    };//取和
  nLength=strlen(Sn.CompanyName);
  for(i=0;i<nLength;i++){
    nValue+=Sn.CompanyName[i];
    };//取和
  strcpy(BaseKey,Sn.KeyCode);//初始序列号
  nValue=3-nValue%3;//取除数因子
  for(i=0;i<11;i++){//生成序列号
    BaseKey[i]+=BaseKey[i]%nValue;
    };
  nReturnStatus = strcmp (BaseKey, Sn.Number);//比较序列号与密匙生成的新序列号是否相同
  if(nReturnStatus==0){
    return 0;
    }
  return -1;
}
//显示系统初始化信息
void ShowSysiniMessage(char *string)
{
 // SetCtrlVal (nSplashPanelHandle, SPLASH_TEXTMSG_SYSINIMSG, string);
  return;
}

//显示系统初始化子信息
void ShowSysiniSubMessage(char *substr)
{
  SetCtrlVal (nSplashPanelHandle, SPLASH_TEXTMSG_SUBSYSINIMSG, substr);
  return;
}
/*----------------------------------------------------------------------------*/
/* 源程序代码结束                                                             */
/*----------------------------------------------------------------------------*/
