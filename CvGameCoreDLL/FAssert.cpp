#error clean copy: a part was taken out here



































































































































































bool FAssertDlg( const char* szExpr, const char* szMsg, const char* szFile, unsigned int line,
	/* <advc.006f> */ const char* szFunction, /* </advc006f> */ bool& bIgnoreAlways )
{
	g_AssertInfo.szExpression = szExpr;
	g_AssertInfo.szMessage = szMsg;
	g_AssertInfo.szFileName = szFile;
	g_AssertInfo.szFunctionName = szFunction; // advc.006f
	g_AssertInfo.line = line;

	DWORD dwResult = DisplayAssertDialog();

	switch( dwResult )
	{
	case ASSERT_DLG_DEBUG:
		return true;

	case ASSERT_DLG_IGNORE:
		return false;

	case ASSERT_DLG_IGNOREALWAYS:
		bIgnoreAlways = true;
		return false;
	// <advc.006l>
	case ASSERT_DLG_STOP:
		GC.getGame().setAIAutoPlay(0);
		return false; // </advc.006l>

	case ASSERT_DLG_EXIT:
		exit(0);
		break;
	/*	<advc.wine> DisplayAssertDialog goes through DialogBoxIndirect (WinUser.h).
		I had assumed that Wine won't display that - but it does, so nvm.  */
	/*default:	
		printf("FAssertDlg: {%s} %s in %s, %s, line %d",
				szExpr, szMsg, szFile, szFunction, line);*/ // </advc.wine>
	}

	return true;
}

#endif // FASSERT_ENABLE && WIN32
