#ifndef Unit1H
#define Unit1H
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <System.SysUtils.hpp>
#include <cmath>
//---------------------------------------------------------------------------

class Telement {
protected:
    Telement *left, *right;
    Telement(Telement* L = nullptr, Telement* R = nullptr) { left = L; right = R; }
public:
    virtual ~Telement() { delete left; delete right; }
    virtual double rezult() = 0;
    virtual Telement* copy() = 0;
    virtual Telement* differ() = 0;
    virtual void set_var(double X) {
        if (left) left->set_var(X);
        if (right) right->set_var(X);
    }
};

struct Real : public Telement {
    double f;
    Real(double F): Telement(nullptr, nullptr), f(F) {}
    double rezult() { return f; }
    Telement* copy() { return new Real(f); }
    Telement* differ() { return new Real(0); }
};

struct Var : public Telement {
    double x;
    Var(double X = 0): Telement(nullptr, nullptr), x(X) {}
    double rezult() { return x; }
    Telement* copy() { return new Var(x); }
    Telement* differ() { return new Real(1.0); }
    void set_var(double X) { x = X; }
};

struct Plus : public Telement {
    Plus(Telement* L, Telement* R): Telement(L,R) {}
    double rezult() { return left->rezult() + right->rezult(); }
    Telement* copy() { return new Plus(left->copy(), right->copy()); }
    Telement* differ() { return new Plus(left->differ(), right->differ()); }
};

struct Minus : public Telement {
    Minus(Telement* L, Telement* R): Telement(L,R) {}
    double rezult() { return left->rezult() - right->rezult(); }
    Telement* copy() { return new Minus(left->copy(), right->copy()); }
    Telement* differ() { return new Minus(left->differ(), right->differ()); }
};

struct Mult : public Telement {
    Mult(Telement* L, Telement* R): Telement(L,R) {}
    double rezult() { return left->rezult() * right->rezult(); }
    Telement* copy() { return new Mult(left->copy(), right->copy()); }
    Telement* differ() {
        return new Plus(
            new Mult(left->differ(), right->copy()),
            new Mult(left->copy(), right->differ())
        );
    }
};

struct Div : public Telement {
    Div(Telement* L, Telement* R): Telement(L,R) {}
    double rezult() { return left->rezult() / right->rezult(); }
    Telement* copy() { return new Div(left->copy(), right->copy()); }
    Telement* differ() {
        return new Div(
            new Minus(
                new Mult(left->differ(), right->copy()),
                new Mult(left->copy(), right->differ())
            ),
            new Mult(right->copy(), right->copy())
        );
    }
};

//---------------------------------------------------------------------------

int PosFromEnd(AnsiString s, AnsiString sub);
Telement* form(AnsiString s);

//---------------------------------------------------------------------------

class TForm1 : public TForm
{
__published:
    TButton *Button1;
    TButton *Button2;
    TEdit *Edit1;
    TEdit *Edit2;
    TEdit *Edit3;
    TEdit *Edit4;
    TEdit *Edit5;
    TEdit *Edit6;
    TComboBox *ComboBox1;
    TLabel *Label1;
    TLabel *Label2;
    TLabel *Label3;
    TLabel *Label4;
    TLabel *Label5;
    TLabel *Label6;

    void __fastcall Button1Click(TObject *Sender);
    void __fastcall Button2Click(TObject *Sender);
    void __fastcall ComboBox1Change(TObject *Sender);

public:
    __fastcall TForm1(TComponent* Owner);
};

//---------------------------------------------------------------------------

extern PACKAGE TForm1 *Form1;

//---------------------------------------------------------------------------
#endif

