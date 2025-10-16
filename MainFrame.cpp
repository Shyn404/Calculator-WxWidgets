#include "MainFrame.h"
#include <algorithm>
#include <wx/wx.h>
#include <vector>
#include <string>
int x = 10;
int y = 200;

enum IDS
{
   Button0ID = 100,
   Button1ID ,
   Button2ID ,
   Button3ID ,
   Button4ID ,
   Button5ID ,
   Button6ID ,
   Button7ID ,
   Button8ID,
   Button9ID ,
   

    
};
MainFrame::MainFrame(const wxString& title) : wxFrame(nullptr,wxID_ANY,title)
{                 

    panel = new wxPanel(this);
    wxFont NumberFont(wxFontInfo(wxSize(0, 24)).Bold());
    for (int i = 1; i <=9; i++)
    {
        
        Button[i] = new wxButton(panel,i+100, std::to_string(i), wxPoint(x, y), wxSize(50, 50));
       
        x += 50;
             
            if (i % 3 == 0)
            {
                x = 10;
                y -=50;
            }   
        Button[i]->SetFont(NumberFont);
        Button[i]->SetBackgroundColour(*wxBLACK);
        Button[i]->SetForegroundColour(*wxWHITE);
    }
    
    StatusBar = new wxStatusBar(panel, wxID_ANY);
    StatusBar->SetDoubleBuffered(true);
    CreateStatusBar();
    CreateContorls();
    BindEventHandler();
    SetColor();
       
}
void MainFrame::CreateContorls()

{
    wxTextValidator Vale(wxFILTER_NUMERIC);
    NumberBar = new wxTextCtrl(panel, wxID_ANY, "", wxPoint(-1, 30), wxSize(350, 50), wxTE_PROCESS_ENTER, Vale);


    wxFont MainFont(wxFontInfo(wxSize(0, 15)).Bold());
    wxFont NumberBarFont(wxFontInfo(wxSize(0, 32)).Bold());
    wxFont EqualFont(wxFontInfo(wxSize(0, 24)).Bold());
    

    EqualButton = new wxButton(panel, wxID_ANY, "=", wxPoint(110, 250),wxSize(50, 50));
    PlusButton = new wxButton(panel, wxID_ANY, "+", wxPoint(160,100), wxSize(50, 50));
    Button0 = new wxButton(panel, wxID_ANY, "0", wxPoint(60, 250), wxSize(50, 50));
    ClearButton = new wxButton(panel, wxID_ANY, "CL", wxPoint(160, 250), wxSize(50, 50));
    MinusButton = new wxButton(panel, wxID_ANY, "-", wxPoint(160, 150), wxSize(50, 50));
    Text = new wxStaticText(panel, wxID_ANY, "", wxPoint(55,10), wxSize(100,100));
    DivideButton = new wxButton(panel, wxID_ANY, "0/x", wxPoint(10, 250), wxSize(50, 50));
    
    NumberBar->SetFont(NumberBarFont);
    EqualButton ->SetFont(EqualFont);
    PlusButton->SetFont(EqualFont);
    Button0->SetFont(EqualFont);
    ClearButton->SetFont(EqualFont);
    MinusButton->SetFont(EqualFont);
    Text->SetFont(MainFont);
    DivideButton->SetFont(EqualFont);

    panel->SetBackgroundColour(*wxBLACK);
    panel->SetForegroundColour(*wxWHITE);
    
}
  
