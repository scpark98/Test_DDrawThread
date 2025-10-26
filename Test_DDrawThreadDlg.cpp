
// Test_DDrawThreadDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "Test_DDrawThread.h"
#include "Test_DDrawThreadDlg.h"
#include "afxdialogex.h"

#include <thread>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CTestDDrawThreadDlg 대화 상자



CTestDDrawThreadDlg::CTestDDrawThreadDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_TEST_DDRAWTHREAD_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CTestDDrawThreadDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CTestDDrawThreadDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDOK, &CTestDDrawThreadDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, &CTestDDrawThreadDlg::OnBnClickedCancel)
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()


// CTestDDrawThreadDlg 메시지 처리기

BOOL CTestDDrawThreadDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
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

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	CoInitializeEx(nullptr, COINIT_MULTITHREADED);
	//CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

	m_d2dc.init(m_hWnd);
	m_d2back.load(m_d2dc.get_WICFactory(), m_d2dc.get_d2dc(), IDB_BITMAP1, _T("JPG"));

	std::thread th(&CTestDDrawThreadDlg::thread_render, this);
	th.detach();

	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CTestDDrawThreadDlg::OnSysCommand(UINT nID, LPARAM lParam)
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

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CTestDDrawThreadDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CTestDDrawThreadDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CTestDDrawThreadDlg::OnBnClickedOk()
{
}

void CTestDDrawThreadDlg::OnBnClickedCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_run_thread_render)
	{
		m_run_thread_render = false;
		while (!m_is_thread_render_terminated)
			Wait(100);
	}

	//CoUninitialize();

	CDialogEx::OnCancel();
}

//#include <wrl/wrappers/corewrappers.h>

void CTestDDrawThreadDlg::thread_render()
{
	//Microsoft::WRL::Wrappers::RoInitializeWrapper initialize(RO_INIT_MULTITHREADED);
	CoInitializeEx(NULL, COINIT_MULTITHREADED); // 새로운 스레드 초기화

	ID2D1DeviceContext* d2dc = m_d2dc.get_d2dc();

	m_run_thread_render = true;
	m_is_thread_render_terminated = false;

	while (m_run_thread_render)
	{
		D2D1_SIZE_F dc_size = m_d2dc.get_size();

		d2dc->BeginDraw();
		d2dc->SetTransform(D2D1::Matrix3x2F::Identity());

		//black으로 칠한 후
		//d2dc->Clear(D2D1::ColorF(D2D1::ColorF::Red));

		m_d2back.draw(d2dc, eSCD2Image_DRAW_MODE::draw_mode_stretch);

		HRESULT hr = d2dc->EndDraw();

		if (SUCCEEDED(hr))
			hr = m_d2dc.get_swapchain()->Present(0, 0);

		std::this_thread::sleep_for(std::chrono::milliseconds(1));
	}

	m_is_thread_render_terminated = true;
	CoUninitialize();
	TRACE(_T("%s terminated.\n"), __function__);
}

void CTestDDrawThreadDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	m_d2back.on_resize(m_d2dc.get_d2dc(), m_d2dc.get_swapchain(), cx, cy);
}

void CTestDDrawThreadDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CoUninitialize();
}

BOOL CTestDDrawThreadDlg::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	return FALSE;
	return CDialogEx::OnEraseBkgnd(pDC);
}
