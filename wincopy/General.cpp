#include <afxwin.h>
#include "General.h"

CString FillInFiles(CString oSource, BOOL recurseDirs)
{
	CString nSource = "";
	CString pSource = "";
	WIN32_FIND_DATA *FindFileData = new WIN32_FIND_DATA;

	// Search for the first matching file
	LPTSTR lpstrOne = oSource.GetBuffer(0);

	HANDLE hFind = FindFirstFile(lpstrOne, FindFileData);

	// Make sure we found a matching file
	if (hFind == INVALID_HANDLE_VALUE)
		return nSource;

	// Get the path name, if any
	int i = oSource.ReverseFind('\\');
	if (i != -1)
		pSource = oSource.Left(i+1);
	else
		pSource = "";
	

	BOOL addItem = FALSE;

	do
	{
		addItem = FALSE;

		// If the item found is not a directory then store it
		if (!(FindFileData->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
			addItem = TRUE;

		// If the item found is a directory and Shell.d is TRUE then store it
		//  if it is not the '.' or '..' directories
		if ((FindFileData->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && recurseDirs)
		{
			TCHAR ch = FindFileData->cFileName[0];

			if ( ch != '.' && ch != '\0')
				addItem = TRUE;
		}

		if (addItem)
		{
			CString tSource = "";

			TCHAR ch;
			int i = -1;

			// Copy the file name to temporary storage
			do 
			{
				i++;
				ch = FindFileData->cFileName[i];
				tSource = tSource + ch;
			} while (ch != '\0' && i < MAX_PATH);

			// Add the new name to our list of name(s)
			nSource = nSource + pSource + tSource;
		}

	// Search for more matches
	} while (FindNextFile(hFind, FindFileData));
	
	// Close the FindFile handle
	FindClose(hFind);
	oSource.ReleaseBuffer();
	
	delete FindFileData;
    lpstrOne = NULL;

	// Make sure the return value is Double NULL terminated
	return nSource + '\0' + '\0';
}