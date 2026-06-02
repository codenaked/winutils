// TGAboutDialog.cpp : implementation file
//

#include "TGAboutDialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// TGAboutDialog dialog


TGAboutDialog::TGAboutDialog(CWnd* pParent /*=NULL*/)
	: CDialog(TGAboutDialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(TGAboutDialog)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
}


void TGAboutDialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(TGAboutDialog)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(TGAboutDialog, CDialog)
	//{{AFX_MSG_MAP(TGAboutDialog)
		// NOTE: the ClassWizard will add message map macros here
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// TGAboutDialog message handlers
