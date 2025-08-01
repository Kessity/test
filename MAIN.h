/**************************************************************************/
/* LabWindows/CVI User Interface Resource (UIR) Include File              */
/*                                                                        */
/* WARNING: Do not add to, delete from, or otherwise modify the contents  */
/*          of this include file.                                         */
/**************************************************************************/

#include <userint.h>

#ifdef __cplusplus
    extern "C" {
#endif

     /* Panels and Controls: */

#define  EDITUSER                         1
#define  EDITUSER_STRING_NAME             2       /* control type: string, callback function: (none) */
#define  EDITUSER_STRING_PASSWORD         3       /* control type: string, callback function: (none) */
#define  EDITUSER_RING_TYPE               4       /* control type: ring, callback function: (none) */
#define  EDITUSER_CB_OK                   5       /* control type: command, callback function: EditUserPanelOKCBCallback */
#define  EDITUSER_CB_CANCEL               6       /* control type: command, callback function: EditUserPanelCancelCBCallback */
#define  EDITUSER_DECORATION              7       /* control type: deco, callback function: (none) */

#define  ITEMINFO                         2
#define  ITEMINFO_STRING_NAME             2       /* control type: string, callback function: (none) */
#define  ITEMINFO_STRING_SYSMAKEFILE      3       /* control type: string, callback function: (none) */
#define  ITEMINFO_STRING_SEQEDITFILE      4       /* control type: string, callback function: (none) */
#define  ITEMINFO_STRING_SYSCALFILE       5       /* control type: string, callback function: (none) */
#define  ITEMINFO_STRING_AUTOCHECKFILE    6       /* control type: string, callback function: (none) */
#define  ITEMINFO_STRING_DATAANAFILE      7       /* control type: string, callback function: (none) */
#define  ITEMINFO_CB_SYSMAKEFILE          8       /* control type: command, callback function: ItemInfoPanelSysmakeFileCBCallback */
#define  ITEMINFO_CB_SEQEDITFILE          9       /* control type: command, callback function: ItemInfoPanelSeqeditFileCBCallback */
#define  ITEMINFO_CB_SYSCALFILE           10      /* control type: command, callback function: ItemInfoPanelSyscalFileCBCallback */
#define  ITEMINFO_CB_AUTOCHECKFILE        11      /* control type: command, callback function: ItemInfoPanelAutocheckFileCBCallback */
#define  ITEMINFO_CB_DATAANAFILE          12      /* control type: command, callback function: ItemInfoPanelDataanaFileCBCallback */
#define  ITEMINFO_LED_SYSMAKE             13      /* control type: LED, callback function: ItemInfoPanelSysmakeFileLEDCallback */
#define  ITEMINFO_LED_SEQEDIT             14      /* control type: LED, callback function: ItemInfoPanelSeqeditFileLEDCallback */
#define  ITEMINFO_LED_SYSCAL              15      /* control type: LED, callback function: ItemInfoPanelSyscalFileLEDCallback */
#define  ITEMINFO_LED_AUTOCHECK           16      /* control type: LED, callback function: ItemInfoPanelAutocheckFileLEDCallback */
#define  ITEMINFO_LED_DATAANA             17      /* control type: LED, callback function: ItemInfoPanelDataanaFileLEDCallback */
#define  ITEMINFO_CB_OK                   18      /* control type: command, callback function: ItemInfoPanelOKCBCallback */
#define  ITEMINFO_CB_CANCEL               19      /* control type: command, callback function: ItemInfoPanelCancelCBCallback */
#define  ITEMINFO_DECORATION              20      /* control type: deco, callback function: (none) */

#define  LOGIN                            3
#define  LOGIN_STRING_USERNAME            2       /* control type: string, callback function: (none) */
#define  LOGIN_STRING_PASSWORD            3       /* control type: string, callback function: (none) */
#define  LOGIN_COMMANDBUTTON_OK           4       /* control type: command, callback function: LoginPanelOkCBCallback */
#define  LOGIN_COMMANDBUTTON_CANCEL       5       /* control type: command, callback function: LoginPanelCancelCBCallback */
#define  LOGIN_DECORATION                 6       /* control type: deco, callback function: (none) */

#define  M_USERS                          4
#define  M_USERS_EDIT                     2       /* control type: command, callback function: MUsersPanelEditCBCallback */
#define  M_USERS_APPEND                   3       /* control type: command, callback function: MUsersPanelAppendCBCallback */
#define  M_USERS_INSERT                   4       /* control type: command, callback function: MUsersPanelInsertCBCallback */
#define  M_USERS_DELETE                   5       /* control type: command, callback function: MUsersPanelDeleteCBCallback */
#define  M_USERS_UP                       6       /* control type: command, callback function: MUsersPanelUpCBCallback */
#define  M_USERS_DOWN                     7       /* control type: command, callback function: MUsersPanelDownCBCallback */
#define  M_USERS_CLEAR                    8       /* control type: command, callback function: MUsersPanelClearCBCallback */
#define  M_USERS_LISTBOX_LIST             9       /* control type: listBox, callback function: MUsersPanelListCallback */
#define  M_USERS_CB_OK                    10      /* control type: command, callback function: MUsersPanelOKCBCallback */
#define  M_USERS_CB_CANCEL                11      /* control type: command, callback function: MUsersPanelCancelCBCallback */
#define  M_USERS_NUMERIC_TOTAL            12      /* control type: numeric, callback function: (none) */
#define  M_USERS_NUMERIC_CURRENT          13      /* control type: numeric, callback function: (none) */
#define  M_USERS_DECORATION               14      /* control type: deco, callback function: (none) */

#define  MAINPANEL                        5       /* callback function: MainPanelCallback */
#define  MAINPANEL_CB_SYSMAKE             2       /* control type: command, callback function: CommandButtonSysMakeCallback */
#define  MAINPANEL_CB_SEQEDIT             3       /* control type: command, callback function: CommandButtonSequenceEditCallback */
#define  MAINPANEL_CB_SYSCAL              4       /* control type: command, callback function: CommandButtonSystemCalibrationCallback */
#define  MAINPANEL_CB_AUTOCHECK           5       /* control type: command, callback function: CommandButtonAutoCheckCallback */
#define  MAINPANEL_CB_DATAANA             6       /* control type: command, callback function: CommandButtonDataAnalyzeCallback */
#define  MAINPANEL_CB_MUSERS              7       /* control type: command, callback function: CommandButtonMUsersgCallback */
#define  MAINPANEL_CB_SELFTEST            8       /* control type: command, callback function: CommandButtonSelftestCallback */
#define  MAINPANEL_CB_OPTIONS             9       /* control type: command, callback function: CommandButtonOptionsCallback */
#define  MAINPANEL_CB_DEMO                10      /* control type: pictButton, callback function: CommandButtonDemoCallback */
#define  MAINPANEL_CB_OPERATOR            11      /* control type: command, callback function: CommandButtonOperatorCallback */
#define  MAINPANEL_CB_ONLINEHELP          12      /* control type: command, callback function: CommandButtonOnlineHelpCallback */
#define  MAINPANEL_CB_QUIT                13      /* control type: pictButton, callback function: CommandButtonQuitSystemCallback */
#define  MAINPANEL_TEXTMSG_MOUSEMOVETIP   14      /* control type: textMsg, callback function: (none) */
#define  MAINPANEL_ROCKET                 15      /* control type: pictRing, callback function: (none) */
#define  MAINPANEL_PLANE                  16      /* control type: pictRing, callback function: (none) */
#define  MAINPANEL_EXPLODE                17      /* control type: pictRing, callback function: (none) */
#define  MAINPANEL_CB_REGISTER            18      /* control type: pictButton, callback function: CommandButtonRegisterCallback */
#define  MAINPANEL_TIMER_ROCKET           19      /* control type: timer, callback function: TimerRocketCallback */
#define  MAINPANEL_TIMER_MOUSEMOVE        20      /* control type: timer, callback function: TimerMouseMoveCallback */
#define  MAINPANEL_TEXTMSG_TITLE          21      /* control type: textMsg, callback function: MainPanelTextmsgTitleCallback */
#define  MAINPANEL_PICTURE                22      /* control type: picture, callback function: (none) */

#define  MANAGE                           6
#define  MANAGE_EDIT                      2       /* control type: command, callback function: ManagePanelEditCBCallback */
#define  MANAGE_APPEND                    3       /* control type: command, callback function: ManagePanelAppendCBCallback */
#define  MANAGE_INSERT                    4       /* control type: command, callback function: ManagePanelInsertCBCallback */
#define  MANAGE_DELETE                    5       /* control type: command, callback function: ManagePanelDeleteCBCallback */
#define  MANAGE_UP                        6       /* control type: command, callback function: ManagePanelUpCBCallback */
#define  MANAGE_DOWN                      7       /* control type: command, callback function: ManagePanelDownCBCallback */
#define  MANAGE_CLEAR                     8       /* control type: command, callback function: ManagePanelClearCBCallback */
#define  MANAGE_LISTBOX_LIST              9       /* control type: listBox, callback function: ManagePanelListCallback */
#define  MANAGE_CB_OK                     10      /* control type: command, callback function: ManagePanelOKCBCallback */
#define  MANAGE_CB_CANCEL                 11      /* control type: command, callback function: ManagePanelCancelCBCallback */
#define  MANAGE_NUMERIC_TOTAL             12      /* control type: numeric, callback function: (none) */
#define  MANAGE_NUMERIC_CURRENT           13      /* control type: numeric, callback function: (none) */
#define  MANAGE_DECORATION                14      /* control type: deco, callback function: (none) */

#define  OPTIONS                          7
#define  OPTIONS_RING_CHECKSTART          2       /* control type: radioButton, callback function: (none) */
#define  OPTIONS_CHECKBOX_BIT             3       /* control type: radioButton, callback function: (none) */
#define  OPTIONS_CHECKBOX_SHUTDOWN        4       /* control type: radioButton, callback function: (none) */
#define  OPTIONS_CB_SYSCHECK              5       /* control type: command, callback function: OptionsPanelSysCheckCBCallback */
#define  OPTIONS_CB_REGISTER              6       /* control type: command, callback function: OptionsPanelRegisterCBCallback */
#define  OPTIONS_CB_DATASOURCES           7       /* control type: command, callback function: OptionsPanelDatabsesCBCallback */
#define  OPTIONS_CB_SUBSYSTITLES          8       /* control type: command, callback function: OptionsPanelSubSysTitlesCBCallback */
#define  OPTIONS_CB_OK                    9       /* control type: command, callback function: OptionsPanelOKCBCallback */
#define  OPTIONS_CB_CANCEL                10      /* control type: command, callback function: OptionsPanelCancelCBCallback */
#define  OPTIONS_DECORATION               11      /* control type: deco, callback function: (none) */
#define  OPTIONS_RING_CHECKSTART1         12      /* control type: ring, callback function: (none) */

#define  SYSCHECK                         8       /* callback function: SysCheckPanelCallback */
#define  SYSCHECK_TABLE_MAKE              2       /* control type: table, callback function: (none) */
#define  SYSCHECK_CB_PRINT                3       /* control type: command, callback function: SysCheckPanelPrintCBCallback */
#define  SYSCHECK_CB_CHECK                4       /* control type: command, callback function: SysCheckPanelCheckCBCallback */
#define  SYSCHECK_CB_QUIT                 5       /* control type: command, callback function: SysCheckPanelQuitCBCallback */

#define  TIMESEQ                          9
#define  TIMESEQ_CB_BEGIN                 2       /* control type: command, callback function: TimeSeqPanelBeginServicesCBCallback */
#define  TIMESEQ_CB_STOP                  3       /* control type: command, callback function: TimeSeqPanelStopServicesCBCallback */
#define  TIMESEQ_CB_OPTIONS               4       /* control type: command, callback function: TimeSeqPanelOptionsCBCallback */
#define  TIMESEQ_CB_CLOSE                 5       /* control type: command, callback function: TimeSeqPanelCBCloseCallback */
#define  TIMESEQ_TREE_TIMESEQ             6       /* control type: tree, callback function: (none) */
#define  TIMESEQ_TEXTBOX_HISTORY          7       /* control type: textBox, callback function: TimeSeqPanelTextboxHistoryCallback */
#define  TIMESEQ_CB_PREV                  8       /* control type: command, callback function: TimeSeqPanelCBPrevCallback */
#define  TIMESEQ_DECORATION               9       /* control type: deco, callback function: (none) */
#define  TIMESEQ_CB_TEST                  10      /* control type: textButton, callback function: TimeSeqPanelTestCBCallback */
#define  TIMESEQ_TIMER                    11      /* control type: timer, callback function: TimeSeqPanelTimerCallback */

#define  TIMESEQOPT                       10
#define  TIMESEQOPT_BS_SHUTDOWNCONFIRM    2       /* control type: binary, callback function: (none) */
#define  TIMESEQOPT_BS_DISPMSG            3       /* control type: binary, callback function: (none) */
#define  TIMESEQOPT_CB_OK                 4       /* control type: command, callback function: OptionPanelCBOKCallback */
#define  TIMESEQOPT_CB_CANCEL             5       /* control type: command, callback function: OptionPanelCBCancelCallback */
#define  TIMESEQOPT_STRING_SERVERHOSTIP   6       /* control type: string, callback function: (none) */
#define  TIMESEQOPT_STRING_LOCALHOSTIP    7       /* control type: string, callback function: (none) */
#define  TIMESEQOPT_DECORATION            8       /* control type: deco, callback function: (none) */
#define  TIMESEQOPT_NUMERIC_SERVERPORTNUM 9       /* control type: numeric, callback function: (none) */
#define  TIMESEQOPT_NUMERIC_DELAY         10      /* control type: numeric, callback function: (none) */
#define  TIMESEQOPT_RING_CHECKSTART       11      /* control type: ring, callback function: (none) */
#define  TIMESEQOPT_NUMERIC_LOCALPORTNUM  12      /* control type: numeric, callback function: (none) */

#define  WIZARD0                          11
#define  WIZARD0_CB_NEXT                  2       /* control type: command, callback function: Wizard0PanelCBNextCallback */
#define  WIZARD0_CB_CANCEL                3       /* control type: command, callback function: Wizard0PanelCBCanelCallback */
#define  WIZARD0_CB_SYSCHECK              4       /* control type: command, callback function: Wizard0PanelCBSysCheckCallback */
#define  WIZARD0_DECORATION               5       /* control type: deco, callback function: (none) */
#define  WIZARD0_TEXTMSG                  6       /* control type: textMsg, callback function: (none) */
#define  WIZARD0_PICTURE_2                7       /* control type: picture, callback function: (none) */

#define  WIZARD1                          12
#define  WIZARD1_CB_NEXT                  2       /* control type: command, callback function: Wizard1PanelCBNextCallback */
#define  WIZARD1_CB_CANCEL                3       /* control type: command, callback function: Wizard1PanelCBCanelCallback */
#define  WIZARD1_STRING_SEQFILENAME       4       /* control type: string, callback function: (none) */
#define  WIZARD1_RING_UUTS                5       /* control type: ring, callback function: Wizard1PanelRingUUTSCallback */
#define  WIZARD1_CB_PREV                  6       /* control type: command, callback function: Wizard1PanelCBPrevCallback */
#define  WIZARD1_DECORATION               7       /* control type: deco, callback function: (none) */
#define  WIZARD1_CB_DIAG                  8       /* control type: command, callback function: Wizard1PanelCBDiagCallback */
#define  WIZARD1_TEXTMSG_TIPS             9       /* control type: textMsg, callback function: (none) */

#define  WIZARD2                          13
#define  WIZARD2_CB_NEXT                  2       /* control type: command, callback function: Wizard2PanelCBNextCallback */
#define  WIZARD2_CB_CLOSE                 3       /* control type: command, callback function: Wizard2PanelCBCloseCallback */
#define  WIZARD2_STRING_UUT_NAME          4       /* control type: string, callback function: (none) */
#define  WIZARD2_STRING_USER              5       /* control type: string, callback function: (none) */
#define  WIZARD2_STRING_MEASDATE          6       /* control type: string, callback function: (none) */
#define  WIZARD2_STRING_ARMYNAME          7       /* control type: string, callback function: Wizard2PanelStringArmyNameCallback */
#define  WIZARD2_STRING_PLANENUM          8       /* control type: string, callback function: Wizard2PanelStringPlaneNumCallback */
#define  WIZARD2_STRING_UUT_SN            9       /* control type: string, callback function: Wizard2PanelStringUUTSerialNumCallback */
#define  WIZARD2_STRING_SHIDU             10      /* control type: string, callback function: Wizard2PanelStringHumidityCallback */
#define  WIZARD2_STRING_WENDU             11      /* control type: string, callback function: Wizard2PanelStringTemperatureCallback */
#define  WIZARD2_STRING_PLACE             12      /* control type: string, callback function: Wizard2PanelStringPlaceCallback */
#define  WIZARD2_CB_PREV                  13      /* control type: command, callback function: Wizard2PanelCBPrevCallback */
#define  WIZARD2_DECORATION               14      /* control type: deco, callback function: (none) */

#define  WIZARDUUT                        14
#define  WIZARDUUT_CB_OK                  2       /* control type: command, callback function: WizardUUTPanelOKCBCallback */
#define  WIZARDUUT_CB_CANCEL              3       /* control type: command, callback function: WizardUUTPanelCancelCBCallback */
#define  WIZARDUUT_STRING_SEQFILENAME     4       /* control type: string, callback function: (none) */
#define  WIZARDUUT_RING_UUTS              5       /* control type: ring, callback function: WizardUUTPanelRingUUTSCallback */
#define  WIZARDUUT_DECORATION             6       /* control type: deco, callback function: (none) */
#define  WIZARDUUT_PICTURE                7       /* control type: picture, callback function: (none) */
#define  WIZARDUUT_PICTURE_UUT            8       /* control type: picture, callback function: (none) */
#define  WIZARDUUT_OPENSEQDBUTTON         9       /* control type: command, callback function: WizardUUTPanelOpenElseSeqCallback */
#define  WIZARDUUT_ATSCODE                10      /* control type: string, callback function: (none) */


     /* Control Arrays: */

          /* (no control arrays in the resource file) */


     /* Menu Bars, Menus, and Menu Items: */

#define  MAINMENU                         1
#define  MAINMENU_SYSMANAGE               2
#define  MAINMENU_SYSMANAGE_M_RESOURCES   3       /* callback function: MainMenuItemManageResourcesCallback */
#define  MAINMENU_SYSMANAGE_M_OPTIONS     4       /* callback function: MainMenuItemManageOptionsCallback */
#define  MAINMENU_SYSMANAGE_M_USERS       5       /* callback function: MainMenuItemManageUsersCallback */
#define  MAINMENU_SYSMANAGE_QUIT          6       /* callback function: MainMenuItemQuitallback */
#define  MAINMENU_TESTTASKS               7
#define  MAINMENU_TESTTASKS_SEQEDIT       8       /* callback function: MainMenuItemSeqeditCallback */
#define  MAINMENU_TESTTASKS_AUTOCHECK     9       /* callback function: MainMenuItemAutoCheckCallback */
#define  MAINMENU_TESTTASKS_OPERATOR      10      /* callback function: MainMenuItemOperatorCallback */
#define  MAINMENU_SELFTEST                11
#define  MAINMENU_SELFTEST_BIT            12      /* callback function: MainMenuItemBitCallback */
#define  MAINMENU_SYSCAL                  13
#define  MAINMENU_SYSCAL_SYSJIAO          14      /* callback function: MainMenuItemSysCalCallback */
#define  MAINMENU_DATAMANAGE              15
#define  MAINMENU_DATAMANAGE_DATAANA      16      /* callback function: MainMenuItemDatamanageCallback */
#define  MAINMENU_SFT                     17
#define  MAINMENU_SFT_SWITCH              18      /* callback function: SftMenuCallback */
#define  MAINMENU_SFT_SOURCE              19      /* callback function: SftMenuCallback */
#define  MAINMENU_SFT_POWERMETER          20      /* callback function: SftMenuCallback */
#define  MAINMENU_SFT_PPY                 21      /* callback function: SftMenuCallback */
#define  MAINMENU_SFT_ANA                 22      /* callback function: SftMenuCallback */
#define  MAINMENU_SFT_DC                  23      /* callback function: SftMenuCallback */
#define  MAINMENU_SFT_BWY                 24      /* callback function: SftMenuCallback */
#define  MAINMENU_SFT_PLJ                 25      /* callback function: SftMenuCallback */
#define  MAINMENU_HELP                    26
#define  MAINMENU_HELP_HELP               27      /* callback function: MainMenuItemHelpCallback */
#define  MAINMENU_HELP_ABOUT              28      /* callback function: MainMenuItemAboutCallback */

#define  POPUPHIS                         2
#define  POPUPHIS_ACTIONS                 2
#define  POPUPHIS_ACTIONS_SAVEAS          3       /* callback function: TextboxHistorySaveasCallback */
#define  POPUPHIS_ACTIONS_CLEAR           4       /* callback function: TextboxHistoryClearCallback */
#define  POPUPHIS_ACTIONS_SEPARATOR       5
#define  POPUPHIS_ACTIONS_SHOWONOFF       6       /* callback function: TextboxHistoryShowOnoffCallback */


     /* Callback Prototypes: */

int  CVICALLBACK CommandButtonAutoCheckCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonDataAnalyzeCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonDemoCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonMUsersgCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonOnlineHelpCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonOperatorCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonOptionsCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonQuitSystemCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonRegisterCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonSelftestCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonSequenceEditCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonSysMakeCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK CommandButtonSystemCalibrationCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK EditUserPanelCancelCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK EditUserPanelOKCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelAutocheckFileCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelAutocheckFileLEDCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelCancelCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelDataanaFileCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelDataanaFileLEDCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelOKCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelSeqeditFileCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelSeqeditFileLEDCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelSyscalFileCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelSyscalFileLEDCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelSysmakeFileCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ItemInfoPanelSysmakeFileLEDCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK LoginPanelCancelCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK LoginPanelOkCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
void CVICALLBACK MainMenuItemAboutCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MainMenuItemAutoCheckCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MainMenuItemBitCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MainMenuItemDatamanageCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MainMenuItemHelpCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MainMenuItemManageOptionsCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MainMenuItemManageResourcesCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MainMenuItemManageUsersCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MainMenuItemOperatorCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MainMenuItemQuitallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MainMenuItemSeqeditCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK MainMenuItemSysCalCallback(int menubar, int menuItem, void *callbackData, int panel);
int  CVICALLBACK MainPanelCallback(int panel, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MainPanelTextmsgTitleCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ManagePanelAppendCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ManagePanelCancelCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ManagePanelClearCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ManagePanelDeleteCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ManagePanelDownCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ManagePanelEditCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ManagePanelInsertCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ManagePanelListCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ManagePanelOKCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK ManagePanelUpCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MUsersPanelAppendCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MUsersPanelCancelCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MUsersPanelClearCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MUsersPanelDeleteCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MUsersPanelDownCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MUsersPanelEditCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MUsersPanelInsertCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MUsersPanelListCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MUsersPanelOKCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK MUsersPanelUpCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OptionPanelCBCancelCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OptionPanelCBOKCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OptionsPanelCancelCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OptionsPanelDatabsesCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OptionsPanelOKCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OptionsPanelRegisterCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OptionsPanelSubSysTitlesCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK OptionsPanelSysCheckCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
void CVICALLBACK SftMenuCallback(int menubar, int menuItem, void *callbackData, int panel);
int  CVICALLBACK SysCheckPanelCallback(int panel, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SysCheckPanelCheckCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SysCheckPanelPrintCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK SysCheckPanelQuitCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
void CVICALLBACK TextboxHistoryClearCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK TextboxHistorySaveasCallback(int menubar, int menuItem, void *callbackData, int panel);
void CVICALLBACK TextboxHistoryShowOnoffCallback(int menubar, int menuItem, void *callbackData, int panel);
int  CVICALLBACK TimerMouseMoveCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimerRocketCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimeSeqPanelBeginServicesCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimeSeqPanelCBCloseCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimeSeqPanelCBPrevCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimeSeqPanelOptionsCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimeSeqPanelStopServicesCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimeSeqPanelTestCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimeSeqPanelTextboxHistoryCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK TimeSeqPanelTimerCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard0PanelCBCanelCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard0PanelCBNextCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard0PanelCBSysCheckCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard1PanelCBCanelCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard1PanelCBDiagCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard1PanelCBNextCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard1PanelCBPrevCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard1PanelRingUUTSCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard2PanelCBCloseCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard2PanelCBNextCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard2PanelCBPrevCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard2PanelStringArmyNameCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard2PanelStringHumidityCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard2PanelStringPlaceCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard2PanelStringPlaneNumCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard2PanelStringTemperatureCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK Wizard2PanelStringUUTSerialNumCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK WizardUUTPanelCancelCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK WizardUUTPanelOKCBCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK WizardUUTPanelOpenElseSeqCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);
int  CVICALLBACK WizardUUTPanelRingUUTSCallback(int panel, int control, int event, void *callbackData, int eventData1, int eventData2);


#ifdef __cplusplus
    }
#endif
