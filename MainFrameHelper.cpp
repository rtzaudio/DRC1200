#include "DRC1200.h"

///////////////////////////////////////////////////////////////////////////////
//helper functions

enum wxbuildinfoformat {
    short_f, long_f
};

wxString wxbuildinfo(wxbuildinfoformat format)
{
    wxString wxbuild(wxVERSION_STRING);

    if (format == long_f)
    {
#if defined(__WXMSW__)
        wxbuild << _T("-Windows");
#elif defined(__WXMAC__)
        wxbuild << _T("-Mac");
#elif defined(__UNIX__)
        wxbuild << _T("-Linux");
#endif
#if wxUSE_UNICODE
        wxbuild << _T("-Unicode build");
#else
        wxbuild << _T("-ANSI build");
#endif // wxUSE_UNICODE
    }

    return wxbuild;
}

///////////////////////////////////////////////////////////////////////////////
// Helpers

bool MainFrame::IsTrackControllerReady(void)
{
	if (IsConnected())
	{
		if (IS_DCS_FOUND())
			return true;
	}

	return false;
}

bool MainFrame::IsAnyTracksArmed(void)
{
	size_t i;

	for (i=0; i < GET_MAX_TRACKS(); i++)
	{
		if (m_state.trackState[i] & STC_T_READY)
			return true;
	}

	return false;
}

///////////////////////////////////////////////////////////////////////////////
// Update transport buttons, but only those that have changed state

void MainFrame::UpdateTransportButtonStates(bool repaint)
{
    TransportButtonContainer* panel = m_panelLeft->m_panelBottom;

    if (!IsConnected())
    {
        panel->m_btnRec->SetForegroundColour(wxGetApp().m_colorBtnGrey);
        panel->m_btnRec->SetBackgroundColour(wxGetApp().m_colorBtnDark);

        panel->m_btnPlay->SetForegroundColour(wxGetApp().m_colorBtnGrey);
        panel->m_btnPlay->SetBackgroundColour(wxGetApp().m_colorBtnDark);

        panel->m_btnRew->SetForegroundColour(wxGetApp().m_colorBtnGrey);
        panel->m_btnRew->SetBackgroundColour(wxGetApp().m_colorBtnDark);

        panel->m_btnFwd->SetForegroundColour(wxGetApp().m_colorBtnGrey);
        panel->m_btnFwd->SetBackgroundColour(wxGetApp().m_colorBtnDark);

        panel->m_btnStop->SetForegroundColour(wxGetApp().m_colorBtnGrey);
        panel->m_btnStop->SetBackgroundColour(wxGetApp().m_colorBtnDark);

        panel->m_btnLift->SetForegroundColour(wxGetApp().m_colorBtnGrey);
        panel->m_btnLift->SetBackgroundColour(wxGetApp().m_colorBtnDark);

        return;
    }

    if ((m_state_prev.transportMode != m_state.transportMode) || repaint)
    {
        /////////////////////////////////////////////////////
        // Set RECORD Button Color

        if (((m_state.transportMode & STC_M_RECORD) != (m_state_prev.transportMode & STC_M_RECORD)) || repaint)
        {
            if (m_state.transportMode & STC_M_RECORD)
            {
                panel->m_btnRec->SetBackgroundColour(wxGetApp().m_colorBtnRecActive);
            }
            else
            {
                if (m_bRecord)
                {
                    panel->m_btnRec->SetBackgroundColour(wxGetApp().m_colorBtnRecReady);
                }
                else
                {
                    panel->m_btnRec->SetBackgroundColour(wxGetApp().m_colorBtnFace);
                }
            }

            panel->m_btnRec->SetForegroundColour(wxGetApp().m_colorBtnText);
        }

        /////////////////////////////////////////////////////
        // Set LIFTERS Button Color

        if (((m_state.transportMode & STC_M_LIFTERS) != (m_state_prev.transportMode & STC_M_LIFTERS)) || repaint)
        {
            if (m_state.transportMode & STC_M_LIFTERS)
            {
                panel->m_btnLift->SetBackgroundColour(wxGetApp().m_colorBtnActive);
            }
            else
            {
                panel->m_btnLift->SetBackgroundColour(wxGetApp().m_colorBtnFace);
            }

            panel->m_btnLift->SetForegroundColour(wxGetApp().m_colorBtnText);
        }
    }

    // Set Transport Button Colors

    if ((m_state_prev.ledMaskTransport != m_state.ledMaskTransport) || repaint)
    {
        UpdateTransportButtonDelta(panel->m_btnPlay, STC_L_PLAY, repaint);
        UpdateTransportButtonDelta(panel->m_btnRew, STC_L_REW, repaint);
        UpdateTransportButtonDelta(panel->m_btnFwd, STC_L_FWD, repaint);
        UpdateTransportButtonDelta(panel->m_btnStop, STC_L_STOP, repaint);
    }

    // Check the standby monitor checkbox in the frame window, another user may
    // have put the machine into standby monitor mode as well.

    if ((m_state_prev.monitorFlags != m_state.monitorFlags) || repaint)
    {
        bool standby = (bool)m_state.monitorFlags;

        wxGetApp().m_panelOption->m_checkStandbyMon->SetValue(standby);
    }
}

