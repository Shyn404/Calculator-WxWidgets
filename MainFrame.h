#pragma once
#include <wx/wx.h>
#include <vector>
class MainFrame : public wxFrame

{
public:
	MainFrame(const wxString& title);
private:
	void BindEventHandler();
	void CreateContorls();
	void OnTextCtrl(wxCommandEvent& evt);
	void OnMouseEvent(wxMouseEvent& evt);
	void OnEqualButtonClicked(wxCommandEvent& evt);
	void Button1Clicked(wxCommandEvent& evt);
	void PlusButtonClicked(wxCommandEvent& evt);
	void OnEnderPressed(wxKeyEvent& evt);
	void OnNumberClicked(wxCommandEvent& evt);
	void OnClearButtonClicked(wxCommandEvent& evt);
	void SetColor();
	void OnZeroButtonClicked(wxCommandEvent& evt);
	void OnMinusButtonClicked(wxCommandEvent& evt);
	void AppearText(wxCommandEvent& evt);
	void AddToLabel(wxStaticText* label, int value);
	void OnDivideButtonClicked(wxCommandEvent& evt);
	
	

	wxButton* Button0;
	wxButton* ClearButton;
	wxTextCtrl* NumberBar;
	wxPanel* panel;
	wxStaticText* Mainline;
	wxButton* Button[10];
	wxButton* EqualButton;
	wxButton* PlusButton;
	wxStatusBar* StatusBar;
	wxButton* MinusButton;
	wxStaticText* Text;
	wxButton* DivideButton;
	
	
	int num;
	int num2;
	int Sum;
	char PlaceHolder;
	
	
};
