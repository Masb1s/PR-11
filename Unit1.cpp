#include <vcl.h>
#pragma hdrstop
#include "Unit1.h"
#pragma package(smart_init)
#pragma resource "*.dfm"

TForm1 *Form1;

//---------------------------------------------------------------------------

int PosFromEnd(AnsiString s, AnsiString sub) {
    int l = s.Length();
    AnsiString p; p.SetLength(l);
    for(int i=1;i<=l;i++) p[l-i+1] = s[i];
    if(p.Pos(sub)>0) return l - p.Pos(sub) + 1;
    else return 0;
}

//---------------------------------------------------------------------------

Telement* form(AnsiString s) {
    Telement* h;
    int p, l = s.Length();
	AnsiString s1,s2;
    if((p=PosFromEnd(s,"+"))>1) {
        s1 = s.SubString(1,p-1);
        s2 = s.SubString(p+1,l-p);
        h = new Plus(form(s1), form(s2));
    } else if((p=PosFromEnd(s,"-"))>1) {
        s1 = s.SubString(1,p-1);
        s2 = s.SubString(p+1,l-p);
        h = new Minus(form(s1), form(s2));
    } else if((p=PosFromEnd(s,"*"))>1) {
        s1 = s.SubString(1,p-1);
        s2 = s.SubString(p+1,l-p);
        h = new Mult(form(s1), form(s2));
    } else if((p=PosFromEnd(s,"/"))>1) {
        s1 = s.SubString(1,p-1);
        s2 = s.SubString(p+1,l-p);
        h = new Div(form(s1), form(s2));
    } else if(s=="x") h = new Var();
    else h = new Real(StrToFloat(s));
    return h;
}

//---------------------------------------------------------------------------

__fastcall TForm1::TForm1(TComponent* Owner) : TForm(Owner) {
	ComboBox1->Items->Add("4");
	ComboBox1->Items->Add("5");
	ComboBox1->Items->Add("6");
	ComboBox1->Items->Add("7");
	ComboBox1->Items->Add("8");
	ComboBox1->ItemIndex = 0;

}

//---------------------------------------------------------------------------

void __fastcall TForm1::Button2Click(TObject *Sender) {
	Close();
}

//---------------------------------------------------------------------------

void __fastcall TForm1::Button1Click(TObject *Sender) {
    try {
        int digits = StrToInt(ComboBox1->Text);

        Telement* x = form(Edit1->Text);
        Telement* f = form(Edit2->Text);
        Telement* f1 = f->differ();
        Telement* f2 = f1->differ();

        double Xval = x->rezult();
        f->set_var(Xval);
        f1->set_var(Xval);
        f2->set_var(Xval);

        Edit3->Text = FloatToStrF(Xval, ffFixed, 15, digits);
        Edit4->Text = FloatToStrF(f->rezult(), ffFixed, 15, digits);
        Edit5->Text = FloatToStrF(f1->rezult(), ffFixed, 15, digits);
        Edit6->Text = FloatToStrF(f2->rezult(), ffFixed, 15, digits);

        delete x;
        delete f;
        delete f1;
        delete f2;

    } catch (...) {
        ShowMessage("Помилка у виразі!");
    }
}



//---------------------------------------------------------------------------

void __fastcall TForm1::ComboBox1Change(TObject *Sender) {
    Button1Click(Button1);
}

