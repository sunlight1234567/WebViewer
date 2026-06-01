
// WEBDlg.cpp: 实现文件
//

#include "pch.h"
#include "framework.h"
#include "WEB.h"
#include "WEBDlg.h"
#include "afxdialogex.h"
#include <WebView2.h>
#include <wrl.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 用于应用程序“关于”菜单项的 CAboutDlg 对话框

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 支持

// 实现
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CAboutDlg::OnBnClickedOk)
END_MESSAGE_MAP()


// CWEBDlg 对话框



CWEBDlg::CWEBDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_WEB_DIALOG, pParent)
	, m_strUrl(_T(""))
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CWEBDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_URL, m_strUrl);
}

BEGIN_MESSAGE_MAP(CWEBDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDOK, &CWEBDlg::OnBnClickedOk)
	ON_EN_CHANGE(IDC_EDIT_URL, &CWEBDlg::OnEnChangeEditUrl)
	ON_BN_CLICKED(IDC_BTN_GO, &CWEBDlg::OnBnClickedBtnGo)
	ON_BN_CLICKED(IDC_BTN_BACK, &CWEBDlg::OnBnClickedBtnBack)
	ON_BN_CLICKED(IDC_BTN_FORWARD, &CWEBDlg::OnBnClickedBtnForward)
	ON_BN_CLICKED(IDC_BTN_REFRESH, &CWEBDlg::OnBnClickedBtnRefresh)
	ON_BN_CLICKED(IDC_BTN_HOME, &CWEBDlg::OnBnClickedBtnHome)
	ON_BN_CLICKED(IDC_BTN_BOOKMARK, &CWEBDlg::OnBnClickedBtnBookmark)
	ON_CBN_SELCHANGE(IDC_COMBO_BOOKMARKS, &CWEBDlg::OnSelChangeComboBookmarks)
END_MESSAGE_MAP()


// CWEBDlg 消息处理程序

BOOL CWEBDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 将“关于...”菜单项添加到系统菜单中。

	// IDM_ABOUTBOX 必须在系统命令范围内。
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 设置此对话框的图标。  当应用程序主窗口不是对话框时，框架将自动
	//  执行此操作
	SetIcon(m_hIcon, TRUE);			// 设置大图标
	SetIcon(m_hIcon, FALSE);		// 设置小图标

	// 初始化书签
	TCHAR szPath[MAX_PATH];
	GetModuleFileName(nullptr, szPath, MAX_PATH);
	PathRemoveFileSpec(szPath);
	m_bookmarkFilePath.Format(_T("%s\\bookmarks.txt"), szPath);
	LoadBookmarks();
	m_comboBookmarks.Attach(GetDlgItem(IDC_COMBO_BOOKMARKS)->GetSafeHwnd());
	RefreshBookmarkList();

	InitializeWebView2();

	return TRUE;  // 除非将焦点设置到控件，否则返回 TRUE
}

void CWEBDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 如果向对话框添加最小化按钮，则需要下面的代码
//  来绘制该图标。  对于使用文档/视图模型的 MFC 应用程序，
//  这将由框架自动完成。

void CWEBDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 用于绘制的设备上下文

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 使图标在工作区矩形中居中
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 绘制图标
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

//当用户拖动最小化窗口时系统调用此函数取得光标
//显示。
HCURSOR CWEBDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

BOOL CWEBDlg::PreTranslateMessage(MSG* pMsg)
{
	// 捕获地址栏的 Enter 键
	if (pMsg->message == WM_KEYDOWN && pMsg->wParam == VK_RETURN)
	{
		CWnd* pFocusWnd = GetFocus();
		if (pFocusWnd && pFocusWnd->GetDlgCtrlID() == IDC_EDIT_URL)
		{
			OnBnClickedBtnGo();
			return TRUE;
		}
	}

	return CDialogEx::PreTranslateMessage(pMsg);
}


void CWEBDlg::OnBnClickedOk()
{
	// 保存书签
	SaveBookmarks();
	CDialogEx::OnOK();
}

void CAboutDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
	CDialogEx::OnOK();
}


