#ifndef TCPCONNECTDLG_H
#define TCPCONNECTDLG_H

#include <wx/wx.h>

// TCP/IP connect dialog (IDD_TCP_CONNECT)
class CTcpConnectDlg : public wxDialog
{
public:
    CTcpConnectDlg(wxWindow* parent);

    virtual bool Validate() wxOVERRIDE;

    // Dialog data. Set these before ShowModal(), read them back on wxID_OK.
    wxString m_strIPAddress;     // dotted-quad, e.g. "192.168.1.50"
    int      m_nPort;
    bool     m_bAutoConnect;

private:
    wxTextCtrl* m_ctlIPAddress;
    wxTextCtrl* m_ctlPort;
};

#endif // TCPCONNECTDLG_H