// Update a transport button, but only if it's changed state

void MainFrame::UpdateTransportButtonDelta(TransportButton* button, uint32_t mask, bool repaint)
{
    if (((m_state.ledMaskTransport & mask) != (m_state_prev.ledMaskTransport & mask)) || repaint)
    {
        if (m_state.ledMaskTransport & mask)
        {
            button->SetBackgroundColour(wxGetApp().m_colorBtnActive);
        }
        else
        {
            button->SetBackgroundColour(wxGetApp().m_colorBtnFace);
        }

        button->SetForegroundColour(wxGetApp().m_colorBtnText);
    }
}

///////////////////////////////////////////////////////////////////////////////
//

void MainFrame::ResetLocateButtonStates()
{
    m_state_prev.ledMaskButton = 0;
}

void MainFrame::UpdateLocateButtonStates(bool repaint)
{
    wxColor color;

    RightContainer* panel = m_panelRight;

    if ((m_state_prev.ledMaskButton != m_state.ledMaskButton) || repaint)
    {
        // Cue Point Buttons
        UpdateCueButtonDelta(panel->m_btnDigit0, STC_L_LOC0, 0, repaint);
        UpdateCueButtonDelta(panel->m_btnDigit1, STC_L_LOC1, 1, repaint);
        UpdateCueButtonDelta(panel->m_btnDigit2, STC_L_LOC2, 2, repaint);
        UpdateCueButtonDelta(panel->m_btnDigit3, STC_L_LOC3, 3, repaint);
        UpdateCueButtonDelta(panel->m_btnDigit4, STC_L_LOC4, 4, repaint);
        UpdateCueButtonDelta(panel->m_btnDigit5, STC_L_LOC5, 5, repaint);
        UpdateCueButtonDelta(panel->m_btnDigit6, STC_L_LOC6, 6, repaint);
        UpdateCueButtonDelta(panel->m_btnDigit7, STC_L_LOC7, 7, repaint);
        UpdateCueButtonDelta(panel->m_btnDigit8, STC_L_LOC8, 8, repaint);
        UpdateCueButtonDelta(panel->m_btnDigit9, STC_L_LOC9, 9, repaint);
        // Locate Mode Buttons
        UpdateLocateButtonDelta(panel->m_btnCueMode, STC_L_CUE, repaint);
        UpdateLocateButtonDelta(panel->m_btnStoreMode, STC_L_STORE, repaint);
        // Auto Punch Buttons
        UpdateLocateButtonDelta(panel->m_btnAutoPunch, STC_L_AUTO_LOOP, repaint);
        UpdateLocateButtonDelta(panel->m_btnPunchIn, STC_L_PUNCH_IN, repaint);
        UpdateLocateButtonDelta(panel->m_btnPunchOut, STC_L_PUNCH_OUT, repaint);
        // Auto Loop Buttons
        UpdateLocateButtonDelta(panel->m_btnAutoLoop, STC_L_AUTO_LOOP, repaint);
        UpdateLocateButtonDelta(panel->m_btnMarkIn, STC_L_MARK_IN, repaint);
        UpdateLocateButtonDelta(panel->m_btnMarkOut, STC_L_MARK_OUT, repaint);
    }

    if ((m_state_prev.transportMode != m_state.transportMode) || repaint)
    {
        // Auto Punch Buttons
/*
        if (state.transportMode & STC_M_PUNCH) {
            panel->m_btnAutoPunch->SetBackgroundColour(m_colorON);
        } else {
            panel->m_btnAutoPunch->SetBackgroundColour(m_colorOFF);
        }
*/
        // For CANCEL button we need to check if the transport is
        // searching or looping before drawing solid background.

        if (!IsConnected())
        {
            panel->m_btnCancel->SetForegroundColour(wxGetApp().m_colorBtnGrey);
            panel->m_btnCancel->SetBackgroundColour(wxGetApp().m_colorBtnDark);
        }
        else
        {
            color = wxGetApp().m_colorBtnFace;

            if ((m_state.transportMode & STC_M_SEARCH) | (m_state.transportMode & STC_M_LOOP))
            {
                if (IsTransportSearching() || IsTransportLooping())
                {
                    color = wxGetApp().m_colorBtnActive;
                }
            }

            panel->m_btnCancel->SetBackgroundColour(color);
        }
    }

    if (!IsConnected())
    {
        panel->m_btnZeroReturn->SetForegroundColour(wxGetApp().m_colorBtnGrey);
        panel->m_btnZeroReturn->SetBackgroundColour(wxGetApp().m_colorBtnDark);
    }
    else
    {
        panel->m_btnZeroReturn->SetForegroundColour(wxGetApp().m_colorBtnText);
        panel->m_btnZeroReturn->SetBackgroundColour(wxGetApp().m_colorBtnFace);
    }
}

