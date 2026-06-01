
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


void CWEBDlg::OnBnClickedOk()
{
	// TODO: 在此添加控件通知处理程序代码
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