void CWEBDlg::OnEnChangeEditUrl()
{
	// TODO:  如果该控件是 RICHEDIT 控件，它将不
	// 发送此通知，除非重写 CDialogEx::OnInitDialog()
	// 函数并调用 CRichEditCtrl().SetEventMask()，
	// 同时将 ENM_CHANGE 标志“或”运算到掩码中。

	// TODO:  在此添加控件通知处理程序代码
}

void CWEBDlg::InitializeWebView2()
{
	CWnd* pPlaceholder = GetDlgItem(IDC_EXPLORER1);
	if (!pPlaceholder)
	{
		return;
	}

	CRect rc;
	pPlaceholder->GetWindowRect(&rc);
	ScreenToClient(&rc);
	pPlaceholder->ShowWindow(SW_HIDE);

	CreateCoreWebView2EnvironmentWithOptions(
		nullptr,
		nullptr,
		nullptr,
		Microsoft::WRL::Callback<ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler>(
			[this, rc](HRESULT hr, ICoreWebView2Environment* env) -> HRESULT
			{
				if (FAILED(hr) || env == nullptr)
				{
					return E_FAIL;
				}

				return env->CreateCoreWebView2Controller(
					this->GetSafeHwnd(),
					Microsoft::WRL::Callback<ICoreWebView2CreateCoreWebView2ControllerCompletedHandler>(
						[this, rc](HRESULT hr2, ICoreWebView2Controller* controller) -> HRESULT
						{
							if (FAILED(hr2) || controller == nullptr)
							{
								return E_FAIL;
							}

							m_webViewController = controller;
							m_webViewController->get_CoreWebView2(&m_webView);

							m_webView->add_NavigationCompleted(
								Microsoft::WRL::Callback<ICoreWebView2NavigationCompletedEventHandler>(
									[this](ICoreWebView2* sender, ICoreWebView2NavigationCompletedEventArgs* args) -> HRESULT
									{
										UpdateAddressBar();
										return S_OK;
									}).Get(),
								&m_navigationCompletedToken);

							m_webView->add_NewWindowRequested(
								Microsoft::WRL::Callback<ICoreWebView2NewWindowRequestedEventHandler>(
									[this](ICoreWebView2* sender, ICoreWebView2NewWindowRequestedEventArgs* args) -> HRESULT
									{
										if (args == nullptr || m_webView == nullptr)
										{
											return E_FAIL;
										}

										LPWSTR uri = nullptr;
										if (SUCCEEDED(args->get_Uri(&uri)) && uri != nullptr)
										{
											m_webView->Navigate(uri);
											CoTaskMemFree(uri);
										}

										args->put_Handled(TRUE);
										return S_OK;
									}).Get(),
								nullptr);

							RECT bounds{ rc.left, rc.top, rc.right, rc.bottom };
							m_webViewController->put_Bounds(bounds);

							m_webViewReady = true;
							m_webView->Navigate(L"https://www.bing.com");
							return S_OK;
						}).Get());
			}).Get());
}

void CWEBDlg::ResizeWebView2()
{
	if (!m_webViewController)
	{
		return;
	}

	CWnd* pPlaceholder = GetDlgItem(IDC_EXPLORER1);
	if (!pPlaceholder)
	{
		return;
	}

	CRect rc;
	pPlaceholder->GetWindowRect(&rc);
	ScreenToClient(&rc);

	RECT bounds{ rc.left, rc.top, rc.right, rc.bottom };
	m_webViewController->put_Bounds(bounds);
}

void CWEBDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	ResizeWebView2();
}

void CWEBDlg::OnBnClickedBtnGo()
{
	UpdateData(TRUE);

	if (m_strUrl.IsEmpty() || !m_webView)
	{
		return;
	}

	if (m_strUrl.Find(_T("http://")) != 0 && m_strUrl.Find(_T("https://")) != 0)
	{
		m_strUrl = _T("https://") + m_strUrl;
		UpdateData(FALSE);
	}

	m_webView->Navigate((LPCWSTR)m_strUrl);
}

void CWEBDlg::OnBnClickedBtnBack()
{
	if (!m_webView)
	{
		return;
	}

	m_webView->GoBack();
}