// Update a locator button, but only if it's changed state

void MainFrame::UpdateLocateButtonDelta(LocatorButton* button, uint32_t mask, bool repaint)
{
    if (!IsConnected())
    {
        button->SetForegroundColour(wxGetApp().m_colorBtnGrey);
        button->SetBackgroundColour(wxGetApp().m_colorBtnDark);
    }
    else
    {

        if (((m_state.ledMaskButton & mask) != (m_state_prev.ledMaskButton & mask)) || repaint)
        {
            button->SetForegroundColour(wxGetApp().m_colorBtnText);

            if (m_state.ledMaskButton & mask)
                button->SetBackgroundColour(wxGetApp().m_colorBtnActive);
            else
                button->SetBackgroundColour(wxGetApp().m_colorBtnFace);
        }
    }
}


void MainFrame::UpdateCueButtonDelta(LocatorButton* button, uint32_t mask, int cueIndex, bool repaint)
{
    if (!IsConnected())
    {
        button->SetForegroundColour(wxGetApp().m_colorBtnGrey);
        button->SetBackgroundColour(wxGetApp().m_colorBtnDark);
    }
    else
    {
        if (((m_state.ledMaskButton & mask) != (m_state_prev.ledMaskButton & mask)) ||
            ((m_state.cueState[cueIndex] & STC_CF_ACTIVE)) != ((m_state_prev.cueState[cueIndex] & STC_CF_ACTIVE)) || repaint)
        {
            // If cue point button is active, draw it in active color
            if (m_state.cueState[cueIndex] & STC_CF_ACTIVE)
                button->SetForegroundColour(wxGetApp().m_colorBtnTextActive);
            else
                button->SetForegroundColour(wxGetApp().m_colorBtnTextDim);

            if (m_state.ledMaskButton & mask)
                button->SetBackgroundColour(wxGetApp().m_colorBtnActive);
            else
                button->SetBackgroundColour(wxGetApp().m_colorBtnFace);
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//

void MainFrame::UpdateTimePanel(void)
{
	if (wxGetApp().m_panelTime)
		wxGetApp().m_panelTime->Refresh(false);
}

///////////////////////////////////////////////////////////////////////////////
//

void MainFrame::UpdateVelocityPanel(void)
{
	if (wxGetApp().m_panelVelocity)
		wxGetApp().m_panelVelocity->Refresh(false);
}

///////////////////////////////////////////////////////////////////////////////
//

void MainFrame::UpdateStatusBar(void)
{
    wxString str;
    wxIPV4address addr;

    // Display IP address connection state
	if (!m_sockCommand.IsConnected())
	{
        SetStatusText(wxT(""), 1);
        SetStatusText(wxT("(offline)"), 2);
        SetStatusText(wxT(""), 3);
    }
	else
	{
        // Display the current host name
		m_sockState->GetPeer(addr);
        SetStatusText(addr.Hostname(), 1);
        SetStatusText(m_strHostname, 2);

        str.Printf(_("%d-Track"), (int)wxGetApp().m_trackCount);
        SetStatusText(str, 3);
    }
}

///////////////////////////////////////////////////////////////////////////////
// Return the current transport mode as a string

void MainFrame::GetModeText(STC_STATE_MSG& msg, wxString& str)
{
	uint16_t mode = (msg.transportMode & STC_MODE_MASK);

	if (msg.transportMode & STC_M_SEARCH)
	{
		str = wxT("SEARCH");
		return;
	}
	else if (msg.transportMode & STC_M_LOOP)
	{
		str = wxT("LOOP");
		return;
	}

	switch (mode)
	{
	case STC_MODE_HALT:
		str = wxT("TAPE OUT");
		break;

	case STC_MODE_THREAD:
		str = wxT("THREAD");
		break;

	case STC_MODE_STOP:
		str = wxT("STOP");
		break;

	case STC_MODE_PLAY:
		str = (msg.transportMode & STC_M_RECORD) ? wxT("REC") : wxT("PLAY");
		break;

	case STC_MODE_FWD:
		str = wxT("FWD");
		if (msg.transportMode & STC_M_LIBWIND)
			str += wxT("(LIB)");
		break;

	case STC_MODE_REW:
		str = wxT("REW");
		if (msg.transportMode & STC_M_LIBWIND)
			str += wxT("(LIB)");
		break;

	default:
		str = wxT("???");
		break;
	}
}

// =========================================================================
// Convert absolute encoder position to tape time units.

#define INV_ROLLER_TICKS_PER_REV    (1.0f / ROLLER_TICKS_PER_REV_F)

void MainFrame::PositionToTapeTime(int tapePosition, float tapeSpeed, TAPETIME* tapeTime)
{
	/* Get the current encoder position */
	//float position = fabsf((float)tapePosition);
	float position = (float)tapePosition;

	/* Calculate the number of revolutions from the position */
	//float revolutions = position / ROLLER_TICKS_PER_REV_F;
	float revolutions = position * INV_ROLLER_TICKS_PER_REV;

	/* Calculate the distance in inches based on the number of revolutions */
	float distance = revolutions * ROLLER_CIRCUMFERENCE_F;

	/* Get the current speed setting */
	float invspeed = (1.0f / tapeSpeed);

	/* Finally, calculate the time in seconds from the distance */
	float seconds = distance * invspeed;

	/* Convert the total seconds value into binary H:MM:SS:T values */
	SecondsToTapeTime(seconds, tapeTime);
}

// =========================================================================
// Convert tape time to absolute encoder position units.

void MainFrame::TapeTimeToPosition(TAPETIME* tapeTime, float tapeSpeed, int* tapePosition)
{
	float time;

	/* Convert tape to total seconds */
	TapeTimeToSeconds(tapeTime, &time);

	/* Calculate the distance in inches */
	float distance = tapeSpeed * time;

	float position = (distance / ROLLER_CIRCUMFERENCE_F) * ROLLER_TICKS_PER_REV_F;

	*tapePosition = (int)position;
}

// =========================================================================
// This function takes a 32-bit time value in total seconds and
// calculates the hours, minutes and seconds members.

#define SECS_DAY    (24L * 60L * 60L)

void MainFrame::SecondsToTapeTime(float time, TAPETIME* p)
{
	float ftime = fabsf(time);

	uint32_t dayclock = (uint32_t)ftime % SECS_DAY;

	float intpart;
	float fractpart = modff(ftime, &intpart);

	p->hour = (uint8_t)(dayclock / 3600);
	p->mins = (uint8_t)((dayclock % 3600) / 60);
	p->secs = (uint8_t)(dayclock % 60);
	p->tens = (uint8_t)(fractpart * 10.0f);
	p->frame = (uint8_t)(fractpart * 30.0f);
	p->flags = (time < 0.0f) ? 0 : F_TAPETIME_PLUS;
}

void MainFrame::TapeTimeToSeconds(TAPETIME* p, float* time)
{
	float secs;

	secs = (float)(p->hour * 3600);
	secs += (float)(p->mins % 3600) * 60.0f;
	secs += (float)(p->secs % 60);
	secs += (float)(p->tens % 10) * 0.10f;
	//secs += (float)(p->frame % 30) * (1.0f/30.0f);

	*time = secs + 0.1f;
}

// End-Of-File
