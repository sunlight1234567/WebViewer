
// WEBDlg.h: 头文件
//

#pragma once

#include <wrl.h>
#include <WebView2.h>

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
	void InitializeWebView2();
	void ResizeWebView2();

	// 生成的消息映射函数
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnEnChangeEditUrl();
	afx_msg void OnBnClickedBtnGo();
	CString m_strUrl;
	bool m_webViewReady = false;
};
