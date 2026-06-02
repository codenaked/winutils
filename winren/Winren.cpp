#include "WinRen.h"
#include "General.h"

TGWinApp myApp;
SHELLSTRUCT Shell;

BOOL TGWinApp::InitInstance()
{
	SHFILEOPSTRUCT shFileOp;

	// Initilize some things
	Shell.Source = "";
	Shell.Target = "";
	Shell.a = FALSE;
	Shell.h = FALSE;
	Shell.r = FALSE;
	Shell.u = FALSE;

	// Parse the command line
	TGCommandLineInfo cmdInfo;
	ParseCommandLine(cmdInfo);

    if (Shell.a)
	{
		TGAboutDialog tgAbout;
		tgAbout.DoModal();
	}
	else if (Shell.h)
	{
		if ((long) ShellExecute(NULL,NULL,"winutils.hlp",NULL,NULL,0) == ERROR_FILE_NOT_FOUND)
			AfxMessageBox("Cannot find WinUtils.hlp",MB_OK|MB_ICONSTOP,0);

  	}
	else if ((Shell.Source != "") && (Shell.Target != ""))
	{
		//Create a window to hold the dialog
		CFrameWnd cWnd;
		cWnd.Create(NULL,"WinRen",0,CRect(0,0,25,25));

		if ((Shell.Source.Find('*') == -1) && (Shell.Source.Find('?') == -1))
			Shell.Source = FillInFiles(Shell.Source);
		else
			Shell.Source = "";

		Shell.Target = Shell.Target + '\0';

		if (Shell.Source != "")
		{
			shFileOp.hwnd = cWnd.m_hWnd;
			shFileOp.wFunc = FO_RENAME;
			shFileOp.pFrom = Shell.Source;
			shFileOp.pTo   = Shell.Target;
		
			// Now to do the Flags
			shFileOp.fFlags = SetFlags();
	
			// This does the rest
			SHFileOperation(&shFileOp);
		}
	}
	else
		AfxMessageBox("Usage : winren <source> <target> [switches]\n\nFor more help use the \'/h\' switch",MB_OK|MB_ICONINFORMATION,0);

	return FALSE;
}

///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////

FILEOP_FLAGS SetFlags()
{
		FILEOP_FLAGS fFlags = 0;
		
		// Rename file on a collision
		if (Shell.r)
			fFlags |= FOF_RENAMEONCOLLISION;
		
		// Allow Undo
		if (Shell.u)
			fFlags |= FOF_ALLOWUNDO;

	return fFlags;
}

///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////

void TGCommandLineInfo::ParseParam(LPCTSTR lpszParam,
								   BOOL bFlag,
								   BOOL bLast)
{
	if (!bFlag)
	{
		if (Shell.Source == "")
			Shell.Source = lpszParam;
		else
			Shell.Target = lpszParam;
	}
	else
	{
		if (strchr( lpszParam, 'a') || strchr( lpszParam, 'A'))
			Shell.a = TRUE;
		if (strchr( lpszParam, 'h') || strchr( lpszParam, 'H'))
			Shell.h = TRUE;
		if (strchr( lpszParam, 'r') || strchr( lpszParam, 'R'))
			Shell.r = TRUE;
		if (strchr( lpszParam, 'u') || strchr( lpszParam, 'U'))
			Shell.u = TRUE;
	}
}