void MainFrame::BindEventHandler()
{
  
    panel->Bind(wxEVT_MOTION, &MainFrame::OnMouseEvent, this);
    EqualButton->Bind(wxEVT_BUTTON, &MainFrame::OnEqualButtonClicked, this);
    PlusButton->Bind(wxEVT_BUTTON, &MainFrame::PlusButtonClicked, this);
    for (int i = 1; i <= 9; i++)
    {
        Button[i]->Bind(wxEVT_BUTTON, &MainFrame::OnNumberClicked, this);
    }
   ClearButton->Bind(wxEVT_BUTTON, &MainFrame::OnClearButtonClicked, this);
   Button0->Bind(wxEVT_BUTTON, &MainFrame::OnZeroButtonClicked, this);
   MinusButton->Bind(wxEVT_BUTTON, &MainFrame::OnMinusButtonClicked, this);
   DivideButton->Bind(wxEVT_BUTTON, &MainFrame::OnDivideButtonClicked, this);
  
       
   
}
void MainFrame::SetColor()
{
    ClearButton->SetBackgroundColour(*wxBLACK);
    ClearButton->SetForegroundColour(*wxWHITE);

    EqualButton->SetBackgroundColour(*wxBLACK);
    EqualButton->SetForegroundColour(*wxWHITE);

    PlusButton->SetBackgroundColour(*wxBLACK);
    PlusButton->SetForegroundColour(*wxWHITE);

    Button0->SetBackgroundColour(*wxBLACK);
    Button0->SetForegroundColour(*wxWHITE);

    NumberBar->SetBackgroundColour(*wxBLACK);
    NumberBar->SetForegroundColour(*wxWHITE);

    MinusButton->SetBackgroundColour(*wxBLACK);
    MinusButton->SetForegroundColour(*wxWHITE);
    
    Text->SetForegroundColour(*wxWHITE);
    Text->SetBackgroundColour(*wxBLACK);

    DivideButton->SetBackgroundColour(*wxBLACK);
    DivideButton->SetForegroundColour(*wxWHITE);
}

void MainFrame::OnZeroButtonClicked(wxCommandEvent& evt)
{
    NumberBar->AppendText("0");
}

void MainFrame::OnMinusButtonClicked(wxCommandEvent& evt)
{
   if (!NumberBar->IsEmpty())
   {
        wxString str = NumberBar->GetValue();
        str.ToInt(&num);
        PlaceHolder = '-';
        Text->SetLabel(wxString::Format("%d - ", num));
        NumberBar->Clear();
   }
}

void MainFrame::OnDivideButtonClicked(wxCommandEvent& evt)
{
    if (!NumberBar->IsEmpty())
    {
        PlaceHolder = '/';
        wxString str = NumberBar->GetValue();
        str.ToInt(&num);
        Text->SetLabel(wxString::Format("%d /", num));
        NumberBar->Clear();
    }
}



void MainFrame::OnMouseEvent(wxMouseEvent& evt)
{
    wxPoint MousePos = wxGetMousePosition();
    wxString massage = wxString::Format("X.%d Y.%d", MousePos.x, MousePos.y);
    wxLogStatus(massage);
}
void MainFrame::OnEqualButtonClicked(wxCommandEvent& evt)
{
    if (!NumberBar->IsEmpty())
    {
        wxString str = NumberBar->GetValue();
        str.ToInt(&num2);
        Text->SetLabel(wxString::Format("%d %c %d =",num,PlaceHolder,num2));
        if (PlaceHolder == '+')
        {
            
            
            NumberBar->SetValue(wxString::Format("%d", num + num2));
            wxLogStatus(wxString::Format("value of num + num2: %d", num + num2));
          
        }
        if (PlaceHolder == '-')
        {
            
           
            NumberBar->SetValue(wxString::Format("%d", num - num2));
           
        }
        if (PlaceHolder == '/')
        {
            if (num != 0)
            {
                NumberBar->SetValue(wxString::Format("%d", num / num2));
            }
            else
            {
                NumberBar->Clear();
                NumberBar->AppendText("Cannot Divide By 0");
            }
        }
    }
    else
    {
        NumberBar->SetValue("NULL!");
        evt.Skip();
    }
   
}

 void MainFrame::PlusButtonClicked(wxCommandEvent& evt)
 {
        if (!NumberBar->IsEmpty())
        {
           
            wxString str = NumberBar->GetValue();
            PlaceHolder = '+';
            str.ToInt(&num);
            Text->SetLabel(wxString::Format("%d +", num));
            NumberBar->Clear();
        }
 }
void MainFrame::OnNumberClicked(wxCommandEvent& evt)
{
    int id = evt.GetId();
    int num = id - 100;
    NumberBar->AppendText(wxString::Format("%d",num));
}
void MainFrame::OnClearButtonClicked(wxCommandEvent& evt)
{
    if (!NumberBar->IsEmpty())
    {
        num = 0; num2 = 0;
        PlaceHolder = '\0';
        NumberBar->Clear();
        Text->SetLabel("");
    }
    else
    {
        wxLogStatus("No numbers Seleced!");
    }
}





