
// WEBDlg.h: 头文件
//

#pragma once

#include <wrl.h>
#include <WebView2.h>
#include <vector>

// 书签结构体
struct Bookmark
{
	CString title;
	CString url;
};

// CWEBDlg 对话框
class CWEBDlg : public CDialogEx
{
// 构造
public:
	CWEBDlg(CWnd* pParent = nullptr);	// 标准构造函数

// 对话框数据
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_WEB_DIALOG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV 支持

// 实现
protected:
	HICON m_hIcon;
	Microsoft::WRL::ComPtr<ICoreWebView2Controller> m_webViewController;
	Microsoft::WRL::ComPtr<ICoreWebView2> m_webView;
	EventRegistrationToken m_navigationCompletedToken = {};

	// 书签相关成员
	std::vector<Bookmark> m_bookmarks;
	CString m_bookmarkFilePath;
	CComboBox m_comboBookmarks;

	void InitializeWebView2();
	void ResizeWebView2();
	void UpdateAddressBar();
	void LoadBookmarks();
	void SaveBookmarks();
	void RefreshBookmarkList();

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnEnChangeEditUrl();
	afx_msg void OnBnClickedBtnGo();
	afx_msg void OnBnClickedBtnBack();
	afx_msg void OnBnClickedBtnForward();
	afx_msg void OnBnClickedBtnRefresh();
	afx_msg void OnBnClickedBtnHome();
	afx_msg void OnBnClickedBtnBookmark();
	afx_msg void OnSelChangeComboBookmarks();
	CString m_strUrl;
	bool m_webViewReady = false;
};
