/**************************************************************************/
/* LabWindows/CVI User Interface Resource (UIR) Include File              */
/* Copyright (c) National Instruments 2006. All Rights Reserved.          */
/*                                                                        */
/* WARNING: Do not add to, delete from, or otherwise modify the contents  */
/*          of this include file.                                         */
/**************************************************************************/

#include <userint.h>

#ifdef __cplusplus
    extern "C" {
#endif

     /* Panels and Controls: */

#define  REGISTER                        1
#define  REGISTER_TEXTBOX_KEYCODE        2
#define  REGISTER_TEXTBOX_USERNAME       3
#define  REGISTER_TEXTBOX_COMPANYNAME    4
#define  REGISTER_TEXTBOX_NUMBER         5
#define  REGISTER_CB_OK                  6       /* callback function: RegisterPanelCBOkCallback */
#define  REGISTER_CB_CANCEL              7       /* callback function: RegisterPanelCBCancelCallback */
#define  REGISTER_TEXTBOX                8

#define  SPLASH                          2       /* callback function: SplashPanelCallback */
#define  SPLASH_STEPS                    2
#define  SPLASH_CANVAS_COPYRIGHT         3       /* callback function: SplashPanelSelectCopyrightMsgCallback */
#define  SPLASH_TEXTMSG_SYSINIMSGHELP    4
#define  SPLASH_TEXTMSG_SYSINIMSG        5
#define  SPLASH_TEXTMSG_SUBSYSINIMSG     6
#define  SPLASH_TEXTMSG_PERCENT          7
#define  SPLASH_TEXTMSG_SN               8
#define  SPLASH_TEXTMSG_REGHINT          9
#define  SPLASH_TEXTMSG_REGISTER         10
#define  SPLASH_TIMER_REGISTER           11      /* callback function: SplashPanelTimerCallback */
#define  SPLASH_PICTURE                  12
#define  SPLASH_TIMER_COPYRIGHT          13      /* callback function: SplashPanelCopyrightMessageTimer */
#define  SPLASH_TEXTMSG_SNTITLE          14
#define  SPLASH_TEXTMSG_VERSION          15


     /* Menu Bars, Menus, and Menu Items: */

          /* (no menu bars in the resource file) */


     /* Callback Prototypes: */ 

int  CVICALLBACK RegisterPanelCBCancelCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK RegisterPanelCBOkCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SplashPanelCallback(int panel, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SplashPanelCopyrightMessageTimer(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SplashPanelSelectCopyrightMsgCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SplashPanelTimerCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