void CWEBDlg::OnBnClickedBtnForward()
{
	if (!m_webView)
	{
		return;
	}

	m_webView->GoForward();
}

void CWEBDlg::OnBnClickedBtnRefresh()
{
	if (!m_webView)
	{
		return;
	}

	m_webView->Reload();
}

void CWEBDlg::OnBnClickedBtnHome()
{
	if (!m_webView)
	{
		return;
	}

	m_webView->Navigate(L"https://www.bing.com");
	m_strUrl = _T("https://www.bing.com");
	UpdateData(FALSE);
}

void CWEBDlg::UpdateAddressBar()
{
	if (!m_webView)
	{
		return;
	}

	LPWSTR uri = nullptr;
	if (SUCCEEDED(m_webView->get_Source(&uri)) && uri != nullptr)
	{
		m_strUrl = uri;
		UpdateData(FALSE);
		CoTaskMemFree(uri);
	}
}

void CWEBDlg::LoadBookmarks()
{
	m_bookmarks.clear();

	FILE* pFile = nullptr;
	errno_t err = _tfopen_s(&pFile, m_bookmarkFilePath, _T("r, ccs=UTF-8"));
	if (err != 0 || pFile == nullptr)
	{
		return;
	}

	TCHAR szLine[2048] = { 0 };
	while (_fgetts(szLine, _countof(szLine), pFile) != nullptr)
	{
		CString strLine = szLine;
		strLine.Trim();
		if (strLine.IsEmpty())
		{
			continue;
		}

		int nTabPos = strLine.Find(_T('\t'));
		if (nTabPos > 0)
		{
			Bookmark bm;
			bm.title = strLine.Left(nTabPos);
			bm.url = strLine.Mid(nTabPos + 1);
			bm.url.Trim();
			m_bookmarks.push_back(bm);
		}
	}

	fclose(pFile);
}

void CWEBDlg::SaveBookmarks()
{
	FILE* pFile = nullptr;
	errno_t err = _tfopen_s(&pFile, m_bookmarkFilePath, _T("w, ccs=UTF-8"));
	if (err != 0 || pFile == nullptr)
	{
		return;
	}

	for (const auto& bm : m_bookmarks)
	{
		_ftprintf_s(pFile, _T("%s\t%s\n"), (LPCTSTR)bm.title, (LPCTSTR)bm.url);
	}

	fclose(pFile);
}

void CWEBDlg::RefreshBookmarkList()
{
	if (!m_comboBookmarks.GetSafeHwnd())
	{
		return;
	}

	m_comboBookmarks.ResetContent();
	for (const auto& bm : m_bookmarks)
	{
		m_comboBookmarks.AddString(bm.title);
	}
}

void CWEBDlg::OnBnClickedBtnBookmark()
{
	UpdateData(TRUE);

	if (m_strUrl.IsEmpty())
	{
		AfxMessageBox(_T("当前没有打开的页面，无法收藏！"));
		return;
	}

	CString strTitle = m_strUrl;
	LPWSTR pTitle = nullptr;
	if (SUCCEEDED(m_webView->get_DocumentTitle(&pTitle)) && pTitle != nullptr)
	{
		strTitle = pTitle;
		CoTaskMemFree(pTitle);
	}

	// 检查是否已收藏
	for (const auto& bm : m_bookmarks)
	{
		if (bm.url == m_strUrl)
		{
			AfxMessageBox(_T("此页面已收藏！"));
			return;
		}
	}

	Bookmark newBm;
	newBm.title = strTitle;
	newBm.url = m_strUrl;
	m_bookmarks.push_back(newBm);
	SaveBookmarks();
	RefreshBookmarkList();
	AfxMessageBox(_T("收藏成功！"));
}

void CWEBDlg::OnSelChangeComboBookmarks()
{
	int nSel = m_comboBookmarks.GetCurSel();
	if (nSel < 0 || nSel >= (int)m_bookmarks.size())
	{
		return;
	}

	m_strUrl = m_bookmarks[nSel].url;
	UpdateData(FALSE);
	OnBnClickedBtnGo();
}
