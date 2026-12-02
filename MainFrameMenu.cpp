#include "DRC1200.h"

///////////////////////////////////////////////////////////////////////////////
//

void MainFrame::CreateMenuBar(void)
{
	// Create CONNECT menu items

	m_menuConnect = new wxMenu;

	m_menuConnect->Append(ID_CONNECT_TCP,
		wxT("&TCP/IP"),
		wxT("Connect to server"));
	m_menuConnect->Append(ID_CONNECT_CLOSE,
		wxT("&Disconnect"),
		wxT("Disconnect from server"));
	m_menuConnect->AppendSeparator();
	m_menuConnect->Append(wxID_EXIT,
		wxT("E&xit"),
		wxT("Close and exit the program"));

	// Create TRACK menu items

	wxMenu* menuTrack = new wxMenu;
	wxMenu* menuRecord = new wxMenu;
	wxMenu* menuMonitor = new wxMenu;

	wxMenu* submenuInput = new wxMenu;
	wxMenu* submenuRepro = new wxMenu;
	wxMenu* submenuSync = new wxMenu;

	for (int i=0; i < STC_MAX_TRACKS; i++)
	{
		wxString strTrack;
		wxString strDesc;

		strTrack.Printf(wxT("Track %u"), i + 1);

		strDesc.Printf(wxT("Toggle track %u record enable state"), i + 1);
		menuRecord->AppendCheckItem(ID_RECORD_TRACK1+i, strTrack, strDesc);

		strDesc.Printf(wxT("Toggle track %u input mode state"), i + 1);
		submenuInput->AppendCheckItem(ID_INPUT_TRACK1 + i, strTrack, strDesc);

		strDesc.Printf(wxT("Toggle track %u repro mode state"), i + 1);
		submenuRepro->AppendCheckItem(ID_REPRO_TRACK1 + i, strTrack, strDesc);

		strDesc.Printf(wxT("Toggle track %u sync mode state"), i + 1);
		submenuSync->AppendCheckItem(ID_SYNC_TRACK1 + i, strTrack, strDesc);

		strDesc.Printf(wxT("Toggle track %u monitor mode state"), i + 1);
		menuMonitor->AppendCheckItem(ID_MONITOR_TRACK1 + i, strTrack, strDesc);
	}

	wxMenu* submenuSource = new wxMenu;

	submenuSource->Append(ID_SOURCE_INPUT, 
		wxT("Input"), submenuInput,
		wxT("Set a track to INPUT mode"));
	submenuSource->Append(ID_SOURCE_REPRO, 
		wxT("Repro"), submenuRepro,
		wxT("Set a track to REPRO mode"));
	submenuSource->Append(ID_SOURCE_SYNC, 
		wxT("Sync"), submenuSync,
		wxT("Set a track to SYNC mode"));

	menuTrack->Append(ID_TRACK_SOURCE_MODE,
		wxT("Mode"), submenuSource,
		wxT("Set the track source mode to input, repro or sync"));
	menuTrack->Append(ID_TRACK_RECORD_READY,
		wxT("Ready"), menuRecord,
		wxT("Toggle the track record enable state"));
	menuTrack->Append(ID_TRACK_MONITOR_MODE,
		wxT("Monitor"), menuMonitor,
		wxT("Set the track monitor mode to input or tape"));
	menuTrack->AppendSeparator();
	menuTrack->Append(ID_TRACK_ALLSAFE,
		wxT("All Safe\tF1"),
		wxT("Set all tracks to safe mode"));
	menuTrack->Append(ID_TRACK_ALLREADY,
		wxT("All Ready\tF2"),
		wxT("Set all tracks to ready mode"));
	menuTrack->AppendSeparator();
	menuTrack->Append(ID_TRACK_ALLINPUT,
		wxT("All Input\tF3"),
		wxT("Set all tracks to input mode"));
	menuTrack->Append(ID_TRACK_ALLREPRO,
		wxT("All Repro\tF4"),
		wxT("Set all tracks to reproduce mode"));
	menuTrack->Append(ID_TRACK_ALLSYNC,
		wxT("All Sync\tF5"),
		wxT("Set all tracks to sync mode"));
	menuTrack->AppendSeparator();
	menuTrack->Append(ID_TRACK_ALLMONITORON,
		wxT("All Monitor On\tF6"),
		wxT("Enable standby monitor on all tracks"));
	menuTrack->Append(ID_TRACK_ALLMONITOROFF,
		wxT("All Monitor Off\tF7"),
		wxT("Disable standby monitor on all tracks"));
	menuTrack->AppendSeparator();
	menuTrack->AppendCheckItem(ID_TRACK_STANDBYMONITOR,
		wxT("Standby Monitor\tF9"),
		wxT("Toggle global standby monitor mode on/off"));
	menuTrack->AppendSeparator();

	wxMenu* submenuConfig = new wxMenu;

	submenuConfig->Append(ID_CONFIGURATION_SAVE,
        wxT("Store Configuration"),
        wxT("Store track configuration to EPROM"));
	submenuConfig->Append(ID_CONFIGURATION_RECALL,
        wxT("Recall Configuration"),
        wxT("Recall track configuration from EPROM"));
	submenuConfig->Append(ID_CONFIGURATION_RESET,
        wxT("Reset to Defaults"),
        wxT("Reset all tracks to default configuration"));

	menuTrack->Append(ID_TRACK_CONFIGURATION, 
		wxT("Configuration"), submenuConfig,
		wxT("Reset, store or load track configuration to EPROM"));

	// Create TRANSPORT menu items

	wxMenu* menuTransport = new wxMenu;

	menuTransport->Append(ID_TRANSPORT_RECORD,
		wxT("Record &Enable\tAlt-E"),
		wxT("Arm record when play mode initiates"));
	menuTransport->AppendSeparator();
	menuTransport->Append(ID_TRANSPORT_PLAY,
		wxT("&Play\tAlt-P"),
		wxT("Set transport to play mode"));
	menuTransport->Append(ID_TRANSPORT_REWIND,
		wxT("&Rewind\tAlt-R"),
		wxT("Set transport to rewind shuttle mode"));
	menuTransport->Append(ID_TRANSPORT_FORWARD,
		wxT("&Forward\tAlt-F"),
		wxT("Set transport to forward shuttle mode"));
	menuTransport->Append(ID_TRANSPORT_STOP,
		wxT("&Stop\tAlt-S"),
		wxT("Set transport to stop mode"));
	menuTransport->AppendSeparator();
	menuTransport->Append(ID_TRANSPORT_PUNCH,
		wxT("&Punch\t*"),
		wxT("Toggle play+record with numeric * key"));
	menuTransport->Append(ID_TRANSPORT_TOGGLEPLAY,
		wxT("Toggle Play/Stop\tSpace"),
		wxT("Toggle transport between play and stop"));
	menuTransport->AppendSeparator();
	menuTransport->Append(ID_TRANSPORT_TAPELIFTER,
		wxT("&Tape Lifter\tAlt-L"),
		wxT("Toggle the tape lifters"));

	wxMenu* submenuSpeed = new wxMenu;

	submenuSpeed->AppendCheckItem(ID_TAPESPEED_HIGHSPEED,
        wxT("30 IPS"),
        wxT("Set transport to high speed"));
	submenuSpeed->AppendCheckItem(ID_TAPESPEED_LOWSPEED,
        wxT("15 IPS"),
        wxT("Set transport to low speed"));

	menuTransport->AppendSeparator();

    menuTransport->Append(ID_TRACK_CONFIGURATION, 
		wxT("Tape Speed"), submenuSpeed,
		wxT("Select tape speed options"));

	menuTransport->AppendSeparator();

	menuTransport->AppendCheckItem(ID_TRANSPORT_LIBRARYWIND,
		wxT("&Library Wind"),
		wxT("Toggle library wind mode for shuttle commands"));

	// Create LOCATE menu items

	wxMenu* menuLocate = new wxMenu;
	wxMenu* submenuCuePoint = new wxMenu;

	submenuCuePoint->Append(ID_CUEPOINT_LOC0,
		wxT("LOC &0\tAlt+0"),
		wxT("Search or store to cue point memory 0"));
	submenuCuePoint->Append(ID_CUEPOINT_LOC1,
		wxT("LOC &1\tAlt+1"),
		wxT("Search or store to cue point memory 1"));
	submenuCuePoint->Append(ID_CUEPOINT_LOC2,
		wxT("LOC &2\tAlt+2"),
		wxT("Search or store to cue point memory 2"));
	submenuCuePoint->Append(ID_CUEPOINT_LOC3,
		wxT("LOC &3\tAlt+3"),
		wxT("Search or store to cue point memory 3"));
	submenuCuePoint->Append(ID_CUEPOINT_LOC4,
		wxT("LOC &4\tAlt+4"),
		wxT("Search or store to cue point memory 4"));
	submenuCuePoint->Append(ID_CUEPOINT_LOC5,
		wxT("LOC &5\tAlt+5"),
		wxT("Search or store to cue point memory 5"));
	submenuCuePoint->Append(ID_CUEPOINT_LOC6,
		wxT("LOC &6\tAlt+6"),
		wxT("Search or store to cue point memory 6"));
	submenuCuePoint->Append(ID_CUEPOINT_LOC7,
		wxT("LOC &7\tAlt+7"),
		wxT("Search or store to cue point memory 7"));
	submenuCuePoint->Append(ID_CUEPOINT_LOC8,
		wxT("LOC &8\tAlt+8"),
		wxT("Search or store to cue point memory 8"));
	submenuCuePoint->Append(ID_CUEPOINT_LOC9,
		wxT("LOC &9\tAlt+9"),
		wxT("Search or store to cue point memory 9"));

	submenuCuePoint->AppendSeparator();

	submenuCuePoint->Append(ID_SEARCH_MARKIN,
		wxT("Mark In"),
		wxT("Search to loop start point"));
	submenuCuePoint->Append(ID_SEARCH_MARKOUT,
		wxT("Mark Out"),
		wxT("Search to loop end point"));

	submenuCuePoint->AppendSeparator();

	submenuCuePoint->Append(ID_SEARCH_PUNCHIN,
		wxT("Punch In"),
		wxT("Search to punch in point"));
	submenuCuePoint->Append(ID_SEARCH_PUNCHOUT,
		wxT("Punch Out"),
		wxT("Search to punch out point"));

	menuLocate->Append(ID_LOCATOR_CUEMODE,
		wxT("&Cue Mode\tShift+Ctrl+C"),
		wxT("Set the locator to CUE mode"));
	menuLocate->Append(ID_LOCATOR_STOREMODE,
		wxT("&Store Mode\tShift+Ctrl+S"),
		wxT("Set the locator to STORE mode"));

	menuLocate->AppendSeparator();

	menuLocate->Append(ID_LOCATOR_CUEPOINT,
		wxT("Cue Point"), submenuCuePoint,
		wxT("Set the locator to STORE mode"));
	menuLocate->AppendCheckItem(ID_LOCATOR_AUTOPLAY,
		wxT("Auto Play"),
		wxT("Enable auto play after locate"));

	menuLocate->AppendSeparator();

	menuLocate->Append(ID_LOCATOR_AUTOLOOP, 
		wxT("Auto-Loop"),
		wxT("Begin auto-loop from mark in to mark out points"));
	menuLocate->Append(ID_LOCATOR_MARKIN, 
		wxT("Mark In"),
		wxT("Mark the current location as loop start point"));
	menuLocate->Append(ID_LOCATOR_MARKOUT, 
		wxT("Mark Out"),
		wxT("Mark the current location as loop end point"));

	menuLocate->AppendSeparator();

	menuLocate->Append(ID_LOCATOR_AUTOPUNCH, 
		wxT("Auto-Punch"),
		wxT("Begin auto-punch from punch in to punch out points"));
	menuLocate->Append(ID_LOCATOR_PUNCHIN, 
		wxT("Punch In"),
		wxT("Mark the current location as punch in point"));
	menuLocate->Append(ID_LOCATOR_PUNCHOUT, 
		wxT("Punch Out"),
		wxT("Mark the current location as punch out point"));

	menuLocate->AppendSeparator();

	menuLocate->Append(ID_LOCATOR_RESETCOUNTER, 
		wxT("&Zero Reset Counter\tCtrl+Z"),
		wxT("Reset the tape counter to zero"));
	menuLocate->Append(ID_LOCATOR_ZERORETURN, 
		wxT("Zero Return"),
		wxT("Search back to zero home location"));

	menuLocate->AppendSeparator();

	menuLocate->Append(ID_LOCATOR_CANCELSEARCH, 
		wxT("Cancel Search\tCtrl+X"),
		wxT("Cancel any search or loop operation"));

	// Create MEMORY menu items

	wxMenu* menuMemory = new wxMenu;
	wxMenu* submenuEdit = new wxMenu;

	submenuEdit->Append(ID_EDITTIME_LOC0, 
		wxT("LOC &0"),
		wxT("Edit time for memory location 0"));
	submenuEdit->Append(ID_EDITTIME_LOC1, 
		wxT("LOC &1"),\
		wxT("Edit time for memory location 1"));
	submenuEdit->Append(ID_EDITTIME_LOC2, 
		wxT("LOC &2"),
		wxT("Edit time for memory location 2"));
	submenuEdit->Append(ID_EDITTIME_LOC3, 
		wxT("LOC &3"),
		wxT("Edit time for memory location 3"));
	submenuEdit->Append(ID_EDITTIME_LOC4, 
		wxT("LOC &4"),
		wxT("Edit time for memory location 4"));
	submenuEdit->Append(ID_EDITTIME_LOC5, 
		wxT("LOC &5"),
		wxT("Edit time for memory location 5"));
	submenuEdit->Append(ID_EDITTIME_LOC6, 
		wxT("LOC &6"),
		wxT("Edit time for memory location 6"));
	submenuEdit->Append(ID_EDITTIME_LOC7, 
		wxT("LOC &7"),
		wxT("Edit time for memory location 7"));
	submenuEdit->Append(ID_EDITTIME_LOC8, 
		wxT("LOC &8"),
		wxT("Edit time for memory location 8"));
	submenuEdit->Append(ID_EDITTIME_LOC9, 
		wxT("LOC &9"),
		wxT("Edit time for memory location 9"));

	submenuEdit->AppendSeparator();

	submenuEdit->Append(ID_EDITTIME_MARKIN, 
		wxT("Mark In"),
		wxT("Edit time for loop mark in memory"));
	submenuEdit->Append(ID_EDITTIME_MARKOUT, 
		wxT("Mark Out"),
		wxT("Edit time for loop mark out memory"));

	submenuEdit->AppendSeparator();

	submenuEdit->Append(ID_EDITTIME_PUNCHIN, 
		wxT("Punch In"),
		wxT("Edit time for punch in memory"));
	submenuEdit->Append(ID_EDITTIME_PUNCHOUT, 
		wxT("Punch Out"),
		wxT("Edit time for punch out out memory"));

	submenuEdit->AppendSeparator();

	submenuEdit->Append(ID_EDITTIME_RTZ, 
		wxT("Zero Return"),
		wxT("Edit the zero home memory location"));
	menuMemory->Append(ID_MEMORY,
		wxT("Edit Time"), submenuEdit,
		wxT("Edit location memory cue times"));

	menuMemory->AppendSeparator();

	menuMemory->Append(ID_MEMORY_CLEARALL,
		wxT("Clear &All"),
		wxT("Clear all memory locations to zero"));

	menuMemory->AppendSeparator();

	menuMemory->Append(ID_MEMORY_SAVETODISK, 
		wxT("Save to disk..."),
		wxT("Save memory location data to disk..."));
	menuMemory->Append(ID_MEMORY_LOADFROMDISK, 
		wxT("Load from disk..."),
		wxT("Load memory location data from disk..."));

	// Create SMPTE menu items

	wxMenu* menuSMPTE = new wxMenu;
    wxMenu* submenuGenerator = new wxMenu;

	submenuGenerator->Append(ID_GENERATOR_STOP, 
		wxT("Stop"),
		wxT("Stop the SMPTE generator writing data"));
	submenuGenerator->Append(ID_GENERATOR_START, 
		wxT("Start"),
		wxT("Start the SMPTE generator writing data"));
	submenuGenerator->Append(ID_GENERATOR_RESUME, 
		wxT("Resume"),
		wxT("Resume the SMPTE generator from last ending time"));

    submenuGenerator->AppendSeparator();

	submenuGenerator->Append(ID_GENERATOR_EDITTIME, 
		wxT("Edit Start Time..."),
		wxT("Edit the starting time for the SMPTE generator"));

	menuSMPTE->Append(ID_SOURCE_INPUT,
		wxT("Generator"), submenuGenerator,
		wxT("SMPTE generator options"));

	// Create VIEW menu items

	wxMenu* menuView = new wxMenu;
	wxMenu* menuMachine = new wxMenu;

	menuView->AppendCheckItem(ID_VIEW_SHOWTRACKS,
		wxT("&Track Window"),
		wxT("Hide/Show Track Assign Window"));

	menuView->AppendCheckItem(ID_VIEW_SHOWTIMECODE,
		wxT("&Timecode"),
		wxT("Hide/Show Timecode if available"));

	menuView->AppendSeparator();

	menuMachine->Append(ID_MACHINE_CONFIGURATION, 
		wxT("Configuration..."),
		wxT("Tape machine transport and configuration options"));

    menuMachine->AppendSeparator();

	menuMachine->Append(ID_MACHINE_STORE, 
		wxT("Store Configuration"),
		wxT("Store configuration options to EPROM memory"));
	menuMachine->Append(ID_MACHINE_RECALL, 
		wxT("Recall Configuration"),
		wxT("Recall configuration options to EPROM memory"));
	menuMachine->Append(ID_MACHINE_RESETDEFAULTS, 
		wxT("Reset to Defaults"),
		wxT("Reset configuration options to defaults"));

    menuView->Append(ID_SOURCE_INPUT, 
		wxT("Machine Settings"), menuMachine,
		wxT("Tape machine transport and configuration settings"));

	// Create HELP menu items

	wxMenu* helpMenu = new wxMenu;

	helpMenu->Append(ID_ABOUT,
		wxT("About"),
		wxT("Display program information"));

	// Now add the menu bar items

	wxMenuBar* menuBar = new wxMenuBar;

	menuBar->Append(m_menuConnect, wxT("&Connect"));
	menuBar->Append(menuTrack, wxT("T&rack"));
	menuBar->Append(menuTransport, wxT("&Transport"));
	menuBar->Append(menuLocate, wxT("&Locator"));
	menuBar->Append(menuMemory, wxT("&Memory"));
    menuBar->Append(menuSMPTE, wxT("&SMPTE"));
	menuBar->Append(menuView, wxT("&View"));
	menuBar->Append(helpMenu, wxT("&Help"));

	// Associate the menu bar with the frame
	SetMenuBar(menuBar);
}

