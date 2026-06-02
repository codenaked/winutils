#include "WinCopy.h"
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
	Shell.d = FALSE;
	Shell.h = FALSE;
	Shell.m = FALSE;
	Shell.n = FALSE;
	Shell.r = FALSE;
	Shell.s = FALSE;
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
		cWnd.Create(NULL,"WinCopy",0,CRect(0,0,25,25));

		Shell.Source = FillInFiles(Shell.Source, Shell.d);
		Shell.Target = Shell.Target + '\0';

		if (Shell.Source != "")
		{
			shFileOp.hwnd = cWnd.m_hWnd;
			shFileOp.wFunc = FO_COPY;
			shFileOp.pFrom = Shell.Source;
			shFileOp.pTo   = Shell.Target;
		
			// Now to do the Flags
			shFileOp.fFlags = SetFlags();
	
			// This does the rest
			SHFileOperation(&shFileOp);
		}
	}
	else
		AfxMessageBox("Usage : wincopy <source> <target> [switches]\n\nFor more help use the \'/h\' switch",MB_OK|MB_ICONINFORMATION,0);

	return FALSE;
}

///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////

FILEOP_FLAGS SetFlags()
{
		FILEOP_FLAGS fFlags = 0;

		// Do not recurse the directories by default
		if (!Shell.d)
			fFlags |= FOF_FILESONLY;
		
		// Do not confirm the creation of a sub-dir;
//		if (Shell.m)
//			fFlags |= !(FOF_NOCONFIRMMKDIR);
		
		// Answer yes to all for any and all questions
		if (Shell.n)
			fFlags |= FOF_NOCONFIRMATION;
		
		// Rename file on a collision
		if (Shell.r)
			fFlags |= FOF_RENAMEONCOLLISION;
		
		// Silent copy (no dialog)
		if (Shell.s)
			fFlags |= FOF_SILENT;
		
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
		if (strchr( lpszParam, 'd') || strchr( lpszParam, 'D'))
			Shell.d = TRUE;
		if (strchr( lpszParam, 'h') || strchr( lpszParam, 'H'))
			Shell.h = TRUE;
		if (strchr( lpszParam, 'm') || strchr( lpszParam, 'M'))
			Shell.m = TRUE;
		if (strchr( lpszParam, 'n') || strchr( lpszParam, 'N'))
			Shell.n = TRUE;
		if (strchr( lpszParam, 'r') || strchr( lpszParam, 'R'))
			Shell.r = TRUE;
		if (strchr( lpszParam, 's') || strchr( lpszParam, 'S'))
			Shell.s = TRUE;
		if (strchr( lpszParam, 'u') || strchr( lpszParam, 'U'))
			Shell.u = TRUE;
	}
}
