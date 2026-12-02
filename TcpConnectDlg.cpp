#include "TcpConnectDlg.h"
#include <wx/valnum.h>
#include <wx/valtext.h>
#include <wx/valgen.h>
#include <wx/artprov.h>
#include <wx/tokenzr.h>

CTcpConnectDlg::CTcpConnectDlg(wxWindow* parent)
    : wxDialog(parent, wxID_ANY, wxT("TCP/IP Connect"),
               wxDefaultPosition, wxDefaultSize,
               wxDEFAULT_DIALOG_STYLE)
    , m_strIPAddress(wxEmptyString)
    , m_nPort(0)
    , m_bAutoConnect(false)
{
    // --- Icon + instructions -------------------------------------------
    // The MFC dialog showed IDR_MAINFRAME here. Swap this bitmap for your
    // application icon if you want it to match.
    wxStaticBitmap* icon = new wxStaticBitmap(this, wxID_ANY,
            wxArtProvider::GetBitmap(wxART_INFORMATION, wxART_MESSAGE_BOX));

    wxStaticText* msg = new wxStaticText(this, wxID_ANY,
            wxT("Enter the TCP/IP address of the MM1200"));
    msg->Wrap(FromDIP(260));

    wxBoxSizer* head = new wxBoxSizer(wxHORIZONTAL);
    head->Add(icon, 0, wxALIGN_TOP | wxRIGHT, FromDIP(12));
    head->Add(msg, 1, wxALIGN_CENTER_VERTICAL);

    // --- IP address / port ----------------------------------------------
    // wx has no native IP-address control, so this is a text box limited to
    // digits and dots; the octets are range-checked in Validate().
    m_ctlIPAddress = new wxTextCtrl(this, wxID_ANY, wxEmptyString,
                            wxDefaultPosition, FromDIP(wxSize(120, -1)));
    wxTextValidator ipVal(wxFILTER_INCLUDE_CHAR_LIST, &m_strIPAddress);
    ipVal.SetCharIncludes(wxT("0123456789."));
    m_ctlIPAddress->SetValidator(ipVal);
    m_ctlIPAddress->SetMaxLength(15);

    m_ctlPort = new wxTextCtrl(this, wxID_ANY, wxEmptyString,
                            wxDefaultPosition, FromDIP(wxSize(60, -1)),
                            wxTE_RIGHT);
    wxIntegerValidator<int> portVal(&m_nPort);
    portVal.SetRange(1, 65535);
    m_ctlPort->SetValidator(portVal);

    wxFlexGridSizer* grid = new wxFlexGridSizer(2, FromDIP(8), FromDIP(10));
    grid->Add(new wxStaticText(this, wxID_ANY, wxT("IP Address:")),
              0, wxALIGN_CENTER_VERTICAL);
    grid->Add(m_ctlIPAddress, 0, wxALIGN_CENTER_VERTICAL);
    grid->Add(new wxStaticText(this, wxID_ANY, wxT("Port Number:")),
              0, wxALIGN_CENTER_VERTICAL);
    grid->Add(m_ctlPort, 0, wxALIGN_CENTER_VERTICAL);

    wxCheckBox* chkAuto = new wxCheckBox(this, wxID_ANY,
                            wxT("Auto connect on application startup"));
    chkAuto->SetValidator(wxGenericValidator(&m_bAutoConnect));

    wxBoxSizer* left = new wxBoxSizer(wxVERTICAL);
    left->Add(grid, 0, wxBOTTOM, FromDIP(12));
    left->Add(chkAuto, 0);

    // --- Buttons ----------------------------------------------------------
    wxButton* okBtn = new wxButton(this, wxID_OK, wxT("OK"));
    okBtn->SetDefault();

    wxBoxSizer* btns = new wxBoxSizer(wxVERTICAL);
    btns->Add(okBtn, 0, wxEXPAND | wxBOTTOM, FromDIP(4));
    btns->Add(new wxButton(this, wxID_CANCEL, wxT("Cancel")), 0, wxEXPAND);

    wxBoxSizer* body = new wxBoxSizer(wxHORIZONTAL);
    body->Add(left, 1, wxRIGHT, FromDIP(24));
    body->Add(btns, 0, wxALIGN_TOP);

    wxBoxSizer* top = new wxBoxSizer(wxVERTICAL);
    top->Add(head, 0, wxEXPAND | wxALL, FromDIP(14));
    top->Add(body, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(14));

    SetSizerAndFit(top);
    CentreOnParent();

    m_ctlIPAddress->SetFocus();
}

bool CTcpConnectDlg::Validate()
{
    // Port range and character filter first (validators)
    if (!wxDialog::Validate())
        return false;

    // Then require a well-formed dotted-quad IPv4 address
    wxString ip = m_ctlIPAddress->GetValue();
    ip.Trim(true).Trim(false);

    bool ok = false;
    wxArrayString parts = wxSplit(ip, wxT('.'), 0);
    if (parts.GetCount() == 4)
    {
        ok = true;
        for (size_t i = 0; i < 4; i++)
        {
            unsigned long v;
            if (parts[i].IsEmpty() || !parts[i].ToULong(&v) || v > 255)
            {
                ok = false;
                break;
            }
        }
    }

    if (!ok)
    {
        wxMessageBox(wxT("Please enter a valid IP address (four numbers from ")
                     wxT("0 to 255 separated by periods)."),
                     wxT("TCP/IP Connect"), wxOK | wxICON_WARNING, this);
        m_ctlIPAddress->SetFocus();
        m_ctlIPAddress->SelectAll();
        return false;
    }

    return true;
}
