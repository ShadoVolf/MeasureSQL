//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "PM.h"
#include "Main.h"
#include "data1.h"
#include "PMN.h"
#include "Data.h"
#include "ProtokolData.h"
#include "Modif.h"
#include "PMDetail.h"
#include "protokol.h"
#include "PassportNumbers.h"
#include <cmath>
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma link "RzButton"
#pragma link "RzEdit"
#pragma link "RzRadChk"
#pragma link "VrControls"
#pragma link "VrProgressBar"
#pragma link "frxClass"
#pragma link "frxDBSet"
#pragma link "frxExportPDF"
#pragma link "AdvGlassButton"
#pragma link "RzCmboBx"
#pragma link "frxBarcode"
#pragma link "frxDCtrl"
#pragma link "frxExportXLS"
#pragma link "DBAccess"
#pragma link "MyAccess"
#pragma resource "*.dfm"
TPMForm *PMForm;
//---------------------------------------------------------------------------
__fastcall TPMForm::TPMForm(TComponent* Owner)
        : TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TPMForm::btnCloseClick(TObject *Sender)
{
PMForm->Close();
MainForm->Show();
}
//---------------------------------------------------------------------------

void __fastcall TPMForm::FormShow(TObject *Sender)
{
ProtokolForm->ActionList1->Actions[18]->Execute();
Protokol_Data->Protokol_Types->Active=false;
Protokol_Data->Protokol_Types->SQL->Clear();
Protokol_Data->Protokol_Types->SQL->Add("select distinct `Name` from print_protokol_types order by Name");
Protokol_Data->Protokol_Types->Active=true;
 edtProtokol->Items->Clear();
Protokol_Data->Protokol_Types->First();
for (int hh=0;hh<Protokol_Data->Protokol_Types->RecordCount;hh++){
    edtProtokol->Items->Add(Protokol_Data->Protokol_Types->FieldByName("Name")->AsString);
    Protokol_Data->Protokol_Types->Next();
}
Protokol_Data->Protokol_Types->Active=false;
DataModule2->ResonatorType->Active=true;
DataModule2->ResonatorType->First();
DataModule2->psi->Active=true;
edtType->Items->Clear();
for (int i=0;i<DataModule2->ResonatorType->RecordCount;i++){
                    edtType->Items->Add(DataModule2->ResonatorType->FieldByName("Type")->AsString);
                    DataModule2->ResonatorType->Next();
                    }
edtOperator->Items->Clear();
DataModule2->OperatorLogin->Active=true;
DataModule2->OperatorLogin->First();
for (int i=0; i<DataModule2->OperatorLogin->RecordCount; i++){
    edtOperator->Items->Add(DataModule2->OperatorLogin->FieldByName("Name")->AsString);
    DataModule2->OperatorLogin->Next();

   }
    DataModule2->OperatorLogin->Active=false;
     edtSpc->Enabled=false;
     edtType->Enabled=true;
     edtMsk->Enabled=true;
}
//---------------------------------------------------------------------------

void __fastcall TPMForm::edtTypeChange(TObject *Sender)
{
edtSpc->Enabled=true;
DataModule2->SqlSpec->Active=false;
DataModule2->SqlSpec->SQL->Clear();
DataModule2->SqlSpec->SQL->Add("Select * from  specification where NameR='"+edtType->Text+"' ORDER BY Name");
DataModule2->SqlSpec->Active=true;
DataModule2->SqlSpec->First();
edtSpc->Items->Clear();
   for (int i=0;i<DataModule2->SqlSpec->RecordCount;i++){
             edtSpc->Items->Add(DataModule2->SqlSpec->FieldByName("Name")->AsString);
             DataModule2->SqlSpec->Next();

   }
}
//---------------------------------------------------------------------------

void __fastcall TPMForm::edtSpcChange(TObject *Sender)
{
edtMsk->Items->Clear();
AnsiString S,S1,S2;
VrProgressBar1->Position=0;

DataModule2->psiData->Active=false;
DataModule2->psiData->SQL->Clear();
DataModule2->psiData->SQL->Add("Select * from psidata where Spc='"+edtSpc->Text+"' ORDER BY msk");
DataModule2->psiData->Active=true;
DataModule2->psiData->First();
VrProgressBar1->MaxValue=DataModule2->psiData->RecordCount;
edtMsk->Items->Add(DataModule2->psiData->FieldByName("Msk")->AsString);
for (int i=0;i<DataModule2->psiData->RecordCount;i++){
             S=DataModule2->psiData->FieldByName("Msk")->AsString;

              DataModule2->psiData->Next();
              VrProgressBar1->Position=i+1;
           if (S!=DataModule2->psiData->FieldByName("Msk")->AsString){

                      edtMsk->Items->Add(DataModule2->psiData->FieldByName("Msk")->AsString);
             }

               int p1=1;
         S2=DataModule2->psiData->FieldByName("Measure_ID")->AsString;
         for (int j1=0;j1<cmb_ID->Items->Count; j1++){
               if (S2==cmb_ID->Items->Strings[j1]){
               p1=0;
               break;
               }
             p1=1;
          }
          if (p1==1){
           cmb_ID->Items->Add(S2);

          }
      }
 edtMsk->Enabled=true;
 
}
//---------------------------------------------------------------------------

void __fastcall TPMForm::RzButton1Click(TObject *Sender)
{
//PMNameForm->Show();
PNForm->Show();
}
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
//Проверка числового результата на NaN и бесконечность.
//Строка "nan"/"inf" может быть разобрана StrToFloat без ошибки (зависит от
//версии RTL), а NaN может прийти и напрямую из БД. Такие значения заменяем
//на 0 и продолжаем выполнение перемера.
double PM_CheckFloat(double V)
{
   //NaN: сравнение V с самим собой ложно только для NaN.
   if (!(V==V) || V>1.7E308 || V<-1.7E308){
      return 0.0;
   }
   return V;
}
//----------------------------------------------------------------------------

//Безопасное чтение числового поля: значение берётся ТОЛЬКО как строку.
//Fld->AsFloat больше не вызывается - при некорректных данных именно он
//приводил к сбою (ошибка в драйвере БД не ловится catch). Строку пробуем
//преобразовать в число (как есть и с заменой десятичного разделителя);
//если не получилось (пусто, "nan", "NAN", текст вместо числа, неверный
//разделитель) - возвращаем 0 и продолжаем выполнение перемера.
double PM_SafeAsFloat(TField *Fld)
{
   if (Fld==NULL){
      return 0.0;
   }
   //1. Читаем значение поля как строку (само чтение тоже защищаем:
   //поле может быть вычисляемым или содержать сбойные данные).
   AnsiString S;
   try {
      S=Fld->AsString;
   }
   catch (...){
      try {
         S=Fld->Text;
      }
      catch (...){
         return 0.0;
      }
   }
   S=S.Trim();
   if (S.IsEmpty()){
      return 0.0;
   }
   //2. Пробуем преобразовать строку в число.
   try {
      return PM_CheckFloat(StrToFloat(S));
   }
   catch (...){
   }
   try {
      AnsiString S2=StringReplace(S,".",",",TReplaceFlags()<<rfReplaceAll);
      return PM_CheckFloat(StrToFloat(S2));
   }
   catch (...){
   }
   try {
      AnsiString S3=StringReplace(S,",",".",TReplaceFlags()<<rfReplaceAll);
      return PM_CheckFloat(StrToFloat(S3));
   }
   catch (...){
   }
   //3. Преобразовать в число не удалось - возвращаем 0.
   return 0.0;
}
//---------------------------------------------------------------------------

void __fastcall TPMForm::btnRecClick(TObject *Sender)
{
SYSTEMTIME st;
GetLocalTime(&st);
AnsiString S,S1;
VrProgressBar1->Position=0;
VrProgressBar1->MaxValue=PNForm->viewNumber->Count-1;
DataModule2->Protokol_Measure_ID->Active=true;
                     DataModule2->Protokol_Measure_ID->Append();
                     DataModule2->Protokol_Measure_ID->FieldByName("MSK")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Protokol_Measure_ID->FieldByName("File")->AsString=DataModule2->psiData->FieldByName("File")->AsString;
                     DataModule2->Protokol_Measure_ID->FieldByName("Measure_ID")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Measure_ID"));
                     DataModule2->Protokol_Measure_ID->Post();
                     DataModule2->Protokol_Measure_ID->Last();
                     AnsiString Measure_Protokol_ID=DataModule2->Protokol_Measure_ID->FieldByName("Measure_protokol_ID")->AsString;
       DataModule2->Protokol_Measure_ID->Active=false;
        DataModule2->Protokol_Archive->Active=false;
                     DataModule2->Protokol_Archive->SQL->Clear();
                     DataModule2->Protokol_Archive->SQL->Add("Select * from psi_protokol_archive where Measure_Protokol_ID='"+Measure_Protokol_ID+"'");
                     DataModule2->Protokol_Archive->Active=true;
                        DataModule1->MeasureID->Active=true;
 DataModule1->MeasureID->Append();
 DataModule1->MeasureID->FieldByName("MSK")->AsString=edtNewMsk->Text;
 DataModule1->MeasureID->FieldByName("File")->AsString=edtNewFile->Text;
 DataModule1->MeasureID->Post();
 DataModule1->MeasureID->Last();
 AnsiString Measure_ID=DataModule1->MeasureID->FieldByName("MeasureID")->AsString;
     S="Select * from psidata where ";
     S1="Select * from psidatatemp where ";
       if (!edtMsk->Text.IsEmpty()){
       S=S+"msk='"+edtMsk->Text+"' ";
       S1=S1+"msk='"+edtMsk->Text+"' ";
       }
       if (edtAn->Checked){
        S=S+"and Status2='Good' ";
        S1=S1+"and Status='Pass' ";
       }
       if (edt->Checked){
       S=S+"and Status='Годен' ";
       S1=S1+"and Status1='Годен' ";
       }
       if (edtM->ItemIndex!=-1){

        S=S+"and `MSK-M`='"+edtM->Text+"' ";
        S1=S1+"and `MSK-M`='"+edtM->Text+"' ";
       }
      if (!cmb_ID->Text.IsEmpty() || cmb_ID->Text!=""){

        S="Select * from psidata where Measure_ID='"+cmb_ID->Text+"' ";
        S1="Select * from psidatatemp where Measure_ID='"+cmb_ID->Text+"' ";


       }
       S=S+"ORDER BY N";
       S1=S1+"ORDER BY Temp";

DataModule2->psiData->Active=false;
        DataModule2->psiData->SQL->Clear();
        DataModule2->psiData->SQL->Add(S);
        DataModule2->psiData->Active=true;
        DataModule2->psiData->First();
        DataModule2->psiDataTemp->SQL->Clear();
        DataModule2->psiDataTemp->SQL->Add(S1);
        DataModule2->psiDataTemp->Active=true;
        DataModule2->psiDataTemp->First();
         cmb_ID->Items->Add(Measure_ID);
          cmb_ID->Text=Measure_ID;
        DataModule2->psiData2->SQL->Clear();
        DataModule2->psiData2->SQL->Add("Select * from psidata where msk='"+edtNewMsk->Text+"' ORDER BY N");
        DataModule2->psiData2->Active=true;
        DataModule2->psiData2->First();
        DataModule2->psiDataTemp2->SQL->Clear();
        DataModule2->psiDataTemp2->SQL->Add("Select * from psidatatemp where msk='"+edtNewMsk->Text+"' ORDER BY Temp");
        DataModule2->psiDataTemp2->Active=true;
        DataModule2->psiDataTemp2->First();
    //удаляем повтор
        if (DataModule2->psiData2->RecordCount>0){
          int k=DataModule2->psiData2->RecordCount;
            for (int i=0;i<k;i++){
              DataModule2->psiData2->Delete();
              }
         }
          if (DataModule2->psiDataTemp2->RecordCount>0){
          int k=DataModule2->psiDataTemp2->RecordCount;
            for (int i=0;i<k;i++){
              DataModule2->psiDataTemp2->Delete();
              }
         }
   //******************************************************
   int pos_count=2;

for (int i=0; i<DataModule2->psiData->RecordCount; i++){

           for(int j=0; j<PNForm->viewNumber->Count; j++){
                 if (PNForm->viewNumber->ItemState[j]!=0 & PNForm->viewNumber->Items->Strings[j]==DataModule2->psiData->FieldByName("N")->AsString){
                    DataModule2->psiData2->Append();
                    DataModule2->psiData2->FieldByName("Msk")->AsString=edtNewMsk->Text;
                    DataModule2->psiData2->FieldByName("N")->AsString=DataModule2->psiData->FieldByName("N")->AsString;
                    AnsiString Pos;
                    if (pos_count<=124){
                    Pos="L"+FloatToStr(pos_count);
                    }
                    else {
                     Pos="U"+(FloatToStr(pos_count)-124);
                    }
                    pos_count++;
                    DataModule2->psiData2->FieldByName("Position")->AsString=Pos;
                    DataModule2->psiData2->FieldByName("Date")->AsString=FloatToStr(st.wDay)+"."+FloatToStr(st.wMonth)+"."+FloatToStr(st.wYear);
                    DataModule2->psiData2->FieldByName("A0")->AsString=DataModule2->psiData->FieldByName("A0")->AsString;
                    DataModule2->psiData2->FieldByName("A1")->AsString=DataModule2->psiData->FieldByName("A1")->AsString;
                    DataModule2->psiData2->FieldByName("A2")->AsString=DataModule2->psiData->FieldByName("A2")->AsString;
                    DataModule2->psiData2->FieldByName("A3")->AsString=DataModule2->psiData->FieldByName("A3")->AsString;
                    DataModule2->psiData2->FieldByName("A4")->AsString=DataModule2->psiData->FieldByName("A4")->AsString;
                    DataModule2->psiData2->FieldByName("Fn")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fn"));
                    DataModule2->psiData2->FieldByName("Measure_ID")->AsString=Measure_ID;
                    DataModule2->psiData2->FieldByName("PrintSelect")->AsString=DataModule2->psiData->FieldByName("PrintSelect")->AsString;


                    DataModule2->psiData2->FieldByName("Spc")->AsString=DataModule2->psiData->FieldByName("Spc")->AsString;
                    DataModule2->psiData2->FieldByName("Operator")->AsString=edtOperator->Text;
                    DataModule2->psiData2->FieldByName("Nominal")->AsString=DataModule2->psiData->FieldByName("Nominal")->AsString;
                    DataModule2->psiData2->FieldByName("Time")->AsString=DataModule2->psiData->FieldByName("Time")->AsString;
                    DataModule2->psiData2->FieldByName("File")->AsString=edtNewFile->Text;
                    DataModule2->psiData2->FieldByName("M_Type")->AsString=DataModule2->psiData->FieldByName("M_Type")->AsString;
                    DataModule2->psiData2->FieldByName("MachineType")->AsString=MType->Text ;
                     DataModule2->psiData2->FieldByName("Machine_Serial")->AsString=SN->Text;
                     DataModule2->psiData2->FieldByName("PoverKa")->AsString="True";
                     DataModule2->psiData2->FieldByName("variant")->AsString=DataModule2->psiData->FieldByName("variant")->AsString;


                      DataModule2->psiData2->FieldByName("Machine_Call_Date")->AsString="05.08.2026";
                       DataModule2->psiData2->FieldByName("Version")->AsString=DataModule2->psiData->FieldByName("Version")->AsString;
                    if (DataModule2->psiData->FieldByName("Status")->AsString=="Аномал." || DataModule2->psiData->FieldByName("Status")->AsString=="Незамер."){
                     DataModule2->psiData2->FieldByName("Status")->AsString=DataModule2->psiData->FieldByName("Status")->AsString;
                    }
                    else {
                     DataModule2->psiData2->FieldByName("Status")->AsString="Годен";
                    }
                    if (DataModule2->psiData->FieldByName("Status2")->AsString=="BAD"){
                      DataModule2->psiData2->FieldByName("Status2")->AsString="BAD";
                    }
                    else {
                    DataModule2->psiData2->FieldByName("Status2")->AsString="Good";
                    }
                    if (DataModule2->psiData->FieldByName("PMI")->AsString=="True"){
                    DataModule2->psiData2->FieldByName("PMI")->AsString="True";
                    }
                    else {
                        if (ModifForm->chkPmi->Checked){
                           DataModule2->psiData2->FieldByName("PMI")->AsString="True";

                        }
                        else {

                           DataModule2->psiData2->FieldByName("PMI")->AsString="False";
                        }

                    }
                    
                    DataModule2->psiData2->FieldByName("intervalgf")->AsString=DataModule2->psiData->FieldByName("intervalgf")->AsString;
                   double temp;

                   randomize();
                   float kk=random(100);

                   double rr=kk/5000;
                   int hhh=0;
                   if (kk-50>0){
                      hhh=1;
                   }
                   if (kk-50<0){
                      hhh=-1;
                   }
                   if (kk-50==0){
                      hhh=0;
                   }
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FL_Num"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FL_Num"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("FL_Num")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("F")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("Ftgk")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("Rtgk")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/10000;

                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("Tmax")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/10000;
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("Tmin")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/10000;
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("TurnOver")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("Slope")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;

                   /*temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("Mono")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;
                    */
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RCRB"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RCRB"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("RCRB")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;

                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("R1R2")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;


                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rsp1"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rsp1"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("Rsp1")->AsFloat=temp;
                   DataModule2->psiData2->FieldByName("Spur")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;

                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rsp2"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rsp2"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("Rsp2")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;

                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rsp3"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rsp3"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("Rsp3")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/20000;

                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FSpur1"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FSpur1"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("FSpur1")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/20000;

                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FSpur2"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FSpur2"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("FSpur2")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/20000;

                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FSpur3"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FSpur3"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("FSpur3")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;



                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C1_2C0"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C1_2C0"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("C1_2C0")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;

                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("Shum")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/30000;
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("RR1")->AsFloat=temp;
                   randomize();
                   kk=random(100);
                   rr=kk/5000;
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("C0_C1")->AsFloat=temp;
                   randomize();
                  kk=random(100);
                   rr=kk/30000;
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("RR4")->AsFloat=temp;
                   temp=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))+(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))*rr*hhh);
                   DataModule2->psiData2->FieldByName("RR5")->AsFloat=temp;
                   //Получаем наименование типа резонатора
                   DataModule2->SqlSpecTemp->Active=false;
                   DataModule2->SqlSpecTemp->SQL->Clear();
                   DataModule2->SqlSpecTemp->SQL->Add("Select `NameR` from `specification` where `Name`='"+DataModule2->psiData->FieldByName("Spc")->AsString+"'");
                   DataModule2->SqlSpecTemp->Active=true;
                   DataModule2->SqlSpecTemp->First();


                   DataModule2->psiDataTemp->First();

                   //Выбираем заданные типы спецификация таблица peremer_nomenklature
                   DataModule2->Peremer_Nom->Active=true;
                   bool Type = false;
                   DataModule2->Peremer_Nom->First();
                   for (int ll=0; ll<DataModule2->Peremer_Nom->RecordCount;ll++)
                   {
                      if (DataModule2->Peremer_Nom->FieldByName("Type")->AsString==DataModule2->SqlSpecTemp->FieldByName("NameR")->AsString)
                      {

                       Type=true;
                       break;
                      }
                      else {
                       Type=false;
                      }
                      DataModule2->Peremer_Nom->Next();
                   }


                      for (int l=0;l<DataModule2->psiDataTemp->RecordCount; l++){
                      bool app = false;
                      //Если перемер на резонаторы типа РК526 то темепратуры добавляем только кратные 10
                        if (Type)
                        {
                                 int iNumber = static_cast<int>(floor(PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Temp"))));
                                 if (iNumber % 10 == 0)
                                        {
                                          app = true;
                                         } else {

                                                  app = false;
                                         }

                                 if (PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Temp")) == 25 || PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Temp")) == 85)
                                 {
                                  app = true;
                                  }
                                 if (l == 0 || l == DataModule2->psiDataTemp->RecordCount-1)
                                 {
                                 app = true;

                                 }

                        } else {
                         app = true;

                        }
                        if (app)
                        {
                           DataModule2->psiDataTemp2->Append();
                           DataModule2->psiDataTemp2->FieldByName("Temp")->AsString=DataModule2->psiDataTemp->FieldByName("Temp")->AsString;
                           DataModule2->psiDataTemp2->FieldByName("Status")->AsString=DataModule2->psiDataTemp->FieldByName("Status")->AsString;
                           DataModule2->psiDataTemp2->FieldByName("Status1")->AsString=DataModule2->psiDataTemp->FieldByName("Status1")->AsString;
                           DataModule2->psiDataTemp2->FieldByName("pos")->AsString=DataModule2->psiDataTemp->FieldByName("pos")->AsString;
                           DataModule2->psiDataTemp2->FieldByName("N")->AsString=DataModule2->psiDataTemp->FieldByName("N")->AsString;
                           DataModule2->psiDataTemp2->FieldByName("MSK")->AsString=edtNewMsk->Text;
                           DataModule2->psiDataTemp2->FieldByName("Measure_ID")->AsString=Measure_ID;
                           DataModule2->psiDataTemp2->FieldByName("File")->AsString=edtNewFile->Text;
                           randomize();
                           kk=random(100);
                           rr=kk/5000;
                           while (fabs(PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("F"))*rr)>0.58 ){
                            rr=rr/2;
                           }
                           temp=PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("F"))+(PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("F"))*rr*hhh);
                           if (PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Temp"))==PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Tnastr"))){
                            temp=PM_SafeAsFloat(DataModule2->psiData2->FieldByName("Fn"));
                           }
                           DataModule2->psiDataTemp2->FieldByName("F")->AsFloat=temp;
                           randomize();
                           kk=random(100);
                   rr=kk/5000;

                           temp=PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("R"))+(PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("R"))*rr*hhh);
                           DataModule2->psiDataTemp2->FieldByName("R")->AsFloat=temp;
                            randomize();
                           kk=random(100);
                   rr=kk/5000;
                            if (DataModule2->psiDataTemp->FieldByName("Rb")->AsString!=""){
                           temp=PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Rb"))+(PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Rb"))*rr*hhh);
                           DataModule2->psiDataTemp2->FieldByName("Rb")->AsFloat=temp;
                            randomize();
                           kk=random(100);
                           }
                   rr=kk/5000;
                           //nan/пустое значение FL заменяется на 0 внутри PM_SafeAsFloat;
                           //отдельная проверка строки "nan" (в любом регистре) больше не нужна.
                                temp=PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("FL"))+(PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("FL"))*rr*hhh);
                                   if (PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Temp"))==PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Tnastr"))){
                                            temp=PM_SafeAsFloat(DataModule2->psiData2->FieldByName("Fn"));
                                       }

                           DataModule2->psiDataTemp2->FieldByName("FL")->AsFloat=temp;
                           randomize();
                          kk=random(100);
                   rr=kk/5000;
                           if (DataModule2->psiDataTemp->FieldByName("Mono")->AsString!=""){
                           if (PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Temp"))>=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("TmBegin")) & PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Temp"))<=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("TmEnd"))){
                           temp=PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Mono"))+(PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Mono"))*rr*hhh);
                           DataModule2->psiDataTemp2->FieldByName("Mono")->AsFloat=temp;
                           }
                           }
                           randomize();
                         kk=random(100);
                   rr=kk/5000;
                           temp=PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("C0"))+(PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("C0"))*rr*hhh);
                           DataModule2->psiDataTemp2->FieldByName("C0")->AsFloat=temp;
                           randomize();
                         kk=random(100);
                   rr=kk/5000;
                           temp=PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Cq"))+(PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Cq"))*rr*hhh);
                           DataModule2->psiDataTemp2->FieldByName("Cq")->AsFloat=temp;
                           randomize();
                           kk=random(100);
                   rr=kk/5000;
                           temp=PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Q"))+(PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("Q"))*rr*hhh);
                           DataModule2->psiDataTemp2->FieldByName("Q")->AsFloat=temp;
                           randomize();
                           kk=random(100);
                   rr=kk/5000;
                           temp=PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("L"))+(PM_SafeAsFloat(DataModule2->psiDataTemp->FieldByName("L"))*rr*hhh);
                           DataModule2->psiDataTemp2->FieldByName("L")->AsFloat=temp;
                           DataModule2->psiDataTemp2->Post();

                         }//app
                         DataModule2->psiDataTemp->Next();
                          } //for
                            DataModule2->psiDataTemp2->Active=false;
                            DataModule2->psiDataTemp2->SQL->Clear();
                            DataModule2->psiDataTemp2->SQL->Add("Select * from psidatatemp where Measure_ID='"+Measure_ID+"' and N='"+DataModule2->psiData->FieldByName("N")->AsString+"' ORDER BY Temp");
                            DataModule2->psiDataTemp2->Active=true;
                            DataModule2->psiDataTemp2->First();
                            double FF=0,Rx=0,FFmax=0,FFmin=0,FFptp=0,FFptp_2=0,R=0,Rmax=0,Rmin=0,FT=0,FT1=0,FT2=0,FT3=0,FT4=0,Mono=0,RcRbmax=0;

                            Rmax=0;
                            Rmin=10000;
                            Mono=0;
                            RcRbmax=0;
                            double nom=0;
                            for (int u=0; u<DataModule2->psiDataTemp2->RecordCount;u++){
                            Mono=0;
                             if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Tnastr"))==PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))){
                                   if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="по замеру"){
                                        if (DataModule2->SqlSpec->FieldByName("LoadType")->AsString=="Series" || DataModule2->SqlSpec->FieldByName("LoadType")->AsString=="Saunders(FR)"){
                                            nom=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("F"));

                                          }
                                          else {
                                              nom=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"));

                                          }
                                     }
                                 if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="Fs(Fr)"){
                                    nom=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("F"));

                                 }
                                  else if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="FL"){
                                     nom=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"));

                                 }
                                  else if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="FL0"){
                                      nom=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"));

                                 }
                                 break;
                               }
                             DataModule2->psiDataTemp2->Next();
                            }
                            DataModule2->psiDataTemp2->First();
                             if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="по замеру"){
                                        if (DataModule2->SqlSpec->FieldByName("LoadType")->AsString=="Series" || DataModule2->SqlSpec->FieldByName("LoadType")->AsString=="Saunders(FR)"){
                                            FFmax=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("F"))-nom;
                                            FFmin=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("F"))-nom;
                                          }
                                          else {
                                              FFmax=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"))-nom;
                                            FFmin=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"))-nom;
                                          }
                                     }
                                 if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="Fs(Fr)"){
                                    FFmax=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("F"))-nom;
                                            FFmin=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("F"))-nom;
                                 }
                                  else if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="FL"){
                                      FFmax=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"))-nom;
                                      FFmin=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"))-nom;
                                 }
                                  else if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="FL0"){
                                      FFmax=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"))-nom;
                                      FFmin=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"))-nom;
                                 }
                          for (int y=0; y<DataModule2->psiDataTemp2->RecordCount;y++){

                                    if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="по замеру"){
                                        if (DataModule2->SqlSpec->FieldByName("LoadType")->AsString=="Series" || DataModule2->SqlSpec->FieldByName("LoadType")->AsString=="Saunders(FR)"){
                                            FF=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("F"))-nom;

                                          }
                                          else {
                                              FF=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"))-nom;

                                          }
                                     }
                                 if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="Fs(Fr)"){
                                    FF=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("F"))-nom;

                                 }
                                 else if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="FL"){
                                      FF=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"))-nom;

                                 }
                                 else if (DataModule2->SqlSpec->FieldByName("TCHType")->AsString=="FL0") {
                                    FF=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("FL"))-nom;
                                 }
                                 Rx=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("R"));
                                if (PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))>=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("TmBegin")) & PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))<=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("TmEnd"))){
                                  if (DataModule2->psiDataTemp2->FieldByName("Mono")->AsString!=""){

                                 if (fabs(PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Mono")))>Mono){
                                   if (y>0){
                                     Mono=fabs(PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Mono")));
                                     }
                                 }
                                 
                                 }

                                 else {
                                  Mono=0;
                                  DataModule2->psiData2->FieldByName("Status")->AsString="Незамер." ;
                                 }
                                 }
                                 double RcRb;
                                  if (DataModule2->psiDataTemp2->FieldByName("Rb")->AsString!=""){
                                        if (PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Rb"))>0){
                                               RcRb =PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("R"))/PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Rb"));
                                          }
                                          else {
                                                 RcRb=0;
                                          }
                                 if (RcRb>RcRbmax){
                                     RcRbmax=RcRb;
                                 }
                                 }
                                if (FF>FFmax){
                                 FFmax=FF;

                                }
                                if (FF<FFmin){
                                FFmin=FF;
                                }
                                if (Rx>Rmax){
                                 Rmax=Rx;

                                }
                                if (Rx<Rmin){
                                Rmin=Rx;
                                }
                               
                              if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Tpar"))==PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))){
                                  DataModule2->psiData2->FieldByName("R")->AsFloat=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("R"));
                                  R=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("R"));
                               }
                              if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Tc0"))==PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))){
                                  if (PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("C0"))<0.0001){
                                  DataModule2->psiData2->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("C0"))*1E12;
                                  }
                                  else {
                                   DataModule2->psiData2->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("C0"));

                                  }
                               }
                               if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Tq"))==PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))){

                                  DataModule2->psiData2->FieldByName("Q")->AsFloat=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Q"));
                               }
                               if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Tcq"))==PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))){
                               if (PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Cq"))<0.0001){
                                  DataModule2->psiData2->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Cq"))*1E15;
                                  }
                                  else {

                                  DataModule2->psiData2->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Cq"));
                                  }
                               }
                                if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Lt"))==PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))){
                                  DataModule2->psiData2->FieldByName("L")->AsFloat=PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("L"));
                               }
                                if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("FTxt"))==PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))){
                                  DataModule2->psiData2->FieldByName("FT")->AsFloat=FF;
                               }
                                if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Ft1t"))==PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))){
                                  DataModule2->psiData2->FieldByName("Ft1")->AsFloat=FF;
                               }
                                 if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Ft2t"))==PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))){
                                  DataModule2->psiData2->FieldByName("Ft2")->AsFloat=FF;
                               }
                                 if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Ft3t"))==PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))){
                                  DataModule2->psiData2->FieldByName("Ft3")->AsFloat=FF;
                               }
                                 if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Ft4t"))==PM_SafeAsFloat(DataModule2->psiDataTemp2->FieldByName("Temp"))){
                                  DataModule2->psiData2->FieldByName("Ft4")->AsFloat=FF;
                               }
                             DataModule2->psiDataTemp2->Next();
                          }

                         DataModule2->psiData2->FieldByName("Mono")->AsFloat=Mono;
                          DataModule2->psiData2->FieldByName("Fn")->AsFloat=nom;
                        DataModule2->psiData2->FieldByName("Fmax")->AsFloat=FFmax;
                        DataModule2->psiData2->FieldByName("Fmin")->AsFloat=FFmin;
                         DataModule2->psiData2->FieldByName("Fptp")->AsFloat=FFmax-FFmin;
                        DataModule2->psiData2->FieldByName("Fptp_2")->AsFloat=(FFmax-FFmin)/2;
                         DataModule2->psiData2->FieldByName("Rmax")->AsFloat=Rmax;
                          DataModule2->psiData2->FieldByName("Rmin")->AsFloat=Rmin;
                           DataModule2->psiData2->FieldByName("RcRb")->AsFloat=RcRbmax;

                          if (R==0){

                          DataModule2->psiData2->FieldByName("Status")->AsString="Незамер." ;
                          }
                          if (R!=0){
                            DataModule2->psiData2->FieldByName("RR2")->AsFloat=Rmax/R;
                          }
                          if (Rmin!=0){
                             DataModule2->psiData2->FieldByName("RR3")->AsFloat=R/Rmin;

                          }
                        DataModule2->psiData2->FieldByName("Rmax-Rmin")->AsFloat=Rmax-Rmin;
                        if (fabs(FFmax)>=fabs(FFmin)){

                         DataModule2->psiData2->FieldByName("Fmaxm")->AsFloat=FFmax;
                        }
                        else {
                          DataModule2->psiData2->FieldByName("Fmaxm")->AsFloat=FFmin;
                        }

                         DataModule2->psiData2->Post();
                         Command1->SQL->Clear();
                         Command1->SQL->Add("Update psidatatemp set Fn='"+FloatToStr(nom)+"' where Measure_ID='"+Measure_ID+"' and N='"+DataModule2->psiData->FieldByName("N")->AsString+"'");
                         Command1->Execute();
                 break;
                 }
               //}//**************************************************************

           }
           VrProgressBar1->Position=i+1;
              DataModule2->psiData->Next();
       }
 DataModule2->psiData->Active=false;
 DataModule2->psiDataTemp->Active=false;
 DataModule2->psiData2->Active=false;
 DataModule2->psiDataTemp2->Active=false;
 ActionList1->Actions[0]->Execute();
}
//---------------------------------------------------------------------------



void __fastcall TPMForm::btnDetailClick(TObject *Sender)
{
PMForm->Hide();
PMDetailForm->Show();
}
//---------------------------------------------------------------------------

void __fastcall TPMForm::btnPrintClick(TObject *Sender)
{
/*   AnsiString S,S1,WD;
    AnsiString FieldName;
      bool kl=false;
char WindowsDirectory[MAX_PATH];
GetWindowsDirectory(WindowsDirectory, MAX_PATH);
WD=WindowsDirectory;

        double Fmax,Fmin,Rmax,Rmin,RRmax,RRmin,Qmax,Qmin,C0max,C0min,Cqmax,Cqmin,FTmax,FTmin,SRmax,SRmin,Fmaxmax,Fminmin,Smax,Smin,Mmax,Mmin,Rmaxmax,Rmaxmin;
      double ShMax,ShMin,RR1max,RR1min,Rc_Rbmax,Tminmax,Tminmin,Tmaxmax,Tmaxmin,Fptpmax,Fptpmin,C0_C1max,C0_C1min,Fptp2max,Fptp2min;
      double old1min,old1max,RR2max,RR2min,RR3max,RR3min,FnastrHz,RR4max,RR4min,RR5max,RR5min,Ft1max,Ft1min,Ft2max,Ft2min,old2max,old2min;
      double old3max,old3min,C1_2C0max,C1_2C0min;
      DataModule2->Protokol_Measure_ID->Active=true;
      DataModule2->psiData->Active=true;
                     DataModule2->Protokol_Measure_ID->Append();
                     DataModule2->Protokol_Measure_ID->FieldByName("MSK")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Protokol_Measure_ID->FieldByName("File")->AsString=DataModule2->psiData->FieldByName("File")->AsString;
                     DataModule2->Protokol_Measure_ID->FieldByName("Measure_ID")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Measure_ID"));
                     DataModule2->Protokol_Measure_ID->Post();
                     DataModule2->Protokol_Measure_ID->Last();
                     AnsiString Measure_Protokol_ID=DataModule2->Protokol_Measure_ID->FieldByName("Measure_protokol_ID")->AsString;
       DataModule2->Protokol_Measure_ID->Active=false;
        DataModule2->Protokol_Archive->Active=false;
                     DataModule2->Protokol_Archive->SQL->Clear();
                     DataModule2->Protokol_Archive->SQL->Add("Select * from psi_protokol_archive where Measure_Protokol_ID='"+Measure_Protokol_ID+"'");
                     DataModule2->Protokol_Archive->Active=true;
     S="Select SQL_NO_CACHE * from psidata where ";
     S1="Select SQL_NO_CACHE * from psidatatemp where ";
       if (edtNewMsk->Text!=""){
       S=S+"msk='"+edtNewMsk->Text+"' ";
       S1=S1+"msk='"+edtNewMsk->Text+"' ";
       }

       if (edtAn->Checked){
        S=S+"and Status2='Good' and Status!='Аномал.'";
        S1=S1+"and Status='Pass' and Status1!='Аномал.'";
       }
       if (edt->Checked){
       S=S+"and Status='Годен' ";
       S1=S1+"and Status1='Годен' ";
       }
       if (edtM->ItemIndex!=-1){

        S=S+"and `MSK-M`='"+edtM->Text+"' ";
        S1=S1+"and `MSK-M`='"+edtM->Text+"' ";
       }
     
       S=S+"ORDER BY N";
       S1=S1+"ORDER BY Temp";
//***************************************************************************************************************
    if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){
             Fmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Fmax"));
          }
          if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
               Fmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Fmin"));
             }
           if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("FnastrHZ"))>0){
               FnastrHz=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("FnastrHz"));
             }

           if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
               Rmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Rmax"));
             }
             if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                    Rmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Rmin"));
                    }
            if (DataModule2->SqlSpec->FieldByName("Qmax")->AsString!="no"){
                  Qmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Qmax"));
               }
        if (DataModule2->SqlSpec->FieldByName("Qmin")->AsString!="no"){
             Qmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Qmin"));
             }
          if (DataModule2->SqlSpec->FieldByName("RRmax")->AsString!="no"){
              RRmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RRmax"));
             }
           if (DataModule2->SqlSpec->FieldByName("RRmin")->AsString!="no"){
               RRmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RRmin"));
              }
           if (DataModule2->SqlSpec->FieldByName("Rmaxmax")->AsString!="no"){
              Rmaxmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Rmaxmax"));
             }
           if (DataModule2->SqlSpec->FieldByName("Rmaxmin")->AsString!="no"){
               Rmaxmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Rmaxmin"));
              }
              if (DataModule2->SqlSpec->FieldByName("C0max")->AsString!="no"){
                   C0max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("C0max"));
                  }
               if (DataModule2->SqlSpec->FieldByName("C0min")->AsString!="no"){
                      C0min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("C0min"));
                     }
              if (DataModule2->SqlSpec->FieldByName("Cqmax")->AsString!="no"){
                  Cqmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Cqmax"));
                 }
               if (DataModule2->SqlSpec->FieldByName("Cqmin")->AsString!="no"){
                   Cqmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Cqmin"));
                   }
                if (DataModule2->SqlSpec->FieldByName("FTmax")->AsString!="no"){
                  FTmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("FTmax"));
                 }
               if (DataModule2->SqlSpec->FieldByName("FTmin")->AsString!="no"){
                   FTmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("FTmin"));
                   }

                if (DataModule2->SqlSpec->FieldByName("Rsp2max")->AsString!="no"){
                  SRmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Rsp2max"));
                 }
               if (DataModule2->SqlSpec->FieldByName("Rsp2min")->AsString!="no"){
                   SRmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Rsp2min"));
                   }

                  if (DataModule2->SqlSpec->FieldByName("Fmaxmax")->AsString!="no"){
                  Fmaxmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Fmaxmax"));
                 }
               if (DataModule2->SqlSpec->FieldByName("Fminmin")->AsString!="no"){
                   Fminmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Fminmin"));
                   }
                  if (DataModule2->SqlSpec->FieldByName("Smax")->AsString!="no"){
                  Smax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Smax"));
                 }
               if (DataModule2->SqlSpec->FieldByName("Smin")->AsString!="no"){
                   Smin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Smin"));
                   }
                  if (DataModule2->SqlSpec->FieldByName("Mmax")->AsString!="no"){
                  Mmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Mmax"));
                 }
               if (DataModule2->SqlSpec->FieldByName("Mmin")->AsString!="no"){
                   Mmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Mmin"));
                   }
                 if (DataModule2->SqlSpec->FieldByName("ShMax")->AsString!="no"){
                  ShMax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("ShMax"));
                 }
               if (DataModule2->SqlSpec->FieldByName("ShMin")->AsString!="no"){
                   ShMin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("ShMin"));
                   }
                 if (DataModule2->SqlSpec->FieldByName("RR1max")->AsString!="no"){
                  RR1max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RR1max"));
                 }
               if (DataModule2->SqlSpec->FieldByName("RR1min")->AsString!="no"){
                   RR1min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RR1min"));
                   }

               if (DataModule2->SqlSpec->FieldByName("Rc_Rbmax")->AsString!="no"){
                   Rc_Rbmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Rc_Rbmax"));
                   }
                if (DataModule2->SqlSpec->FieldByName("Tminmax")->AsString!="no"){
                   Tminmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Tminmax"));
                   }
                if (DataModule2->SqlSpec->FieldByName("Tminmin")->AsString!="no"){
                   Tminmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Tminmin"));
                   }
                 if (DataModule2->SqlSpec->FieldByName("Tmaxmax")->AsString!="no"){
                   Tmaxmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Tmaxmax"));
                   }
                if (DataModule2->SqlSpec->FieldByName("Tmaxmin")->AsString!="no"){
                   Tmaxmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Tmaxmin"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("Fptpmax")->AsString!="no"){
                   Fptpmax=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Fptpmax"));
                   }
                if (DataModule2->SqlSpec->FieldByName("Fptpmin")->AsString!="no"){
                   Fptpmin=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Fptpmin"));
                   }
                    if (DataModule2->SqlSpec->FieldByName("Fptp_2max")->AsString!="no"){
                   Fptp2max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Fptp_2max"));
                   }
                if (DataModule2->SqlSpec->FieldByName("Fptp_2min")->AsString!="no"){
                   Fptp2min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Fptp_2min"));
                   }
                 if (DataModule2->SqlSpec->FieldByName("C0_C1max")->AsString!="no"){
                   C0_C1max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("C0_C1max"));
                   }
                if (DataModule2->SqlSpec->FieldByName("C0_C1min")->AsString!="no"){
                   C0_C1min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("C0_C1min"));
                   }
                  if (DataModule2->SqlSpec->FieldByName("RR2max")->AsString!="no"){
                   RR2max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RR2max"));
                   }
                if (DataModule2->SqlSpec->FieldByName("RR2min")->AsString!="no"){
                   RR2min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RR2min"));
                   }
                  if (DataModule2->SqlSpec->FieldByName("RR3max")->AsString!="no"){
                   RR3max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RR3max"));
                   }
                if (DataModule2->SqlSpec->FieldByName("RR3min")->AsString!="no"){
                   RR3min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RR3min"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("RR4max")->AsString!="no"){
                   RR4max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RR4max"));
                   }
                if (DataModule2->SqlSpec->FieldByName("RR4min")->AsString!="no"){
                   RR4min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RR4min"));
                   }
                  if (DataModule2->SqlSpec->FieldByName("RR5max")->AsString!="no"){
                   RR5max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RR5max"));
                   }
                if (DataModule2->SqlSpec->FieldByName("RR5min")->AsString!="no"){
                   RR5min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("RR5min"));
                   }
                if (DataModule2->SqlSpec->FieldByName("Ft1min")->AsString!="no"){
                   Ft1min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Ft1min"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("Ft1max")->AsString!="no"){
                   Ft1max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Ft1max"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("Ft2min")->AsString!="no"){
                   Ft2min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Ft2min"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("Ft2max")->AsString!="no"){
                   Ft2max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("Ft2max"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("old1max")->AsString!="no"){
                   old1max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("old1max"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("old1min")->AsString!="no"){
                   old1min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("old1min"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("old2max")->AsString!="no"){
                   old2max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("old2max"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("old2min")->AsString!="no"){
                   old2min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("old2min"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("old3max")->AsString!="no"){
                   old3max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("old3max"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("old3min")->AsString!="no"){
                   old3min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("old3min"));
                   }
                     if (DataModule2->SqlSpec->FieldByName("C1_2C0max")->AsString!="no"){
                   C1_2C0max=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("C1_2C0max"));
                   }
                   if (DataModule2->SqlSpec->FieldByName("C1_2C0min")->AsString!="no"){
                   C1_2C0min=PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("C1_2C0min"));
                   }
                    DataModule1->DropLianozTable->Execute();
  DataModule1->CreateLianozTable->Execute();
  Lianoz->Open();
//*********************************************************************************************************************

 if (edtProtokol->Text=="Протокол ВП" || edtProtokol->Text=="Протокол ВП(ПСИ)"|| edtProtokol->Text=="Протокол(Этикетка)"){





        DataModule2->Lianoz->Active=true;
        DataModule2->Lianoz->First();
        DataModule2->dopuski->Active=false;
        DataModule2->dopuski->SQL->Clear();
        DataModule2->TU->Active=false;
        DataModule2->TU->SQL->Clear();
        DataModule2->TU->SQL->Add("Select SQL_NO_CACHE * from tu where TUName='"+DataModule2->SqlSpec->FieldByName("TU")->AsString+"'");
        DataModule2->TU->Active=true;
        DataModule2->dopuski->SQL->Add("Select SQL_NO_CACHE * from dopuski where TUID='"+DataModule2->TU->FieldByName("TUIndex")->AsString+"'");
        DataModule2->dopuski->Active=true;
        int h=DataModule2->Lianoz->RecordCount;

       DataModule2->psiData->Active=false;
       DataModule2->psiData->SQL->Clear();
       DataModule2->psiData->SQL->Add(S);
       DataModule2->psiData->Active=true;
       DataModule2->psiData->First();
       for (int i=0;i<DataModule2->psiData->RecordCount;i++){
                  kl=false;
          if (edtProtokol->Text=="Протокол ВП" || edtProtokol->Text=="Протокол(Этикетка)"){
                               if (DataModule2->SqlSpec->FieldByName("Ft")->AsString=="True" || DataModule2->SqlSpec->FieldByName("Ftgk")->AsString=="True"){
                  if (DataModule2->SqlSpec->FieldByName("Ftgk")->AsString=="False"){
                           if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){

                                                  if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))>Fmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF"))){
                                                      kl=true;
                                                  }

                                             }
                          if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
                                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))<Fmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF"))){
                                       kl=true;
                                  }
                            }
                     }
                     else {
                           if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){

                                                  if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"))>FnastrHz-FnastrHz*PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFtgk"))/100){
                                                      kl=true;
                                                  }

                                             }
                          if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
                                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"))<-FnastrHz+FnastrHz*PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFtgk"))/100){
                                       kl=true;
                                  }
                            }



                     }
                 }
                  if (DataModule2->SqlSpec->FieldByName("FtVP")->AsString=="True"){
                           if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){

                                                  if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))>Fmax-fabs(Fmax)*PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF_P"))/100){
                                                      kl=true;
                                                  }

                                             }
                          if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
                                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))<Fmin+fabs(Fmin)*PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF_P"))/100){
                                       kl=true;
                                  }
                            }
                     }
            if (DataModule2->SqlSpec->FieldByName("R")->AsString=="True" & DataModule2->SqlSpec->FieldByName("Rtgk")->AsString!="True"){
                  if (DataModule2->SqlSpec->FieldByName("Rtgk")->AsString!="False"){
             if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>Rmax-Rmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskR"))/100)){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))<Rmin+Rmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskR"))/100)){
                                    kl=true;
                              }
                  }

               }
               else if(DataModule2->SqlSpec->FieldByName("Rtgk")->AsString=="True") {
                    if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
                   if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"))>Rmax-Rmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRtgk"))/100)){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"))<Rmin+Rmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRtgk"))/100)){
                                    kl=true;
                              }
                  }


               }
           }
               if (DataModule2->SqlSpec->FieldByName("Smax")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))>Smax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSlope"))){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Smin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))<Smin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSlope"))){
                                    kl=true;
                              }
                  }


              if (DataModule2->SqlSpec->FieldByName("Qmin")->AsString!="no"){
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))<Qmin+Qmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskQ"))/100)){
                               kl=true;
                              }
                }
               if (DataModule2->SqlSpec->FieldByName("Qmax")->AsString!="no"){
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))>Qmax-Qmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskQ"))/100)){
                               kl=true;
                              }
                }
                if (DataModule2->SqlSpec->FieldByName("C0max")->AsString!="no"){
                            if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))>C0max-C0max*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskC0"))/100)){
                                kl=true;
                               }
                   }

                  if (DataModule2->SqlSpec->FieldByName("C0min")->AsString!="no"){
                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))<C0min+C0min*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskC0"))/100)){
                                             kl=true;
                                         }
                     }
                if (DataModule2->SqlSpec->FieldByName("Cqmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))>(Cqmax-Cqmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskCq"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Cqmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))<(Cqmin+Cqmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskCq"))/100))){
                                    kl=true;
                              }
                      }

                 if (DataModule2->SqlSpec->FieldByName("FTmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))>(FTmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFT")))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("FTmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))<(FTmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFT")))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Rsp1")->AsString=="True"){
                 if (DataModule2->SqlSpec->FieldByName("Rsp1max")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))>(SRmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSR")))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Rsp1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))<(SRmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSR")))){
                                    kl=true;
                              }
                      }
                    }
                    if (DataModule2->SqlSpec->FieldByName("Fmaxmax")->AsString!="no"){
                              if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))>0){
                                          if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))>(Fmaxmax-Fmaxmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))/100))){
                                              kl=true;
                                            }
                                }
                               if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real"))>0){
                                  if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))>(Fmaxmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real")))){
                                              kl=true;
                                            }
                               }

                   }
               if (DataModule2->SqlSpec->FieldByName("Fminmin")->AsString!="no"){
                       if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))>0){
                              if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))<(Fminmin+Fminmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))/100))){
                                    kl=true;
                              }
                           }
                        if (PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real"))>0){
                              if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))<(Fminmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real")))){
                                    kl=true;
                              }
                           }

                      }

                   if (DataModule2->SqlSpec->FieldByName("RRmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))>(RRmax-RRmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRR"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("RRmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))<(RRmin+RRmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRR"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Rmaxmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))>(Rmaxmax-Rmaxmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRmax"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Rmaxmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))<(Rmaxmin+Rmaxmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRmax"))/100))){
                                    kl=true;
                              }
                      }
                 if (DataModule2->SqlSpec->FieldByName("Mmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))>Mmax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Mmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))<Mmin){
                                    kl=true;
                              }
                      }

                 if (DataModule2->SqlSpec->FieldByName("ShMax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))>ShMax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("ShMin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))<ShMin){
                                    kl=true;
                              }
                      }
                  if (DataModule2->SqlSpec->FieldByName("RR1max")->AsString!="no"){
                                          //if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>RR1max){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))>RR1max){

                                              kl=true;
                                            }
                   }
                if (DataModule2->SqlSpec->FieldByName("RR1min")->AsString!="no"){
                                          //if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))<RR1min){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))<RR1min){
                                              kl=true;
                                            }
                   }
                  if (DataModule2->SqlSpec->FieldByName("Rc_Rbmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"))>Rc_Rbmax){
                                    kl=true;
                              }
                      }
                  if (DataModule2->SqlSpec->FieldByName("Tminmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))<Tminmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Tminmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))>Tminmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("Tmaxmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))<Tmaxmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Tmaxmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))>Tmaxmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("Fptpmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))<(Fptpmin+Fptpmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Fptpmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))>(Fptpmax-Fptpmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("Fptp_2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))<(Fptp2min+Fptp2min*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Fptp_2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))>(Fptp2max-Fptp2max*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("C0_C1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))<C0_C1min){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("C0_C1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))>C0_C1max){
                                    kl=true;
                              }
                      }
                      if (DataModule2->SqlSpec->FieldByName("old1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old1"))<old1min){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("old1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old1"))>old1max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>RR2max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))<RR2min){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("RR3max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))>RR3max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR3min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))<RR3min){
                                    kl=true;
                              }
                      }

                         if (DataModule2->SqlSpec->FieldByName("RR4max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>RR4max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR4min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))<RR4min){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("RR5max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))>RR5max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR5min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))<RR5min){
                                    kl=true;
                              }
                      }
                      if (DataModule2->SqlSpec->FieldByName("Ft1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))<Ft1min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))>Ft1max){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("Ft2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))<Ft2min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))>Ft2max){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("C1_2C0min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C1_2C0"))<C1_2C0min){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("C1_2C0max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C1_2C0"))>C1_2C0max){
                                    kl=true;
                              }
                      }

           }
           else {
                     if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no" & DataModule2->SqlSpec->FieldByName("Ft")->AsString=="True"){

                                                  if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))>Fmax){
                                                      kl=true;
                                                  }

                                             }
                if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no" & DataModule2->SqlSpec->FieldByName("Ft")->AsString=="True"){
                                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))<Fmin){
                                       kl=true;
                                  }
                   }
             if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>Rmax){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))<Rmin){
                                    kl=true;
                              }
                  }
               if (DataModule2->SqlSpec->FieldByName("Smax")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))>Smax){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Smin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))<Smin){
                                    kl=true;
                              }
                  }


              if (DataModule2->SqlSpec->FieldByName("Qmin")->AsString!="no"){
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))<Qmin){
                               kl=true;
                              }
                }
               if (DataModule2->SqlSpec->FieldByName("Qmax")->AsString!="no"){
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))>Qmax){
                               kl=true;
                              }
                }
                if (DataModule2->SqlSpec->FieldByName("C0max")->AsString!="no"){
                            if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))>C0max){
                                kl=true;
                               }
                   }

                  if (DataModule2->SqlSpec->FieldByName("C0min")->AsString!="no"){
                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))<C0min){
                                             kl=true;
                                         }
                     }
                if (DataModule2->SqlSpec->FieldByName("Cqmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))>Cqmax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Cqmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))<Cqmin){
                                    kl=true;
                              }
                      }

                 if (DataModule2->SqlSpec->FieldByName("FTmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))>FTmax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("FTmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))<FTmin){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Rsp1")->AsString=="True"){
                 if (DataModule2->SqlSpec->FieldByName("Rsp1max")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))>SRmax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Rsp1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))<SRmin){
                                    kl=true;
                              }
                      }
                  }
                    if (DataModule2->SqlSpec->FieldByName("Fmaxmax")->AsString!="no"){
                                          if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))>Fmaxmax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Fminmin")->AsString!="no"){
                              if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))<Fminmin){
                                    kl=true;
                              }
                      }

                   if (DataModule2->SqlSpec->FieldByName("RRmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))>RRmax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("RRmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))<RRmin){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Rmaxmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))>Rmaxmax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Rmaxmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))<Rmaxmin){
                                    kl=true;
                              }
                      }
                 if (DataModule2->SqlSpec->FieldByName("Mmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))>Mmax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Mmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))<Mmin){
                                    kl=true;
                              }
                      }

                 if (DataModule2->SqlSpec->FieldByName("ShMax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))>ShMax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("ShMin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))<ShMin){
                                    kl=true;
                              }
                      }
                  if (DataModule2->SqlSpec->FieldByName("RR1max")->AsString!="no"){

                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))>RR1max){

                                              kl=true;
                                            }
                   }
                if (DataModule2->SqlSpec->FieldByName("RR1min")->AsString!="no"){

                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))<RR1min){
                                              kl=true;
                                            }
                   }
                  if (DataModule2->SqlSpec->FieldByName("Rc_Rbmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"))>Rc_Rbmax){
                                    kl=true;
                              }
                      }
                  if (DataModule2->SqlSpec->FieldByName("Tminmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))<Tminmin){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Tminmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))>Tminmax){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("Tmaxmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))<Tmaxmin){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Tmaxmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))>Tmaxmax){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("Fptpmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))<Fptpmin){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Fptpmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))>Fptpmax){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("Fptp_2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))<Fptp2min){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Fptp_2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))>Fptp2max){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("C0_C1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))<C0_C1min){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("C0_C1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))>C0_C1max){
                                    kl=true;
                              }
                      }
                      if (DataModule2->SqlSpec->FieldByName("old1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old1"))<old1min){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("old1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old1"))>old1max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>RR2max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))<RR2min){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("RR3max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))>RR3max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR3min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))<RR3min){
                                    kl=true;
                              }
                      }

                           if (DataModule2->SqlSpec->FieldByName("RR4max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>RR4max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR4min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))<RR4min){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("RR5max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))>RR5max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR5min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))<RR5min){
                                    kl=true;
                              }
                      }
                        if (DataModule2->SqlSpec->FieldByName("Ft1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))<Ft1min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))>Ft1max){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("Ft2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))<Ft2min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))>Ft2max){
                                    kl=true;
                              }
                      }
                      if (DataModule2->SqlSpec->FieldByName("C1_2C0min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C1_2C0"))<C1_2C0min){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("C1_2C0max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C1_2C0"))>C1_2C0max){
                                    kl=true;
                              }
                      }


           }
            if (kl==false){
                     for (int l=0; l<PMNameForm->viewNumber->Count; l++){
                            if (PMNameForm->viewNumber->Items->Strings[l]==DataModule2->psiData->FieldByName("N")->AsString){
                                if (PMNameForm->viewNumber->ItemState[l]!=0){
                                    kl=false;
                                    break;
                             }
                            }
                            else {
                             kl=true;
                            }
                     }
                 }

            if (!kl){

                     DataModule2->Protokol_Archive->Append();
                      DataModule2->Protokol_Archive->FieldByName("ProtokolType_ID")->AsString="1";
                     DataModule2->Protokol_Archive->FieldByName("N")->AsString=DataModule2->psiData->FieldByName("N")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("File")->AsString=DataModule2->psiData->FieldByName("File")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("F")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"));
                     DataModule2->Protokol_Archive->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"));
                     DataModule2->Protokol_Archive->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"));
                     DataModule2->Protokol_Archive->FieldByName("Q")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"));
                     DataModule2->Protokol_Archive->FieldByName("RR")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"));
                     DataModule2->Protokol_Archive->FieldByName("R")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                     DataModule2->Protokol_Archive->FieldByName("IT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"));
                     DataModule2->Protokol_Archive->FieldByName("FT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"));
                     DataModule2->Protokol_Archive->FieldByName("Measure_ID")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Measure_ID"));
                     DataModule2->Protokol_Archive->FieldByName("Measure_Protokol_ID")->AsString=Measure_Protokol_ID;
                     DataModule2->Protokol_Archive->FieldByName("Rmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"));
                     DataModule2->Protokol_Archive->FieldByName("C1_2C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C1_2C0"));
                     DataModule2->Protokol_Archive->FieldByName("Tmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"));
                     DataModule2->Protokol_Archive->FieldByName("Mono")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"));
                     DataModule2->Protokol_Archive->FieldByName("Spur")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"));
                     DataModule2->Protokol_Archive->FieldByName("Slope")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"));
                     DataModule2->Protokol_Archive->FieldByName("Shum")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"));
                      if(DataModule2->SqlSpec->FieldByName("Fptp_2")->AsString=="True"){
                      DataModule2->Protokol_Archive->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"));
                      }
                      else {
                     DataModule2->Protokol_Archive->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"));
                     }
                     DataModule2->Protokol_Archive->FieldByName("L")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("L"));
                     DataModule2->Protokol_Archive->FieldByName("Rc_Rb")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"));
                     DataModule2->Protokol_Archive->FieldByName("Ft1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"));
                     DataModule2->Protokol_Archive->FieldByName("Ft2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"));
                     DataModule2->Protokol_Archive->FieldByName("Tmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"));
                     DataModule2->Protokol_Archive->FieldByName("Ftgk")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"));
                     DataModule2->Protokol_Archive->FieldByName("Rtgk")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"));
                     DataModule2->Protokol_Archive->FieldByName("Fmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmax"));
                     DataModule2->Protokol_Archive->FieldByName("Fmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmin"));
                     DataModule2->Protokol_Archive->FieldByName("Fmaxm")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"));
                     DataModule2->Protokol_Archive->FieldByName("Spc")->AsString=DataModule2->psiData->FieldByName("Spc")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("Operator")->AsString=DataModule2->psiData->FieldByName("Operator")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("Msk")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("intervalfg")->AsString=DataModule2->psiData->FieldByName("intervalgf")->AsString;
                     //DataModule2->Lianoz->FieldByName("RR1")->AsString=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                      if (DataModule2->SqlSpec->FieldByName("RR3")->AsString=="True" & DataModule2->SqlSpec->FieldByName("RR2")->AsString=="True"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))){
                                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                                }
                              else {
                                   DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                              }

                     }
                     else if(DataModule2->SqlSpec->FieldByName("RR4")->AsString=="True" || DataModule2->SqlSpec->FieldByName("RR5")->AsString=="True") {
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))){
                                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                                }
                              else {
                                   DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                              }

                         }
                     else {
                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"));

                     }
                      DataModule2->Protokol_Archive->FieldByName("RR2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                     DataModule2->Protokol_Archive->FieldByName("RR3")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                     DataModule2->Protokol_Archive->FieldByName("RR4")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                     DataModule2->Protokol_Archive->FieldByName("RR5")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                     DataModule2->Protokol_Archive->FieldByName("C0_C1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"));
                      DataModule2->Protokol_Archive->FieldByName("Old")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old"));
                     DataModule2->Protokol_Archive->Post();




                     DataModule2->Lianoz->Append();
                     DataModule2->Lianoz->FieldByName("N")->AsString=DataModule2->psiData->FieldByName("N")->AsString;
                     DataModule2->Lianoz->FieldByName("F")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"));
                     DataModule2->Lianoz->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"));
                     DataModule2->Lianoz->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"));
                     DataModule2->Lianoz->FieldByName("Q")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"));
                     DataModule2->Lianoz->FieldByName("RR")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"));
                     DataModule2->Lianoz->FieldByName("R")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                     DataModule2->Lianoz->FieldByName("FT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"));
                     DataModule2->Lianoz->FieldByName("Ft1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"));
                     DataModule2->Lianoz->FieldByName("IT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"));
                     DataModule2->Lianoz->FieldByName("Ft2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"));
                     DataModule2->Lianoz->FieldByName("Measure_ID")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Measure_ID"));
                     DataModule2->Lianoz->FieldByName("Measure_Protokol_ID")->AsString=Measure_Protokol_ID;
                     DataModule2->Lianoz->FieldByName("PMI")->AsString=DataModule2->psiData->FieldByName("PMI")->AsString;
                     DataModule2->Lianoz->FieldByName("Rmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"));
                     DataModule2->Lianoz->FieldByName("Tmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"));
                     DataModule2->Lianoz->FieldByName("Mono")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"));
                     DataModule2->Lianoz->FieldByName("Spur")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"));
                     DataModule2->Lianoz->FieldByName("Slope")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"));
                     DataModule2->Lianoz->FieldByName("Shum")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"));
                      if(DataModule2->SqlSpec->FieldByName("Fptp_2")->AsString=="True"){
                      DataModule2->Lianoz->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"));
                      }
                      else {
                     DataModule2->Lianoz->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"));
                     }
                     DataModule2->Lianoz->FieldByName("L")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("L"));
                     DataModule2->Lianoz->FieldByName("Rc_Rb")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"));
                     DataModule2->Lianoz->FieldByName("Tmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"));
                     DataModule2->Lianoz->FieldByName("Fmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmax"));
                     DataModule2->Lianoz->FieldByName("Ftgk")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"));
                     DataModule2->Lianoz->FieldByName("Rtgk")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"));
                     DataModule2->Lianoz->FieldByName("C1_2C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C1_2C0"));
                     DataModule2->Lianoz->FieldByName("Fmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmin"));
                     DataModule2->Lianoz->FieldByName("Fmaxm")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"));
                     DataModule2->Lianoz->FieldByName("Spc")->AsString=DataModule2->psiData->FieldByName("Spc")->AsString;
                     DataModule2->Lianoz->FieldByName("Operator")->AsString=DataModule2->psiData->FieldByName("Operator")->AsString;
                     DataModule2->Lianoz->FieldByName("Msk")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Lianoz->FieldByName("intervalfg")->AsString=DataModule2->psiData->FieldByName("intervalgf")->AsString;
                     //DataModule2->Lianoz->FieldByName("RR1")->AsString=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                      if (DataModule2->SqlSpec->FieldByName("RR3")->AsString=="True" & DataModule2->SqlSpec->FieldByName("RR2")->AsString=="True"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))){
                                      DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                                }
                              else {
                                   DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                              }

                     }
                     else if(DataModule2->SqlSpec->FieldByName("RR4")->AsString=="True" || DataModule2->SqlSpec->FieldByName("RR5")->AsString=="True") {
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))){
                                      DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                                }
                              else {
                                   DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                              }

                         }
                     else {
                      DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"));

                     }
                     DataModule2->Lianoz->FieldByName("C0_C1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"));
                      DataModule2->Lianoz->FieldByName("Old")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old"));
                     DataModule2->Lianoz->Post();
                    }
             DataModule2->psiData->Next();
         }


        DataModule2->Print->Active=true;
        DataModule2->Print->First();
        for (int i=0;i<DataModule2->Print->RecordCount;i++){
                if (DataModule2->Print->FieldByName("ID")->AsString==DataModule2->SqlSpec->FieldByName("PrintProfile")->AsString){
                      break;
                    }
               DataModule2->Print->Next();
           }
           WD=DataModule1->Options->FieldByName("ReportDir")->AsString;

          Protokol_Data->Protokol_Types->Active=true;
          Protokol_Data->Protokol_Types->First();
           if (DataModule2->Lianoz->FieldByName("PMI")->AsString=="True" & edtProtokol->Text=="Протокол(Этикетка)"){
                    FieldName="VP-RK(ETK)PMI";
                    }
          for (int hh=0; hh<Protokol_Data->Protokol_Types->RecordCount;hh++){
                  if (Protokol_Data->Protokol_Types->FieldByName("Name")->AsString==edtProtokol->Text){
                    FieldName=Protokol_Data->Protokol_Types->FieldByName("Print_Field")->AsString;
                   break;
                  }
             Protokol_Data->Protokol_Types->Next();
          }
          Protokol_Data->Protokol_Types->Active=false;
          DataModule2->Print_Files->Active=true;
           DataModule2->Print_Files->First();
           for (int i=0; i<DataModule2->Print_Files->RecordCount; i++){
               if (DataModule2->Print->FieldByName(FieldName)->AsString==DataModule2->Print_Files->FieldByName("Name")->AsString) {
                  break;
               }
            DataModule2->Print_Files->Next();
           }

          TStream *FStream;
          FStream=DataModule2->Print_Files->CreateBlobStream(DataModule2->Print_Files->FieldByName("File"),bmRead);
          frxReport1->LoadFromStream(FStream);
          DataModule2->Print_Files->Active=false;
 }

 if (edtProtokol->Text=="Протокол ОТК"){



           DataModule2->psiData->Active=false;
           DataModule2->psiData->SQL->Clear();
           DataModule2->psiData->SQL->Add(S);
           DataModule2->psiData->Active=true;
           DataModule2->psiData->First();
           DataModule2->psiData->RecordCount;
           DataModule2->Print->Active=true;
             DataModule1->DropStatTable->SQL->Clear();
DataModule1->DropStatTable->SQL->Add("Drop Table IF EXISTS  `Psi_stat_"+DataModule1->Dostup->FieldByName("ID")->AsString+"`");
DataModule1->DropStatTable->Execute();

DataModule2->Parameters->Active=true;
DataModule2->Parameters->First();
DataModule1->CreateStatTable->SQL->Clear();
DataModule1->CreateStatTable->SQL->Add("CREATE TABLE `Psi_stat_"+DataModule1->Dostup->FieldByName("ID")->AsString+"`");
DataModule1->CreateStatTable->SQL->Add("(`ID` int(11) NOT NULL auto_increment,`Measure_ID` int(11) default NULL,");
                for (int i=0; i<DataModule2->Parameters->RecordCount; i++){
                        if (DataModule2->SqlSpec->FieldByName(DataModule2->Parameters->FieldByName("Parametr_Spc_Field")->AsString)->AsString=="True"){
                          AnsiString P_Name=DataModule2->Parameters->FieldByName("Parametr_Name")->AsString;
                          DataModule1->CreateStatTable->SQL->Add("`"+P_Name+"_AVG_A` double(15,3) default NULL,");
                          DataModule1->CreateStatTable->SQL->Add("`"+P_Name+"_Max_A` double(15,3) default NULL,");
                          DataModule1->CreateStatTable->SQL->Add("`"+P_Name+"_Min_A` double(15,3) default NULL,");
                           DataModule1->CreateStatTable->SQL->Add("`"+P_Name+"_ST_DEV_A` double(15,3) default NULL,");
                          DataModule1->CreateStatTable->SQL->Add("`"+P_Name+"_CPK` double(15,3) default NULL,");
                           }
                        DataModule2->Parameters->Next();
                     }
DataModule1->CreateStatTable->SQL->Add("   PRIMARY KEY  (`ID`),  UNIQUE KEY `ID` USING BTREE (`ID`)) ENGINE=MEMORY DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci;");
DataModule1->CreateStatTable->Execute();

DataModule1->psi_stat_1->Active=false;
DataModule1->psi_stat_1->SQL->Clear();
DataModule1->psi_stat_1->SQL->Add("Select * from `Psi_stat_"+DataModule1->Dostup->FieldByName("ID")->AsString+"`");
DataModule1->psi_stat_1->Active=true;
DataModule1->psi_stat_1->Append();
DataModule1->psi_stat_1->FieldByName("Measure_ID")->AsString=DataModule2->psiData->FieldByName("Measure_ID")->AsString;

        DataModule2->Statistika->Active=false;
        DataModule2->Statistika->SQL->Clear();
        DataModule2->Statistika->SQL->Add("Select * from psi_statistika where Measure_ID='"+DataModule2->psiData->FieldByName("Measure_ID")->AsString+"'");
        DataModule2->Statistika->Active=true;
        DataModule2->Statistika->First();
 for (int i=0; i<DataModule2->Statistika->RecordCount; i++){
            DataModule2->Parameters->First();
          for (int j=0; j<DataModule2->Parameters->RecordCount; j++){
              if (DataModule2->Parameters->FieldByName("ID")->AsString==DataModule2->Statistika->FieldByName("Parametr_ID")->AsString){
               AnsiString PP_name=DataModule2->Parameters->FieldByName("Parametr_Name")->AsString;
               if (DataModule2->SqlSpec->FieldByName(DataModule2->Parameters->FieldByName("Parametr_Spc_Field")->AsString)->AsString=="True"){
               DataModule1->psi_stat_1->FieldByName(PP_name+"_AVG_A")->AsString=DataModule2->Statistika->FieldByName("AVG_A")->AsString;
               DataModule1->psi_stat_1->FieldByName(PP_name+"_Max_A")->AsString=DataModule2->Statistika->FieldByName("Max_A")->AsString;
               DataModule1->psi_stat_1->FieldByName(PP_name+"_Min_A")->AsString=DataModule2->Statistika->FieldByName("Min_A")->AsString;
               DataModule1->psi_stat_1->FieldByName(PP_name+"_ST_DEV_A")->AsString=DataModule2->Statistika->FieldByName("STDEV_A")->AsString;
               DataModule1->psi_stat_1->FieldByName(PP_name+"_CPK")->AsString=DataModule2->Statistika->FieldByName("CPK")->AsString;
               }
               break;
              }
              DataModule2->Parameters->Next();
          }

       DataModule2->Statistika->Next();
 }
DataModule1->psi_stat_1->Post();
        DataModule2->Print->First();
        for (int i=0;i<DataModule2->Print->RecordCount;i++){
                if (DataModule2->Print->FieldByName("ID")->AsString==DataModule2->SqlSpec->FieldByName("PrintProfile")->AsString){
                      break;
                    }
               DataModule2->Print->Next();
           }
           WD=DataModule1->Options->FieldByName("ReportDir")->AsString;
           Protokol_Data->Protokol_Types->Active=true;
          Protokol_Data->Protokol_Types->First();
          for (int hh=0; hh<Protokol_Data->Protokol_Types->RecordCount;hh++){
                  if (Protokol_Data->Protokol_Types->FieldByName("Name")->AsString==edtProtokol->Text){
                    FieldName=Protokol_Data->Protokol_Types->FieldByName("Print_Field")->AsString;
                   break;
                  }
             Protokol_Data->Protokol_Types->Next();
          }
          Protokol_Data->Protokol_Types->Active=false;
          DataModule2->Print_Files->Active=true;
           DataModule2->Print_Files->First();
           for (int i=0; i<DataModule2->Print_Files->RecordCount; i++){
               if (DataModule2->Print->FieldByName(FieldName)->AsString==DataModule2->Print_Files->FieldByName("Name")->AsString) {
                  break;
               }
            DataModule2->Print_Files->Next();
           }

          TStream *FStream;
          FStream=DataModule2->Print_Files->CreateBlobStream(DataModule2->Print_Files->FieldByName("File"),bmRead);
          frxReport1->LoadFromStream(FStream);
          DataModule2->Print_Files->Active=false;
                }
  if (edtProtokol->Text=="Протокол измерений"){



           DataModule2->psiData->Active=false;
           DataModule2->psiData->SQL->Clear();
           DataModule2->psiData->SQL->Add(S);
           DataModule2->psiData->Active=true;
           DataModule2->psiData->First();
           DataModule2->psiData->RecordCount;
           DataModule2->Print->Active=true;
             DataModule1->DropStatTable->SQL->Clear();
DataModule1->DropStatTable->SQL->Add("Drop Table IF EXISTS  `Psi_stat_"+DataModule1->Dostup->FieldByName("ID")->AsString+"`");
DataModule1->DropStatTable->Execute();

DataModule2->Parameters->Active=true;
DataModule2->Parameters->First();
DataModule1->CreateStatTable->SQL->Clear();
DataModule1->CreateStatTable->SQL->Add("CREATE TABLE `Psi_stat_"+DataModule1->Dostup->FieldByName("ID")->AsString+"`");
DataModule1->CreateStatTable->SQL->Add("(`ID` int(11) NOT NULL auto_increment,`Measure_ID` int(11) default NULL,");
                for (int i=0; i<DataModule2->Parameters->RecordCount; i++){
                        if (DataModule2->SqlSpec->FieldByName(DataModule2->Parameters->FieldByName("Parametr_Spc_Field")->AsString)->AsString=="True"){
                          AnsiString P_Name=DataModule2->Parameters->FieldByName("Parametr_Name")->AsString;
                          DataModule1->CreateStatTable->SQL->Add("`"+P_Name+"_AVG_A` double(15,3) default NULL,");
                          DataModule1->CreateStatTable->SQL->Add("`"+P_Name+"_Max_A` double(15,3) default NULL,");
                          DataModule1->CreateStatTable->SQL->Add("`"+P_Name+"_Min_A` double(15,3) default NULL,");
                           DataModule1->CreateStatTable->SQL->Add("`"+P_Name+"_ST_DEV_A` double(15,3) default NULL,");
                          DataModule1->CreateStatTable->SQL->Add("`"+P_Name+"_CPK` double(15,3) default NULL,");
                           }
                        DataModule2->Parameters->Next();
                     }
DataModule1->CreateStatTable->SQL->Add("   PRIMARY KEY  (`ID`),  UNIQUE KEY `ID` USING BTREE (`ID`)) ENGINE=MEMORY DEFAULT CHARSET=utf8 COLLATE=utf8_unicode_ci;");
DataModule1->CreateStatTable->Execute();

DataModule1->psi_stat_1->Active=false;
DataModule1->psi_stat_1->SQL->Clear();
DataModule1->psi_stat_1->SQL->Add("Select * from `Psi_stat_"+DataModule1->Dostup->FieldByName("ID")->AsString+"`");
DataModule1->psi_stat_1->Active=true;
DataModule1->psi_stat_1->Append();
DataModule1->psi_stat_1->FieldByName("Measure_ID")->AsString=DataModule2->psiData->FieldByName("Measure_ID")->AsString;

        DataModule2->Statistika->Active=false;
        DataModule2->Statistika->SQL->Clear();
        DataModule2->Statistika->SQL->Add("Select * from psi_statistika where Measure_ID='"+DataModule2->psiData->FieldByName("Measure_ID")->AsString+"'");
        DataModule2->Statistika->Active=true;
        DataModule2->Statistika->First();
 for (int i=0; i<DataModule2->Statistika->RecordCount; i++){
            DataModule2->Parameters->First();
          for (int j=0; j<DataModule2->Parameters->RecordCount; j++){
              if (DataModule2->Parameters->FieldByName("ID")->AsString==DataModule2->Statistika->FieldByName("Parametr_ID")->AsString){
               AnsiString PP_name=DataModule2->Parameters->FieldByName("Parametr_Name")->AsString;
               if (DataModule2->SqlSpec->FieldByName(DataModule2->Parameters->FieldByName("Parametr_Spc_Field")->AsString)->AsString=="True"){
               DataModule1->psi_stat_1->FieldByName(PP_name+"_AVG_A")->AsString=DataModule2->Statistika->FieldByName("AVG_A")->AsString;
               DataModule1->psi_stat_1->FieldByName(PP_name+"_Max_A")->AsString=DataModule2->Statistika->FieldByName("Max_A")->AsString;
               DataModule1->psi_stat_1->FieldByName(PP_name+"_Min_A")->AsString=DataModule2->Statistika->FieldByName("Min_A")->AsString;
               DataModule1->psi_stat_1->FieldByName(PP_name+"_ST_DEV_A")->AsString=DataModule2->Statistika->FieldByName("STDEV_A")->AsString;
               DataModule1->psi_stat_1->FieldByName(PP_name+"_CPK")->AsString=DataModule2->Statistika->FieldByName("CPK")->AsString;
               }
               break;
              }
              DataModule2->Parameters->Next();
          }

       DataModule2->Statistika->Next();
 }
DataModule1->psi_stat_1->Post();
        DataModule2->Print->First();
        for (int i=0;i<DataModule2->Print->RecordCount;i++){
                if (DataModule2->Print->FieldByName("ID")->AsString==DataModule2->SqlSpec->FieldByName("PrintProfile")->AsString){
                      break;
                    }
               DataModule2->Print->Next();
           }
           WD=DataModule1->Options->FieldByName("ReportDir")->AsString;
           Protokol_Data->Protokol_Types->Active=true;
          Protokol_Data->Protokol_Types->First();
          for (int hh=0; hh<Protokol_Data->Protokol_Types->RecordCount;hh++){
                  if (Protokol_Data->Protokol_Types->FieldByName("Name")->AsString==edtProtokol->Text){
                    FieldName=Protokol_Data->Protokol_Types->FieldByName("Print_Field")->AsString;
                   break;
                  }
             Protokol_Data->Protokol_Types->Next();
          }
          Protokol_Data->Protokol_Types->Active=false;
          DataModule2->Print_Files->Active=true;
           DataModule2->Print_Files->First();
           for (int i=0; i<DataModule2->Print_Files->RecordCount; i++){
               if (DataModule2->Print->FieldByName(FieldName)->AsString==DataModule2->Print_Files->FieldByName("Name")->AsString) {
                  break;
               }
            DataModule2->Print_Files->Next();
           }

          TStream *FStream;
          FStream=DataModule2->Print_Files->CreateBlobStream(DataModule2->Print_Files->FieldByName("File"),bmRead);
          frxReport1->LoadFromStream(FStream);
          DataModule2->Print_Files->Active=false;
                }
 if (edtProtokol->Text=="Протокол ВП без запаса"){

      DataModule2->psiData->Active=false;
      DataModule2->psiData->SQL->Clear();
        DataModule2->Lianoz->Active=true;
        DataModule2->Lianoz->First();
                    DataModule2->dopuski->Active=false;
        DataModule2->dopuski->SQL->Clear();
        DataModule2->TU->Active=false;
        DataModule2->TU->SQL->Clear();
        DataModule2->TU->SQL->Add("Select SQL_NO_CACHE * from tu where TUName='"+DataModule2->SqlSpec->FieldByName("TU")->AsString+"'");
        DataModule2->TU->Active=true;
        DataModule2->dopuski->SQL->Add("Select SQL_NO_CACHE * from dopuski where TUID='"+DataModule2->TU->FieldByName("TUIndex")->AsString+"'");
        DataModule2->dopuski->Active=true;

       DataModule2->psiData->SQL->Add(S);
       DataModule2->psiData->Active=true;
       DataModule2->psiData->First();
       for (int i=0;i<DataModule2->psiData->RecordCount;i++){
                kl=false;

              if (PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))*PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))*PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))>0)
                         {
                            if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){
                                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))>(Fmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF"))) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))<Fmax){
                                                    kl=true;
                                          }
                             }

                           if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
                                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))<(Fmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF"))) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))>Fmin ){
                                                 kl=true;
                                           }
                             }


                          if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
                                         if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>(Rmax-Rmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskR"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))<Rmax){
                                                kl=true;
                                              }
                           }
                            if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                                         if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>(Rmin-Rmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskR"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>Rmin){
                                                kl=true;
                                              }
                            }

                           if (DataModule2->SqlSpec->FieldByName("Qmin")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))<(Qmin+Qmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskQ"))/100)) &PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))>Qmin){
                                             kl=true;
                                          }
                              }

                             if (DataModule2->SqlSpec->FieldByName("Qmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))<(Qmax-Qmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskQ"))/100)) &PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))<Qmax){
                                             kl=true;
                                          }
                               }


                              if (DataModule2->SqlSpec->FieldByName("C0max")->AsString!="no"){
                                                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))>(C0max-C0max*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskC0"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))<C0max){
                                                      kl=true;
                                                 }
                                  }
                                if (DataModule2->SqlSpec->FieldByName("C0min")->AsString!="no"){
                                                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))<(C0min+C0min*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskC0"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))>C0min){
                                                      kl=true;
                                                 }
                                  }





                               if (DataModule2->SqlSpec->FieldByName("Cqmax")->AsString!="no"){
                                               if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))>(Cqmax-Cqmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskCq"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))<Cqmax){
                                                   kl=true;
                                                   }
                                }

                              if (DataModule2->SqlSpec->FieldByName("Cqmin")->AsString!="no"){
                                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))<(Cqmin+Cqmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskCq"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))>Cqmin){
                                                            kl=true;
                                                     }
                                 }

                                 if (DataModule2->SqlSpec->FieldByName("FTmax")->AsString!="no"){
                                               if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))>(FTmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFT"))) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))<FTmax){
                                                   kl=true;
                                                   }
                                }

                              if (DataModule2->SqlSpec->FieldByName("FTmin")->AsString!="no"){
                                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))<(FTmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFT"))) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))>FTmin){
                                                            kl=true;
                                                     }
                                 }
                                   if (DataModule2->SqlSpec->FieldByName("Rsp1")->AsString=="True"){
                                   if (DataModule2->SqlSpec->FieldByName("Rsp1max")->AsString!="no"){
                                               if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))>(SRmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSR"))) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))<SRmax){
                                                   kl=true;
                                                   }
                                }

                              if (DataModule2->SqlSpec->FieldByName("Rsp1min")->AsString!="no"){
                                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))<(SRmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSR"))) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))>SRmin){
                                                            kl=true;
                                                     }
                                 }
                                }
                                    if (DataModule2->SqlSpec->FieldByName("Fmaxmax")->AsString!="no"){
                                               if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"))>(Fmaxmax-Fmaxmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"))<Fmaxmax){
                                                   kl=true;
                                                   }
                                }

                              if (DataModule2->SqlSpec->FieldByName("Fminmin")->AsString!="no"){
                                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"))<(Fminmin+Fminmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"))>Fminmin){
                                                            kl=true;
                                                     }
                                 }
                                   if (DataModule2->SqlSpec->FieldByName("Fptpmax")->AsString!="no"){
                                               if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))>(Fptpmax-Fptpmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))<Fptpmax){
                                                   kl=true;
                                                   }
                                }

                              if (DataModule2->SqlSpec->FieldByName("Fptpmin")->AsString!="no"){
                                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))<(Fptpmin+Fptpmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))>Fptpmin){
                                                            kl=true;
                                                     }
                                 }
                                  if (DataModule2->SqlSpec->FieldByName("Fptp_2max")->AsString!="no"){
                                               if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))>(Fptp2max-Fptp2max*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))<Fptp2max){
                                                   kl=true;
                                                   }
                                }

                              if (DataModule2->SqlSpec->FieldByName("Fptp_2min")->AsString!="no"){
                                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))<(Fptp2min-Fptp2min*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100)) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))>Fptp2min){
                                                            kl=true;
                                                     }
                                 }
                                  if (DataModule2->SqlSpec->FieldByName("Smax")->AsString!="no"){
                                               if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))>(Smax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSlope"))) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))<Smax){
                                                   kl=true;
                                                   }
                                }

                              if (DataModule2->SqlSpec->FieldByName("Smin")->AsString!="no"){
                                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))<(Smin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSlope"))) & PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))>Smin){
                                                            kl=true;
                                                     }
                                 }




             if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){
                   if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))>Fmax){
                     kl=false;
                   }
                 }
            if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
               if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))<Fmin){
                 kl=false;
                }
                }
                if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>Rmax){
                 kl=false;
                }
                }
                if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))<Rmin){
                 kl=false;
                }
                }
                  if (DataModule2->SqlSpec->FieldByName("Rmaxmax")->AsString!="no"){
                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))>Rmaxmax){
                 kl=false;
                }
                }
                if (DataModule2->SqlSpec->FieldByName("Rmaxmin")->AsString!="no"){
                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))<Rmaxmin){
                 kl=false;
                }
                }
                  if (DataModule2->SqlSpec->FieldByName("Mmax")->AsString!="no"){
                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))>Mmax){
                 kl=false;
                }
                }
                if (DataModule2->SqlSpec->FieldByName("Mmin")->AsString!="no"){
                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))<Mmin){
                 kl=false;
                }
                }



                if (DataModule2->SqlSpec->FieldByName("Qmax")->AsString!="no"){
                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))>Qmax){
                 kl=false;
                }
                }
                if (DataModule2->SqlSpec->FieldByName("Qmin")->AsString!="no"){
                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))<Qmin){
                 kl=false;
                }
                }
                if (DataModule2->SqlSpec->FieldByName("C0max")->AsString!="no"){
                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))>C0max){
                 kl=false;
                }
                }
                if (DataModule2->SqlSpec->FieldByName("C0min")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))<C0min){
                 kl=false;
                }
                }
                if (DataModule2->SqlSpec->FieldByName("Cqmax")->AsString!="no"){
                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))>Cqmax){
                 kl=false;
                }
                }
                if (DataModule2->SqlSpec->FieldByName("Cqmin")->AsString!="no"){
                if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))<Cqmin){
                 kl=false;
                }
                }
                if (DataModule2->SqlSpec->FieldByName("FTmax")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))<FTmin){
                 kl=false;
                }
                }
                if (DataModule2->SqlSpec->FieldByName("FTmin")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))>FTmax){
                 kl=false;
                }
                }
                  if (DataModule2->SqlSpec->FieldByName("Rsp1")->AsString=="True"){
                 if (DataModule2->SqlSpec->FieldByName("Rsp1max")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))>SRmax){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("Rsp1min")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))<SRmin){
                 kl=false;
                }
                }
                }
                  if (DataModule2->SqlSpec->FieldByName("Fmaxmax")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"))>Fmaxmax){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("Fminmin")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"))<Fminmin){
                 kl=false;
                }
                }
                   if (DataModule2->SqlSpec->FieldByName("RRmax")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))>RRmax){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("RRmin")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))<RRmin){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("Smax")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))>Smax){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("Smin")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))<Smin){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("Tmaxmax")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))>Tmaxmax){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("Tmaxmin")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))<Tmaxmin){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("Fptpmax")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))>Fptpmax){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("Fptpmin")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))<Fptpmin){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("Fptp_2max")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))>Fptp2max){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("Fptp_2min")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))<Fptp2min){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("C0_C1max")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))>C0_C1max){
                 kl=false;
                }
                }
                 if (DataModule2->SqlSpec->FieldByName("C0_C1min")->AsString!="no"){
                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))<C0_C1min){
                 kl=false;
                }
                }

                 if (DataModule2->SqlSpec->FieldByName("old1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old"))<old1min){
                                    kl=false;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("old1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old"))>old1max){
                                    kl=false;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>RR2max){
                                    kl=false;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))<RR2min){
                                    kl=false;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("RR3max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))>RR3max){
                                    kl=false;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR3min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))<RR3min){
                                    kl=false;
                              }
                      }

                           if (DataModule2->SqlSpec->FieldByName("RR4max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>RR4max){
                                    kl=false;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR4min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))<RR4min){
                                    kl=false;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("RR5max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))>RR5max){
                                    kl=false;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR5min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))<RR5min){
                                    kl=false;
                              }
                      }
                            if (DataModule2->SqlSpec->FieldByName("Ft1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))<Ft1min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))>Ft1max){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("Ft2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))<Ft2min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))>Ft2max){
                                    kl=true;
                              }
                      }


               }
               else {kl=false;}


            if (kl){
                   DataModule2->Protokol_Archive->Append();
                     DataModule2->Protokol_Archive->FieldByName("ProtokolType_ID")->AsString="3";
                     DataModule2->Protokol_Archive->FieldByName("N")->AsString=DataModule2->psiData->FieldByName("N")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("File")->AsString=DataModule2->psiData->FieldByName("File")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("F")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"));
                     DataModule2->Protokol_Archive->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"));
                     DataModule2->Protokol_Archive->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"));
                     DataModule2->Protokol_Archive->FieldByName("Q")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"));
                     DataModule2->Protokol_Archive->FieldByName("RR")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"));
                     DataModule2->Protokol_Archive->FieldByName("R")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                     DataModule2->Protokol_Archive->FieldByName("FT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"));
                     DataModule2->Protokol_Archive->FieldByName("Ft1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"));
                     DataModule2->Protokol_Archive->FieldByName("Ft2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"));
                     DataModule2->Protokol_Archive->FieldByName("Measure_ID")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Measure_ID"));
                     DataModule2->Protokol_Archive->FieldByName("Measure_Protokol_ID")->AsString=Measure_Protokol_ID;
                     DataModule2->Protokol_Archive->FieldByName("Rmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"));
                     DataModule2->Protokol_Archive->FieldByName("Tmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"));
                     DataModule2->Protokol_Archive->FieldByName("Mono")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"));
                     DataModule2->Protokol_Archive->FieldByName("Spur")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"));
                      DataModule2->Protokol_Archive->FieldByName("IT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"));
                     DataModule2->Protokol_Archive->FieldByName("Slope")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"));
                     DataModule2->Protokol_Archive->FieldByName("Shum")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"));
                      if(DataModule2->SqlSpec->FieldByName("Fptp_2")->AsString=="True"){
                      DataModule2->Protokol_Archive->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"));
                      }
                      else {
                     DataModule2->Protokol_Archive->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"));
                     }
                     DataModule2->Protokol_Archive->FieldByName("L")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("L"));
                     DataModule2->Protokol_Archive->FieldByName("Rc_Rb")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"));
                     DataModule2->Protokol_Archive->FieldByName("Tmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"));
                     DataModule2->Protokol_Archive->FieldByName("Fmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmax"));
                     DataModule2->Protokol_Archive->FieldByName("Fmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmin"));
                     DataModule2->Protokol_Archive->FieldByName("Fmaxm")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"));
                     DataModule2->Protokol_Archive->FieldByName("Spc")->AsString=DataModule2->psiData->FieldByName("Spc")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("Operator")->AsString=DataModule2->psiData->FieldByName("Operator")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("Msk")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("intervalfg")->AsString=DataModule2->psiData->FieldByName("intervalgf")->AsString;
                     //DataModule2->Lianoz->FieldByName("RR1")->AsString=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                      if (DataModule2->SqlSpec->FieldByName("RR3")->AsString=="True" & DataModule2->SqlSpec->FieldByName("RR2")->AsString=="True"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))){
                                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                                }
                              else {
                                   DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                              }

                     }
                     else if(DataModule2->SqlSpec->FieldByName("RR4")->AsString=="True" || DataModule2->SqlSpec->FieldByName("RR5")->AsString=="True") {
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))){
                                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                                }
                              else {
                                   DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                              }

                         }
                     else {
                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"));

                     }
                      DataModule2->Protokol_Archive->FieldByName("RR2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                     DataModule2->Protokol_Archive->FieldByName("RR3")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                     DataModule2->Protokol_Archive->FieldByName("RR4")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                     DataModule2->Protokol_Archive->FieldByName("RR5")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                     DataModule2->Protokol_Archive->FieldByName("C0_C1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"));
                      DataModule2->Protokol_Archive->FieldByName("Old")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old"));
                     DataModule2->Protokol_Archive->Post();



                     DataModule2->Lianoz->Append();
                     DataModule2->Lianoz->FieldByName("PMI")->AsString=DataModule2->psiData->FieldByName("PMI")->AsString;
                     DataModule2->Lianoz->FieldByName("N")->AsString=DataModule2->psiData->FieldByName("N")->AsString;
                     DataModule2->Lianoz->FieldByName("F")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"));
                     DataModule2->Lianoz->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"));
                     DataModule2->Lianoz->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"));
                     DataModule2->Lianoz->FieldByName("Q")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"));
                     DataModule2->Lianoz->FieldByName("RR")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"));
                     DataModule2->Lianoz->FieldByName("R")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                     DataModule2->Lianoz->FieldByName("Ft1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"));
                     DataModule2->Lianoz->FieldByName("Ft2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"));
                     DataModule2->Lianoz->FieldByName("Fmaxm")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"));
                     DataModule2->Lianoz->FieldByName("IT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"));
                     DataModule2->Lianoz->FieldByName("Fmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmax"));
                      DataModule2->Lianoz->FieldByName("Fmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmin"));
                     DataModule2->Lianoz->FieldByName("Measure_ID")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Measure_ID"));
                     DataModule2->Lianoz->FieldByName("Measure_Protokol_ID")->AsString=Measure_Protokol_ID;
                     DataModule2->Lianoz->FieldByName("Spc")->AsString=DataModule2->psiData->FieldByName("Spc")->AsString;
                     DataModule2->Lianoz->FieldByName("Operator")->AsString=DataModule2->psiData->FieldByName("Operator")->AsString;
                     DataModule2->Lianoz->FieldByName("Msk")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Lianoz->FieldByName("intervalfg")->AsString=DataModule2->psiData->FieldByName("intervalgf")->AsString;
                     DataModule2->Lianoz->FieldByName("FT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"));
                     DataModule2->Lianoz->FieldByName("Spur")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"));
                     DataModule2->Lianoz->FieldByName("Slope")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"));
                     DataModule2->Lianoz->FieldByName("Rmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"));
                     DataModule2->Lianoz->FieldByName("Mono")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"));
                        if(DataModule2->SqlSpec->FieldByName("Fptp_2")->AsString=="True"){
                      DataModule2->Lianoz->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"));
                      }
                      else {
                     DataModule2->Lianoz->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"));
                     }
                     DataModule2->Lianoz->FieldByName("L")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("L"));
                     DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"));
                     DataModule2->Lianoz->FieldByName("C0_C1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"));
                     DataModule2->Lianoz->FieldByName("Old")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old"));
                     DataModule2->Lianoz->Post();
                    }
             DataModule2->psiData->Next();
         }


        DataModule2->Print->Active=true;
        DataModule2->Print->First();
        for (int i=0;i<DataModule2->Print->RecordCount;i++){
                if (DataModule2->Print->FieldByName("ID")->AsString==DataModule2->SqlSpec->FieldByName("PrintProfile")->AsString){
                      break;
                    }
               DataModule2->Print->Next();
           }
           WD=DataModule1->Options->FieldByName("ReportDir")->AsString;
        Protokol_Data->Protokol_Types->Active=true;
          Protokol_Data->Protokol_Types->First();
          for (int hh=0; hh<Protokol_Data->Protokol_Types->RecordCount;hh++){
                  if (Protokol_Data->Protokol_Types->FieldByName("Name")->AsString==edtProtokol->Text){
                    FieldName=Protokol_Data->Protokol_Types->FieldByName("Print_Field")->AsString;
                   break;
                  }
             Protokol_Data->Protokol_Types->Next();
          }
          Protokol_Data->Protokol_Types->Active=false;
          DataModule2->Print_Files->Active=true;
           DataModule2->Print_Files->First();
           for (int i=0; i<DataModule2->Print_Files->RecordCount; i++){
               if (DataModule2->Print->FieldByName(FieldName)->AsString==DataModule2->Print_Files->FieldByName("Name")->AsString) {
                  break;
               }
            DataModule2->Print_Files->Next();
           }

          TStream *FStream;
          FStream=DataModule2->Print_Files->CreateBlobStream(DataModule2->Print_Files->FieldByName("File"),bmRead);
          frxReport1->LoadFromStream(FStream);
          DataModule2->Print_Files->Active=false;
 }

  if (edtProtokol->Text=="Распечатка" || edtProtokol->Text=="Распечатка(ПСИ)"){


           DataModule2->psiData->Active=false;
           DataModule2->psiData->SQL->Clear();
           DataModule2->psiData->SQL->Add(S);
           DataModule2->psiData->Active=true;
           DataModule2->psiData->First();
           DataModule2->psiDataTemp->Active=false;
           DataModule2->psiDataTemp->SQL->Clear();
           DataModule2->psiDataTemp->SQL->Add(S1);
           DataModule2->psiDataTemp->Active=true;
           DataModule2->psiDataTemp->First();
           DataModule2->psiDataTemp->RecordCount;
           DataModule2->psiData->RecordCount;
           DataModule2->Print->Active=true;

           DataModule2->SqlSpec->Active=false;
           DataModule2->SqlSpec->SQL->Clear();
           DataModule2->SqlSpec->SQL->Add("Select SQL_NO_CACHE * from  specification where Name='"+edtSpc->Text+"'");
           DataModule2->SqlSpec->Active=true;
          DataModule2->SqlSpec->First();
        DataModule2->Print->First();
        for (int i=0;i<DataModule2->Print->RecordCount;i++){
                if (DataModule2->Print->FieldByName("ID")->AsString==DataModule2->SqlSpec->FieldByName("PrintProfile")->AsString){
                      break;
                    }
               DataModule2->Print->Next();
           }
           WD=DataModule1->Options->FieldByName("ReportDir")->AsString;
             Protokol_Data->Protokol_Types->Active=true;
          Protokol_Data->Protokol_Types->First();
          for (int hh=0; hh<Protokol_Data->Protokol_Types->RecordCount;hh++){
                  if (Protokol_Data->Protokol_Types->FieldByName("Name")->AsString==edtProtokol->Text){
                    FieldName=Protokol_Data->Protokol_Types->FieldByName("Print_Field")->AsString;
                   break;
                  }
             Protokol_Data->Protokol_Types->Next();
          }
          Protokol_Data->Protokol_Types->Active=false;
        Protokol_Data->Protokol_Types->Active=true;
          Protokol_Data->Protokol_Types->First();
          for (int hh=0; hh<Protokol_Data->Protokol_Types->RecordCount;hh++){
                  if (Protokol_Data->Protokol_Types->FieldByName("Name")->AsString==edtProtokol->Text){
                    FieldName=Protokol_Data->Protokol_Types->FieldByName("Print_Field")->AsString;
                   break;
                  }
             Protokol_Data->Protokol_Types->Next();
          }
          Protokol_Data->Protokol_Types->Active=false;
          DataModule2->Print_Files->Active=true;
           DataModule2->Print_Files->First();
           for (int i=0; i<DataModule2->Print_Files->RecordCount; i++){
               if (DataModule2->Print->FieldByName(FieldName)->AsString==DataModule2->Print_Files->FieldByName("Name")->AsString) {
                  break;
               }
            DataModule2->Print_Files->Next();
           }

          TStream *FStream;
          FStream=DataModule2->Print_Files->CreateBlobStream(DataModule2->Print_Files->FieldByName("File"),bmRead);
          frxReport1->LoadFromStream(FStream);
          DataModule2->Print_Files->Active=false;




  }

  if (edtProtokol->Text=="Паспорт"){
        DataModule2->psiData->Active=false;
      DataModule2->psiData->SQL->Clear();


        DataModule2->Lianoz->Active=true;
        DataModule2->Lianoz->First();
        DataModule2->dopuski->Active=false;
        DataModule2->dopuski->SQL->Clear();
        DataModule2->TU->Active=false;
        DataModule2->TU->SQL->Clear();
        DataModule2->TU->SQL->Add("Select * from tu where TUName='"+DataModule2->SqlSpec->FieldByName("TU")->AsString+"'");
        DataModule2->TU->Active=true;
        DataModule2->dopuski->SQL->Add("Select * from dopuski where TUID='"+DataModule2->TU->FieldByName("TUIndex")->AsString+"'");
        DataModule2->dopuski->Active=true;

       DataModule2->psiData->SQL->Add(S);
       DataModule2->psiData->Active=true;
       DataModule2->psiData->First();
       for (int i=0;i<DataModule2->psiData->RecordCount;i++){
                  kl=false;
                       if (DataModule2->SqlSpec->FieldByName("Ft")->AsString=="True" || DataModule2->SqlSpec->FieldByName("Ftgk")->AsString=="True"){
                  if (DataModule2->SqlSpec->FieldByName("Ftgk")->AsString=="False"){
                           if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){

                                                  if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))>Fmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF"))){
                                                      kl=true;
                                                  }

                                             }
                          if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
                                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))<Fmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF"))){
                                       kl=true;
                                  }
                            }
                     }
                     else {
                           if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){

                                                  if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"))>FnastrHz-FnastrHz*PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFtgk"))/100){
                                                      kl=true;
                                                  }

                                             }
                          if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
                                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"))<-FnastrHz+FnastrHz*PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFtgk"))/100){
                                       kl=true;
                                  }
                            }



                     }
                 }
            if (DataModule2->SqlSpec->FieldByName("R")->AsString=="True" & DataModule2->SqlSpec->FieldByName("Rtgk")->AsString!="True"){
                  if (DataModule2->SqlSpec->FieldByName("Rtgk")->AsString!="False"){
             if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>Rmax-Rmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRtgk"))/100)){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))<Rmin+Rmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRtgk"))/100)){
                                    kl=true;
                              }
                  }

               }
               else if(DataModule2->SqlSpec->FieldByName("Rtgk")->AsString=="True") {
                    if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
                   if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"))>Rmax-Rmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskR"))/100)){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"))<Rmin+Rmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskR"))/100)){
                                    kl=true;
                              }
                  }


               }
           }
               if (DataModule2->SqlSpec->FieldByName("Smax")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))>Smax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSlope"))){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Smin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))<Smin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSlope"))){
                                    kl=true;
                              }
                  }


              if (DataModule2->SqlSpec->FieldByName("Qmin")->AsString!="no"){
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))<Qmin+Qmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskQ"))/100)){
                               kl=true;
                              }
                }
               if (DataModule2->SqlSpec->FieldByName("Qmax")->AsString!="no"){
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))>Qmax-Qmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskQ"))/100)){
                               kl=true;
                              }
                }
                if (DataModule2->SqlSpec->FieldByName("C0max")->AsString!="no"){
                            if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))>C0max-C0max*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskC0"))/100)){
                                kl=true;
                               }
                   }

                  if (DataModule2->SqlSpec->FieldByName("C0min")->AsString!="no"){
                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))<C0min+C0min*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskC0"))/100)){
                                             kl=true;
                                         }
                     }
                if (DataModule2->SqlSpec->FieldByName("Cqmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))>(Cqmax-Cqmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskCq"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Cqmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))<(Cqmin+Cqmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskCq"))/100))){
                                    kl=true;
                              }
                      }

                 if (DataModule2->SqlSpec->FieldByName("FTmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))>(FTmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFT")))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("FTmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))<(FTmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFT")))){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("Rsp1")->AsString=="True"){
                 if (DataModule2->SqlSpec->FieldByName("Rsp1max")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))>(SRmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSR")))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Rsp1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))<(SRmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSR")))){
                                    kl=true;
                              }
                      }
                  }
                    if (DataModule2->SqlSpec->FieldByName("Fmaxmax")->AsString!="no"){
                          if(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))>0){
                                          if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))>(Fmaxmax-Fmaxmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))/100))){
                                              kl=true;
                                            }
                             }
                          if(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real"))>0){
                                          if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))>(Fmaxmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real")))){
                                              kl=true;
                                            }
                             }
                   }
               if (DataModule2->SqlSpec->FieldByName("Fminmin")->AsString!="no"){
                             if(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))>0){
                                 if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))<(Fminmin+Fminmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))/100))){
                                    kl=true;
                                 }
                              }
                              if(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real"))>0){
                                 if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))<(Fminmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real")))){
                                    kl=true;
                                 }
                              }

                      }

                   if (DataModule2->SqlSpec->FieldByName("RRmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))>(RRmax-RRmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRR"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("RRmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))<(RRmin+RRmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRR"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Rmaxmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))>(Rmaxmax-Rmaxmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRmax"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Rmaxmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))<(Rmaxmin+Rmaxmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRmax"))/100))){
                                    kl=true;
                              }
                      }
                 if (DataModule2->SqlSpec->FieldByName("Mmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))>Mmax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Mmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))<Mmin){
                                    kl=true;
                              }
                      }

                 if (DataModule2->SqlSpec->FieldByName("ShMax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))>ShMax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("ShMin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))<ShMin){
                                    kl=true;
                              }
                      }
                  if (DataModule2->SqlSpec->FieldByName("RR1max")->AsString!="no"){
                                          //if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>RR1max){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))>RR1max){

                                              kl=true;
                                            }
                   }
                if (DataModule2->SqlSpec->FieldByName("RR1min")->AsString!="no"){
                                          //if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))<RR1min){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))<RR1min){
                                              kl=true;
                                            }
                   }
                  if (DataModule2->SqlSpec->FieldByName("RR2max")->AsString!="no"){

                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>RR2max){

                                              kl=true;
                                            }
                   }
                if (DataModule2->SqlSpec->FieldByName("RR2min")->AsString!="no"){

                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))<RR2min){
                                              kl=true;
                                            }
                   }
                    if (DataModule2->SqlSpec->FieldByName("RR3max")->AsString!="no"){

                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))>RR3max){

                                              kl=true;
                                            }
                   }
                if (DataModule2->SqlSpec->FieldByName("RR3min")->AsString!="no"){

                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))<RR3min){
                                              kl=true;
                                            }
                   }
                    if (DataModule2->SqlSpec->FieldByName("RR4max")->AsString!="no"){

                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>RR4max){

                                              kl=true;
                                            }
                   }
                if (DataModule2->SqlSpec->FieldByName("RR4min")->AsString!="no"){

                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))<RR4min){
                                              kl=true;
                                            }
                   }
                      if (DataModule2->SqlSpec->FieldByName("RR5max")->AsString!="no"){

                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))>RR5max){

                                              kl=true;
                                            }
                   }
                if (DataModule2->SqlSpec->FieldByName("RR5min")->AsString!="no"){

                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))<RR5min){
                                              kl=true;
                                            }
                   }
                  if (DataModule2->SqlSpec->FieldByName("Rc_Rbmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"))>Rc_Rbmax){
                                    kl=true;
                              }
                      }
                  if (DataModule2->SqlSpec->FieldByName("Tminmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))<Tminmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Tminmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))>Tminmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("Tmaxmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))<Tmaxmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Tmaxmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))>Tmaxmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("Fptpmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))<(Fptpmin+Fptpmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Fptpmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))>(Fptpmax-Fptpmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                      if (DataModule2->SqlSpec->FieldByName("Fptp_2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))<(Fptp2min+Fptp2min*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Fptp_2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))>(Fptp2max-Fptp2max*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("C0_C1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))<C0_C1min){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("C0_C1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))>C0_C1max){
                                    kl=true;
                              }
                      }
                            if (DataModule2->SqlSpec->FieldByName("Ft1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))<Ft1min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))>Ft1max){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("Ft2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))<Ft2min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))>Ft2max){
                                    kl=true;
                              }
                      }
               if (kl==false){
                     for (int l=0; l<PMNameForm->viewNumber->Count; l++){
                            if (PMNameForm->viewNumber->Items->Strings[l]==DataModule2->psiData->FieldByName("N")->AsString){
                                if (PMNameForm->viewNumber->ItemState[l]!=0){
                                    kl=false;
                                    break;
                             }
                            }
                            else {
                             kl=true;
                            }
                     }
                 }

            if (!kl){

                     DataModule2->Protokol_Archive->Append();
                     DataModule2->Protokol_Archive->FieldByName("ProtokolType_ID")->AsString="5";
                     DataModule2->Protokol_Archive->FieldByName("N")->AsString=DataModule2->psiData->FieldByName("N")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("File")->AsString=DataModule2->psiData->FieldByName("File")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("F")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"));
                     DataModule2->Protokol_Archive->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"));
                     DataModule2->Protokol_Archive->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"));
                     DataModule2->Protokol_Archive->FieldByName("Q")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"));
                     DataModule2->Protokol_Archive->FieldByName("RR")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"));
                     DataModule2->Protokol_Archive->FieldByName("R")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                     DataModule2->Protokol_Archive->FieldByName("FT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"));
                     DataModule2->Protokol_Archive->FieldByName("Ft1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"));
                     DataModule2->Protokol_Archive->FieldByName("Ft2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"));
                     DataModule2->Protokol_Archive->FieldByName("Measure_ID")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Measure_ID"));
                     DataModule2->Protokol_Archive->FieldByName("Measure_Protokol_ID")->AsString=Measure_Protokol_ID;
                     DataModule2->Protokol_Archive->FieldByName("Rmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"));
                     DataModule2->Protokol_Archive->FieldByName("Tmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"));
                     DataModule2->Protokol_Archive->FieldByName("Mono")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"));
                     DataModule2->Protokol_Archive->FieldByName("Spur")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"));
                     DataModule2->Protokol_Archive->FieldByName("IT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"));
                     DataModule2->Protokol_Archive->FieldByName("Slope")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"));
                     DataModule2->Protokol_Archive->FieldByName("Shum")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"));
                      if(DataModule2->SqlSpec->FieldByName("Fptp_2")->AsString=="True"){
                      DataModule2->Protokol_Archive->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"));
                      }
                      else {
                     DataModule2->Protokol_Archive->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"));
                     }
                     DataModule2->Protokol_Archive->FieldByName("L")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("L"));
                     DataModule2->Protokol_Archive->FieldByName("Rc_Rb")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"));
                     DataModule2->Protokol_Archive->FieldByName("Tmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"));
                     DataModule2->Protokol_Archive->FieldByName("Fmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmax"));
                     DataModule2->Protokol_Archive->FieldByName("Fmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmin"));
                     DataModule2->Protokol_Archive->FieldByName("Fmaxm")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"));
                     DataModule2->Protokol_Archive->FieldByName("Spc")->AsString=DataModule2->psiData->FieldByName("Spc")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("Operator")->AsString=DataModule2->psiData->FieldByName("Operator")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("Msk")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("intervalfg")->AsString=DataModule2->psiData->FieldByName("intervalgf")->AsString;
                     //DataModule2->Lianoz->FieldByName("RR1")->AsString=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                      if (DataModule2->SqlSpec->FieldByName("RR3")->AsString=="True" & DataModule2->SqlSpec->FieldByName("RR2")->AsString=="True"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))){
                                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                                }
                              else {
                                   DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                              }

                     }
                     else if(DataModule2->SqlSpec->FieldByName("RR4")->AsString=="True" || DataModule2->SqlSpec->FieldByName("RR5")->AsString=="True") {
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))){
                                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                                }
                              else {
                                   DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                              }

                         }
                     else {
                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"));

                     }
                      DataModule2->Protokol_Archive->FieldByName("RR2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                     DataModule2->Protokol_Archive->FieldByName("RR3")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                     DataModule2->Protokol_Archive->FieldByName("RR4")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                     DataModule2->Protokol_Archive->FieldByName("RR5")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                     DataModule2->Protokol_Archive->FieldByName("C0_C1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"));
                      DataModule2->Protokol_Archive->FieldByName("Old")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old"));
                     DataModule2->Protokol_Archive->Post();

                     DataModule2->Lianoz->Append();
                     int m=StrToIntDef(DataModule2->psiData->FieldByName("N")->AsString,0);
                     if (m!=0){
                     DataModule2->Lianoz->FieldByName("NN")->AsFloat=m;
                     }
                     DataModule2->Lianoz->FieldByName("PMI")->AsString=DataModule2->psiData->FieldByName("PMI")->AsString;
                     DataModule2->Lianoz->FieldByName("N")->AsString=DataModule2->psiData->FieldByName("N")->AsString;
                     DataModule2->Lianoz->FieldByName("F")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"));
                     DataModule2->Lianoz->FieldByName("Rtgk")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"));
                     DataModule2->Lianoz->FieldByName("Ftgk")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"));
                     DataModule2->Lianoz->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"));
                     DataModule2->Lianoz->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"));
                     DataModule2->Lianoz->FieldByName("Q")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"));
                     DataModule2->Lianoz->FieldByName("RR")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"));
                     DataModule2->Lianoz->FieldByName("R")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                     DataModule2->Lianoz->FieldByName("FT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"));
                     DataModule2->Lianoz->FieldByName("Ft1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"));
                     DataModule2->Lianoz->FieldByName("Ft2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"));
                     DataModule2->Lianoz->FieldByName("Rmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"));
                     DataModule2->Lianoz->FieldByName("Tmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"));
                      DataModule2->Lianoz->FieldByName("Mono")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"));
                      DataModule2->Lianoz->FieldByName("IT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"));
                     DataModule2->Lianoz->FieldByName("Spur")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"));
                     DataModule2->Lianoz->FieldByName("Slope")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"));
                     DataModule2->Lianoz->FieldByName("Shum")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"));
                        if(DataModule2->SqlSpec->FieldByName("Fptp_2")->AsString=="True"){
                      DataModule2->Lianoz->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"));
                      }
                      else {
                     DataModule2->Lianoz->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"));
                     }
                     DataModule2->Lianoz->FieldByName("L")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("L"));
                     DataModule2->Lianoz->FieldByName("Rc_Rb")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"));
                     DataModule2->Lianoz->FieldByName("Tmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"));
                     DataModule2->Lianoz->FieldByName("Fmaxm")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"));
                     DataModule2->Lianoz->FieldByName("Fmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmax"));
                      DataModule2->Lianoz->FieldByName("Fmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmin"));
                     DataModule2->Lianoz->FieldByName("Spc")->AsString=DataModule2->psiData->FieldByName("Spc")->AsString;
                     DataModule2->Lianoz->FieldByName("Operator")->AsString=DataModule2->psiData->FieldByName("Operator")->AsString;
                     DataModule2->Lianoz->FieldByName("Msk")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Lianoz->FieldByName("intervalfg")->AsString=DataModule2->psiData->FieldByName("intervalgf")->AsString;
                     //DataModule2->Lianoz->FieldByName("RR1")->AsString=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                      if (DataModule2->SqlSpec->FieldByName("RR3")->AsString=="True" & DataModule2->SqlSpec->FieldByName("RR2")->AsString=="True"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))){
                                      DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                                }
                              else {
                                   DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                              }

                     }
                     else if(DataModule2->SqlSpec->FieldByName("RR4")->AsString=="True" || DataModule2->SqlSpec->FieldByName("RR5")->AsString=="True") {
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))){
                                      DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                                }
                              else {
                                   DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                              }

                         }
                     else {
                      DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"));

                     }
                     DataModule2->Lianoz->FieldByName("C0_C1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"));
                     DataModule2->Lianoz->FieldByName("Date")->AsString=DataModule2->psiData->FieldByName("MakeDate")->AsString;
                     DataModule2->Lianoz->FieldByName("Date1")->AsString=DataModule2->psiData->FieldByName("MakeDate1")->AsString;
                     DataModule2->Lianoz->Post();
                    }
             DataModule2->psiData->Next();
         }


        DataModule2->Print->Active=true;
        DataModule2->Print->First();
        for (int i=0;i<DataModule2->Print->RecordCount;i++){
                if (DataModule2->Print->FieldByName("ID")->AsString==DataModule2->SqlSpec->FieldByName("PrintProfile")->AsString){
                      break;
                    }
               DataModule2->Print->Next();
           }
           WD=DataModule1->Options->FieldByName("ReportDir")->AsString;
        Protokol_Data->Protokol_Types->Active=true;
          Protokol_Data->Protokol_Types->First();
          for (int hh=0; hh<Protokol_Data->Protokol_Types->RecordCount;hh++){
                  if (Protokol_Data->Protokol_Types->FieldByName("Name")->AsString==edtProtokol->Text){
                    FieldName=Protokol_Data->Protokol_Types->FieldByName("Print_Field")->AsString;
                   break;
                  }
             Protokol_Data->Protokol_Types->Next();
          }
          Protokol_Data->Protokol_Types->Active=false;
         DataModule2->Print_Files->Active=true;
           DataModule2->Print_Files->First();
           for (int i=0; i<DataModule2->Print_Files->RecordCount; i++){
               if (DataModule2->Print->FieldByName(FieldName)->AsString==DataModule2->Print_Files->FieldByName("Name")->AsString) {
                  break;
               }
            DataModule2->Print_Files->Next();
           }

          TStream *FStream;
          FStream=DataModule2->Print_Files->CreateBlobStream(DataModule2->Print_Files->FieldByName("File"),bmRead);
          frxReport1->LoadFromStream(FStream);
          DataModule2->Print_Files->Active=false;

    }
  if (edtProtokol->Text=="Протокол ВП-РК"){
        DataModule2->psiData->Active=false;
      DataModule2->psiData->SQL->Clear();


        DataModule2->Lianoz->Active=true;
        DataModule2->Lianoz->First();
            DataModule2->dopuski->Active=false;
        DataModule2->dopuski->SQL->Clear();
        DataModule2->TU->Active=false;
        DataModule2->TU->SQL->Clear();
        DataModule2->TU->SQL->Add("Select * from tu where TUName='"+DataModule2->SqlSpec->FieldByName("TU")->AsString+"'");
        DataModule2->TU->Active=true;
        DataModule2->dopuski->SQL->Add("Select * from dopuski where TUID='"+DataModule2->TU->FieldByName("TUIndex")->AsString+"'");
        DataModule2->dopuski->Active=true;

       DataModule2->psiData->SQL->Add(S);
       DataModule2->psiData->Active=true;
       DataModule2->psiData->First();
       for (int i=0;i<DataModule2->psiData->RecordCount;i++){
                  kl=false;
               if (DataModule2->SqlSpec->FieldByName("Ft")->AsString=="True" || DataModule2->SqlSpec->FieldByName("Ftgk")->AsString=="True"){
                  if (DataModule2->SqlSpec->FieldByName("Ftgk")->AsString=="False"){
                           if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){

                                                  if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))>Fmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF"))){
                                                      kl=true;
                                                  }

                                             }
                          if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
                                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))<Fmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF"))){
                                       kl=true;
                                  }
                            }
                     }
                     else {
                           if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){

                                                  if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"))>FnastrHz-FnastrHz*PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFtgk"))/100){
                                                      kl=true;
                                                  }

                                             }
                          if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
                                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"))<-FnastrHz+FnastrHz*PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFtgk"))/100){
                                       kl=true;
                                  }
                            }



                     }
                 }
              if (DataModule2->SqlSpec->FieldByName("R")->AsString=="True" & DataModule2->SqlSpec->FieldByName("Rtgk")->AsString!="True"){
                  if (DataModule2->SqlSpec->FieldByName("Rtgk")->AsString!="False"){
             if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>Rmax-Rmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskR"))/100)){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))<Rmin+Rmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskR"))/100)){
                                    kl=true;
                              }
                  }

               }
               else if (DataModule2->SqlSpec->FieldByName("Rtgk")->AsString=="True"){
                    if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
                   if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"))>Rmax-Rmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRtgk"))/100)){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"))<Rmin+Rmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRtgk"))/100)){
                                    kl=true;
                              }
                  }


               }
           }
               if (DataModule2->SqlSpec->FieldByName("Smax")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))>Smax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSlope"))){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Smin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))<Smin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSlope"))){
                                    kl=true;
                              }
                  }


              if (DataModule2->SqlSpec->FieldByName("Qmin")->AsString!="no"){
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))<Qmin+Qmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskQ"))/100)){
                               kl=true;
                              }
                }
               if (DataModule2->SqlSpec->FieldByName("Qmax")->AsString!="no"){
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))>Qmax-Qmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskQ"))/100)){
                               kl=true;
                              }
                }
                if (DataModule2->SqlSpec->FieldByName("C0max")->AsString!="no"){
                            if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))>C0max-C0max*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskC0"))/100)){
                                kl=true;
                               }
                   }

                  if (DataModule2->SqlSpec->FieldByName("C0min")->AsString!="no"){
                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))<C0min+C0min*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskC0"))/100)){
                                             kl=true;
                                         }
                     }
                if (DataModule2->SqlSpec->FieldByName("Cqmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))>(Cqmax-Cqmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskCq"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Cqmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))<(Cqmin+Cqmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskCq"))/100))){
                                    kl=true;
                              }
                      }

                 if (DataModule2->SqlSpec->FieldByName("FTmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))>(FTmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFT")))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("FTmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))<(FTmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFT")))){
                                    kl=true;
                              }
                      }
                 if (DataModule2->SqlSpec->FieldByName("Rsp1")->AsString=="True"){
                 if (DataModule2->SqlSpec->FieldByName("Rsp1max")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))>(SRmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSR")))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Rsp1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))<(SRmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSR")))){
                                    kl=true;
                              }
                      }
                   }
                    if (DataModule2->SqlSpec->FieldByName("Fmaxmax")->AsString!="no"){
                       if(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))>0){
                                          if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))>(Fmaxmax-Fmaxmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))/100))){
                                              kl=true;
                                            }
                                         }
                        if(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real"))>0){
                                          if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))>(Fmaxmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real")))){
                                              kl=true;
                                            }
                                         }

                   }
               if (DataModule2->SqlSpec->FieldByName("Fminmin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))>0){
                              if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))<(Fminmin+Fminmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))/100))){
                                    kl=true;
                              }
                            }
                           if(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real"))>0){
                              if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))<(Fminmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi_Real")))){
                                    kl=true;
                              }
                            }
                      }

                   if (DataModule2->SqlSpec->FieldByName("RRmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))>(RRmax-RRmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRR"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("RRmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))<(RRmin+RRmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRR"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Rmaxmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))>(Rmaxmax-Rmaxmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRmax"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Rmaxmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))<(Rmaxmin+Rmaxmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRmax"))/100))){
                                    kl=true;
                              }
                      }
                 if (DataModule2->SqlSpec->FieldByName("Mmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))>Mmax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Mmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))<Mmin){
                                    kl=true;
                              }
                      }

                 if (DataModule2->SqlSpec->FieldByName("ShMax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))>ShMax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("ShMin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))<ShMin){
                                    kl=true;
                              }
                      }
                  if (DataModule2->SqlSpec->FieldByName("RR1max")->AsString!="no"){
                                          //if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>RR1max){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))>RR1max){

                                              kl=true;
                                            }
                   }
                if (DataModule2->SqlSpec->FieldByName("RR1min")->AsString!="no"){
                                          //if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))<RR1min){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))<RR1min){
                                              kl=true;
                                            }
                   }
                  if (DataModule2->SqlSpec->FieldByName("Rc_Rbmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"))>Rc_Rbmax){
                                    kl=true;
                              }
                      }
                  if (DataModule2->SqlSpec->FieldByName("Tminmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))<Tminmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Tminmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))>Tminmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("Tmaxmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))<Tmaxmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Tmaxmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))>Tmaxmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("Fptpmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))<(Fptpmin+Fptpmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Fptpmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))>(Fptpmax-Fptpmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                        if (DataModule2->SqlSpec->FieldByName("Fptp_2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))<(Fptp2min+Fptp2min*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Fptp_2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))>(Fptp2max-Fptp2max*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("C0_C1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))<C0_C1min){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("C0_C1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))>C0_C1max){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("RR2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>RR2max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))<RR2min){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("RR3max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))>RR3max){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("RR3min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))<RR3min){
                                    kl=true;
                              }
                      }
                            if (DataModule2->SqlSpec->FieldByName("Ft1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))<Ft1min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))>Ft1max){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("Ft2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))<Ft2min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))>Ft2max){
                                    kl=true;
                              }
                      }

               if (kl==false){
                     for (int l=0; l<PMNameForm->viewNumber->Count; l++){
                            if (PMNameForm->viewNumber->Items->Strings[l]==DataModule2->psiData->FieldByName("N")->AsString){
                                if (PMNameForm->viewNumber->ItemState[l]!=0){
                                    kl=false;
                                    break;
                             }
                            }
                            else {
                             kl=true;
                            }
                     }
                 }

            if (!kl){

                     DataModule2->Protokol_Archive->Append();
                     DataModule2->Protokol_Archive->FieldByName("ProtokolType_ID")->AsString="6";
                     DataModule2->Protokol_Archive->FieldByName("N")->AsString=DataModule2->psiData->FieldByName("N")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("File")->AsString=DataModule2->psiData->FieldByName("File")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("F")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"));
                     DataModule2->Protokol_Archive->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"));
                     DataModule2->Protokol_Archive->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"));
                     DataModule2->Protokol_Archive->FieldByName("Q")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"));
                     DataModule2->Protokol_Archive->FieldByName("RR")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"));
                     DataModule2->Protokol_Archive->FieldByName("R")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                     DataModule2->Protokol_Archive->FieldByName("FT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"));
                     DataModule2->Protokol_Archive->FieldByName("Ft1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"));
                     DataModule2->Protokol_Archive->FieldByName("Ft2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"));
                     DataModule2->Protokol_Archive->FieldByName("Measure_ID")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Measure_ID"));
                     DataModule2->Protokol_Archive->FieldByName("Measure_Protokol_ID")->AsString=Measure_Protokol_ID;
                     DataModule2->Protokol_Archive->FieldByName("Rmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"));
                     DataModule2->Protokol_Archive->FieldByName("Tmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"));
                     DataModule2->Protokol_Archive->FieldByName("Mono")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"));
                     DataModule2->Protokol_Archive->FieldByName("Spur")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"));
                     DataModule2->Protokol_Archive->FieldByName("Slope")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"));
                     DataModule2->Protokol_Archive->FieldByName("Shum")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"));
                     DataModule2->Protokol_Archive->FieldByName("IT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"));
                      if(DataModule2->SqlSpec->FieldByName("Fptp_2")->AsString=="True"){
                      DataModule2->Protokol_Archive->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"));
                      }
                      else {
                     DataModule2->Protokol_Archive->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"));
                     }
                     DataModule2->Protokol_Archive->FieldByName("L")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("L"));
                     DataModule2->Protokol_Archive->FieldByName("Rc_Rb")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"));
                     DataModule2->Protokol_Archive->FieldByName("Tmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"));
                     DataModule2->Protokol_Archive->FieldByName("Fmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmax"));
                     DataModule2->Protokol_Archive->FieldByName("Fmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmin"));
                     DataModule2->Protokol_Archive->FieldByName("Fmaxm")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"));
                     DataModule2->Protokol_Archive->FieldByName("Spc")->AsString=DataModule2->psiData->FieldByName("Spc")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("Operator")->AsString=DataModule2->psiData->FieldByName("Operator")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("Msk")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("intervalfg")->AsString=DataModule2->psiData->FieldByName("intervalgf")->AsString;
                     //DataModule2->Lianoz->FieldByName("RR1")->AsString=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                      if (DataModule2->SqlSpec->FieldByName("RR3")->AsString=="True" & DataModule2->SqlSpec->FieldByName("RR2")->AsString=="True"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))){
                                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                                }
                              else {
                                   DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                              }

                     }
                     else if(DataModule2->SqlSpec->FieldByName("RR4")->AsString=="True" || DataModule2->SqlSpec->FieldByName("RR5")->AsString=="True") {
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))){
                                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                                }
                              else {
                                   DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                              }

                         }
                     else {
                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"));

                     }
                      DataModule2->Protokol_Archive->FieldByName("RR2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                     DataModule2->Protokol_Archive->FieldByName("RR3")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                     DataModule2->Protokol_Archive->FieldByName("RR4")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                     DataModule2->Protokol_Archive->FieldByName("RR5")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                     DataModule2->Protokol_Archive->FieldByName("C0_C1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"));
                      DataModule2->Protokol_Archive->FieldByName("Old")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old"));
                     DataModule2->Protokol_Archive->Post();

                     DataModule2->Lianoz->Append();
                     int m=StrToIntDef(DataModule2->psiData->FieldByName("N")->AsString,0);
                     if (m!=0){
                     DataModule2->Lianoz->FieldByName("NN")->AsFloat=m;
                     }
                     DataModule2->Lianoz->FieldByName("PMI")->AsString=DataModule2->psiData->FieldByName("PMI")->AsString;
                     DataModule2->Lianoz->FieldByName("N")->AsString=DataModule2->psiData->FieldByName("N")->AsString;
                     DataModule2->Lianoz->FieldByName("F")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"));
                     DataModule2->Lianoz->FieldByName("Rtgk")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"));
                     DataModule2->Lianoz->FieldByName("Ftgk")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"));
                     DataModule2->Lianoz->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"));
                     DataModule2->Lianoz->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"));
                     DataModule2->Lianoz->FieldByName("Q")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"));
                     DataModule2->Lianoz->FieldByName("RR")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"));
                     DataModule2->Lianoz->FieldByName("R")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                     DataModule2->Lianoz->FieldByName("FT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"));
                     DataModule2->Lianoz->FieldByName("Ft1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"));
                     DataModule2->Lianoz->FieldByName("Ft2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"));
                     DataModule2->Lianoz->FieldByName("Rmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"));
                     DataModule2->Lianoz->FieldByName("IT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"));
                     DataModule2->Lianoz->FieldByName("Tmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"));
                     DataModule2->Lianoz->FieldByName("Mono")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"));
                     DataModule2->Lianoz->FieldByName("Spur")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"));
                     DataModule2->Lianoz->FieldByName("Slope")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"));
                     DataModule2->Lianoz->FieldByName("Shum")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"));
                        if(DataModule2->SqlSpec->FieldByName("Fptp_2")->AsString=="True"){
                      DataModule2->Lianoz->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"));
                      }
                      else {
                     DataModule2->Lianoz->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"));
                     }
                     DataModule2->Lianoz->FieldByName("L")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("L"));
                     DataModule2->Lianoz->FieldByName("Measure_ID")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Measure_ID"));
                     DataModule2->Lianoz->FieldByName("Measure_Protokol_ID")->AsString=Measure_Protokol_ID;
                     DataModule2->Lianoz->FieldByName("Rc_Rb")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"));
                     DataModule2->Lianoz->FieldByName("Tmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"));
                     DataModule2->Lianoz->FieldByName("Fmaxm")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"));
                     DataModule2->Lianoz->FieldByName("Fmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmax"));
                      DataModule2->Lianoz->FieldByName("Fmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmin"));
                     DataModule2->Lianoz->FieldByName("Spc")->AsString=DataModule2->psiData->FieldByName("Spc")->AsString;
                     DataModule2->Lianoz->FieldByName("Operator")->AsString=DataModule2->psiData->FieldByName("Operator")->AsString;
                     DataModule2->Lianoz->FieldByName("Msk")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Lianoz->FieldByName("intervalfg")->AsString=DataModule2->psiData->FieldByName("intervalgf")->AsString;
                     //DataModule2->Lianoz->FieldByName("RR1")->AsString=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));

                    if (DataModule2->SqlSpec->FieldByName("RR3")->AsString=="True" & DataModule2->SqlSpec->FieldByName("RR2")->AsString=="True"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))){
                                      DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                                }
                              else {
                                   DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                              }

                     }
                     else if(DataModule2->SqlSpec->FieldByName("RR4")->AsString=="True" || DataModule2->SqlSpec->FieldByName("RR5")->AsString=="True") {
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))){
                                      DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                                }
                              else {
                                   DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                              }

                         }
                     else {
                      DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"));

                     }
                     DataModule2->Lianoz->FieldByName("C0_C1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"));
                     DataModule2->Lianoz->FieldByName("Date")->AsString=DataModule2->psiData->FieldByName("MakeDate")->AsString;
                     DataModule2->Lianoz->FieldByName("Date1")->AsString=DataModule2->psiData->FieldByName("MakeDate1")->AsString;
                     DataModule2->Lianoz->Post();
                    }
             DataModule2->psiData->Next();
         }


        DataModule2->Print->Active=true;
        DataModule2->Print->First();
        for (int i=0;i<DataModule2->Print->RecordCount;i++){
                if (DataModule2->Print->FieldByName("ID")->AsString==DataModule2->SqlSpec->FieldByName("PrintProfile")->AsString){
                      break;
                    }
               DataModule2->Print->Next();
           }
           WD=DataModule1->Options->FieldByName("ReportDir")->AsString;
        Protokol_Data->Protokol_Types->Active=true;
          Protokol_Data->Protokol_Types->First();
          for (int hh=0; hh<Protokol_Data->Protokol_Types->RecordCount;hh++){
                  if (Protokol_Data->Protokol_Types->FieldByName("Name")->AsString==edtProtokol->Text){
                    FieldName=Protokol_Data->Protokol_Types->FieldByName("Print_Field")->AsString;
                   break;
                  }
             Protokol_Data->Protokol_Types->Next();
          }
          Protokol_Data->Protokol_Types->Active=false;
          DataModule2->Print_Files->Active=true;
           DataModule2->Print_Files->First();
           for (int i=0; i<DataModule2->Print_Files->RecordCount; i++){
               if (DataModule2->Print->FieldByName(FieldName)->AsString==DataModule2->Print_Files->FieldByName("Name")->AsString) {
                  break;
               }
            DataModule2->Print_Files->Next();
           }

          TStream *FStream;
          FStream=DataModule2->Print_Files->CreateBlobStream(DataModule2->Print_Files->FieldByName("File"),bmRead);
          frxReport1->LoadFromStream(FStream);
          DataModule2->Print_Files->Active=false;

    }
    if (edtProtokol->Text=="Паспорт (Приложение)"){
        DataModule2->psiData->Active=false;
      DataModule2->psiData->SQL->Clear();


        DataModule2->Lianoz->Active=true;
        DataModule2->Lianoz->First();
            DataModule2->dopuski->Active=false;
        DataModule2->dopuski->SQL->Clear();
        DataModule2->TU->Active=false;
        DataModule2->TU->SQL->Clear();
        DataModule2->TU->SQL->Add("Select * from tu where TUName='"+DataModule2->SqlSpec->FieldByName("TU")->AsString+"'");
        DataModule2->TU->Active=true;
        DataModule2->dopuski->SQL->Add("Select * from dopuski where TUID='"+DataModule2->TU->FieldByName("TUIndex")->AsString+"'");
        DataModule2->dopuski->Active=true;

       DataModule2->psiData->SQL->Add(S);
       DataModule2->psiData->Active=true;
       DataModule2->psiData->First();
       for (int i=0;i<DataModule2->psiData->RecordCount;i++){
                  kl=false;
               if (DataModule2->SqlSpec->FieldByName("Ft")->AsString=="True" || DataModule2->SqlSpec->FieldByName("Ftgk")->AsString=="True"){
                  if (DataModule2->SqlSpec->FieldByName("Ftgk")->AsString=="False"){
                           if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){

                                                  if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))>Fmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF"))){
                                                      kl=true;
                                                  }

                                             }
                          if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
                                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"))<Fmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskF"))){
                                       kl=true;
                                  }
                            }
                     }
                     else {
                           if (DataModule2->SqlSpec->FieldByName("Fmax")->AsString!="no"){

                                                  if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"))>FnastrHz-FnastrHz*PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFtgk"))/100){
                                                      kl=true;
                                                  }

                                             }
                          if (DataModule2->SqlSpec->FieldByName("Fmin")->AsString!="no"){
                                 if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"))<-FnastrHz+FnastrHz*PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFtgk"))/100){
                                       kl=true;
                                  }
                            }



                     }
                 }
        if (DataModule2->SqlSpec->FieldByName("R")->AsString=="True" & DataModule2->SqlSpec->FieldByName("Rtgk")->AsString!="True"){
                  if (DataModule2->SqlSpec->FieldByName("Rtgk")->AsString!="False"){
             if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>Rmax-Rmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskR"))/100)){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))<Rmin+Rmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskR"))/100)){
                                    kl=true;
                              }
                  }

               }
               else if (DataModule2->SqlSpec->FieldByName("Rtgk")->AsString=="True"){
                    if (DataModule2->SqlSpec->FieldByName("Rmax")->AsString!="no"){
                   if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"))>Rmax-Rmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRtgk"))/100)){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Rmin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"))<Rmin+Rmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRtgk"))/100)){
                                    kl=true;
                              }
                  }


               }
           }
               if (DataModule2->SqlSpec->FieldByName("Smax")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))>Smax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSlope"))){
                                    kl=true;
                              }
                  }
                if (DataModule2->SqlSpec->FieldByName("Smin")->AsString!="no"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"))<Smin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSlope"))){
                                    kl=true;
                              }
                  }


              if (DataModule2->SqlSpec->FieldByName("Qmin")->AsString!="no"){
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))<Qmin+Qmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskQ"))/100)){
                               kl=true;
                              }
                }
               if (DataModule2->SqlSpec->FieldByName("Qmax")->AsString!="no"){
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"))>Qmax-Qmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskQ"))/100)){
                               kl=true;
                              }
                }
                if (DataModule2->SqlSpec->FieldByName("C0max")->AsString!="no"){
                            if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))>C0max-C0max*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskC0"))/100)){
                                kl=true;
                               }
                   }

                  if (DataModule2->SqlSpec->FieldByName("C0min")->AsString!="no"){
                                      if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"))<C0min+C0min*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskC0"))/100)){
                                             kl=true;
                                         }
                     }
                if (DataModule2->SqlSpec->FieldByName("Cqmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))>(Cqmax-Cqmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskCq"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Cqmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"))<(Cqmin+Cqmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskCq"))/100))){
                                    kl=true;
                              }
                      }

                 if (DataModule2->SqlSpec->FieldByName("FTmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))>(FTmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFT")))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("FTmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"))<(FTmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFT")))){
                                    kl=true;
                              }
                      }
                  if (DataModule2->SqlSpec->FieldByName("Rsp1")->AsString=="True"){
                 if (DataModule2->SqlSpec->FieldByName("Rsp1max")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))>(SRmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSR")))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Rsp1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"))<(SRmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskSR")))){
                                    kl=true;
                              }
                      }
                   }
                    if (DataModule2->SqlSpec->FieldByName("Fmaxmax")->AsString!="no"){
                                          if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))>(Fmaxmax-Fmaxmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Fminmin")->AsString!="no"){
                              if(fabs(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm")))<(Fminmin+Fminmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFi"))/100))){
                                    kl=true;
                              }
                      }

                   if (DataModule2->SqlSpec->FieldByName("RRmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))>(RRmax-RRmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRR"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("RRmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"))<(RRmin+RRmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRR"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Rmaxmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))>(Rmaxmax-Rmaxmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRmax"))/100))){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Rmaxmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))<(Rmaxmin+Rmaxmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskRmax"))/100))){
                                    kl=true;
                              }
                      }
                 if (DataModule2->SqlSpec->FieldByName("Mmax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))>Mmax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("Mmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"))<Mmin){
                                    kl=true;
                              }
                      }

                 if (DataModule2->SqlSpec->FieldByName("ShMax")->AsString!="no"){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))>ShMax){
                                              kl=true;
                                            }
                   }
               if (DataModule2->SqlSpec->FieldByName("ShMin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"))<ShMin){
                                    kl=true;
                              }
                      }
                  if (DataModule2->SqlSpec->FieldByName("RR1max")->AsString!="no"){
                                          //if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))>RR1max){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))>RR1max){

                                              kl=true;
                                            }
                   }
                if (DataModule2->SqlSpec->FieldByName("RR1min")->AsString!="no"){
                                          //if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"))<RR1min){
                                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"))<RR1min){
                                              kl=true;
                                            }
                   }
                  if (DataModule2->SqlSpec->FieldByName("Rc_Rbmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"))>Rc_Rbmax){
                                    kl=true;
                              }
                      }
                  if (DataModule2->SqlSpec->FieldByName("Tminmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))<Tminmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Tminmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"))>Tminmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("Tmaxmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))<Tmaxmin+PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Tmaxmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"))>Tmaxmax-PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskT"))){
                                    kl=true;
                              }
                      }
                     if (DataModule2->SqlSpec->FieldByName("Fptpmin")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))<(Fptpmin+Fptpmin*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Fptpmax")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"))>(Fptpmax-Fptpmax*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("Fptp_2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))<(Fptp2min+Fptp2min*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("Fptp_2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"))>(Fptp2max-Fptp2max*(PM_SafeAsFloat(DataModule2->SqlSpec->FieldByName("DopuskFptp"))/100))){
                                    kl=true;
                              }
                      }
                    if (DataModule2->SqlSpec->FieldByName("C0_C1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))<C0_C1min){
                                    kl=true;
                              }
                      }
                   if (DataModule2->SqlSpec->FieldByName("C0_C1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"))>C0_C1max){
                                    kl=true;
                              }
                      }
                            if (DataModule2->SqlSpec->FieldByName("Ft1min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))<Ft1min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft1max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"))>Ft1max){
                                    kl=true;
                              }
                      }
                       if (DataModule2->SqlSpec->FieldByName("Ft2min")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))<Ft2min){
                                    kl=true;
                              }
                      }
                         if (DataModule2->SqlSpec->FieldByName("Ft2max")->AsString!="no"){
                              if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"))>Ft2max){
                                    kl=true;
                              }
                      }
               if (kl==false){
                     for (int l=0; l<PMNameForm->viewNumber->Count; l++){
                            if (PMNameForm->viewNumber->Items->Strings[l]==DataModule2->psiData->FieldByName("N")->AsString){
                                if (PMNameForm->viewNumber->ItemState[l]!=0){
                                    kl=false;
                                    break;
                             }
                            }
                            else {
                             kl=true;
                            }
                     }
                 }

            if (!kl){
                      DataModule2->Protokol_Archive->Append();
                     DataModule2->Protokol_Archive->FieldByName("N")->AsString=DataModule2->psiData->FieldByName("N")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("File")->AsString=DataModule2->psiData->FieldByName("File")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("F")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"));
                     DataModule2->Protokol_Archive->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"));
                     DataModule2->Protokol_Archive->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"));
                     DataModule2->Protokol_Archive->FieldByName("Q")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"));
                     DataModule2->Protokol_Archive->FieldByName("RR")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"));
                     DataModule2->Protokol_Archive->FieldByName("R")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                     DataModule2->Protokol_Archive->FieldByName("FT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"));
                     DataModule2->Protokol_Archive->FieldByName("Ft1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"));
                     DataModule2->Protokol_Archive->FieldByName("Ft2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"));
                     DataModule2->Protokol_Archive->FieldByName("Measure_ID")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Measure_ID"));
                     DataModule2->Protokol_Archive->FieldByName("Measure_Protokol_ID")->AsString=Measure_Protokol_ID;
                     DataModule2->Protokol_Archive->FieldByName("Rmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"));
                     DataModule2->Protokol_Archive->FieldByName("Tmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"));
                     DataModule2->Protokol_Archive->FieldByName("Mono")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"));
                     DataModule2->Protokol_Archive->FieldByName("Spur")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"));
                     DataModule2->Protokol_Archive->FieldByName("Slope")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"));
                     DataModule2->Protokol_Archive->FieldByName("Shum")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"));
                      if(DataModule2->SqlSpec->FieldByName("Fptp_2")->AsString=="True"){
                      DataModule2->Protokol_Archive->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"));
                      }
                      else {
                     DataModule2->Protokol_Archive->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"));
                     }
                     DataModule2->Protokol_Archive->FieldByName("L")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("L"));
                     DataModule2->Protokol_Archive->FieldByName("Rc_Rb")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"));
                     DataModule2->Protokol_Archive->FieldByName("Tmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"));
                     DataModule2->Protokol_Archive->FieldByName("Fmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmax"));
                     DataModule2->Protokol_Archive->FieldByName("IT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"));
                     DataModule2->Protokol_Archive->FieldByName("Fmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmin"));
                     DataModule2->Protokol_Archive->FieldByName("Fmaxm")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"));
                     DataModule2->Protokol_Archive->FieldByName("Spc")->AsString=DataModule2->psiData->FieldByName("Spc")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("Operator")->AsString=DataModule2->psiData->FieldByName("Operator")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("Msk")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Protokol_Archive->FieldByName("intervalfg")->AsString=DataModule2->psiData->FieldByName("intervalgf")->AsString;
                     //DataModule2->Lianoz->FieldByName("RR1")->AsString=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                      if (DataModule2->SqlSpec->FieldByName("RR3")->AsString=="True" & DataModule2->SqlSpec->FieldByName("RR2")->AsString=="True"){
                           if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"))){
                                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                                }
                              else {
                                   DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                              }

                     }
                     else if(DataModule2->SqlSpec->FieldByName("RR4")->AsString=="True" || DataModule2->SqlSpec->FieldByName("RR5")->AsString=="True") {
                          if(PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"))>PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"))){
                                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                                }
                              else {
                                   DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                              }

                         }
                     else {
                      DataModule2->Protokol_Archive->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"));

                     }
                      DataModule2->Protokol_Archive->FieldByName("RR2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR2"));
                     DataModule2->Protokol_Archive->FieldByName("RR3")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR3"));
                     DataModule2->Protokol_Archive->FieldByName("RR4")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR4"));
                     DataModule2->Protokol_Archive->FieldByName("RR5")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR5"));
                     DataModule2->Protokol_Archive->FieldByName("C0_C1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"));
                      DataModule2->Protokol_Archive->FieldByName("Old")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Old"));
                     DataModule2->Protokol_Archive->Post();


                     DataModule2->Lianoz->Append();
                     int m=StrToIntDef(DataModule2->psiData->FieldByName("N")->AsString,0);
                     if (m!=0){
                     DataModule2->Lianoz->FieldByName("NN")->AsFloat=m;
                     }
                     DataModule2->Lianoz->FieldByName("PMI")->AsString=DataModule2->psiData->FieldByName("PMI")->AsString;
                     DataModule2->Lianoz->FieldByName("N")->AsString=DataModule2->psiData->FieldByName("N")->AsString;
                     DataModule2->Lianoz->FieldByName("F")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("F"));
                     DataModule2->Lianoz->FieldByName("Ftgk")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ftgk"));
                     DataModule2->Lianoz->FieldByName("C0")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0"));
                     DataModule2->Lianoz->FieldByName("Cq")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Cq"));
                     DataModule2->Lianoz->FieldByName("Q")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Q"));
                     DataModule2->Lianoz->FieldByName("RR")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R1R2"));
                     DataModule2->Lianoz->FieldByName("R")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                     DataModule2->Lianoz->FieldByName("Rtgk")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rtgk"));
                     DataModule2->Lianoz->FieldByName("FT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("FT"));
                     DataModule2->Lianoz->FieldByName("Ft1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft1"));
                     DataModule2->Lianoz->FieldByName("Ft2")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Ft2"));
                     DataModule2->Lianoz->FieldByName("Rmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"));
                     DataModule2->Lianoz->FieldByName("Tmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmax"));
                     DataModule2->Lianoz->FieldByName("Mono")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Mono"));
                     DataModule2->Lianoz->FieldByName("Spur")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Spur"));
                     DataModule2->Lianoz->FieldByName("Slope")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Slope"));
                     DataModule2->Lianoz->FieldByName("Shum")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Shum"));
                        if(DataModule2->SqlSpec->FieldByName("Fptp_2")->AsString=="True"){
                      DataModule2->Lianoz->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp_2"));
                      }
                      else {
                     DataModule2->Lianoz->FieldByName("Fptp")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fptp"));
                     }
                     DataModule2->Lianoz->FieldByName("L")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("L"));
                     DataModule2->Lianoz->FieldByName("Rc_Rb")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RcRb"));
                     DataModule2->Lianoz->FieldByName("Tmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Tmin"));
                     DataModule2->Lianoz->FieldByName("Fmaxm")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmaxm"));
                     DataModule2->Lianoz->FieldByName("IT")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("TurnOver"));
                     DataModule2->Lianoz->FieldByName("Fmax")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmax"));
                      DataModule2->Lianoz->FieldByName("Fmin")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Fmin"));
                     DataModule2->Lianoz->FieldByName("Spc")->AsString=DataModule2->psiData->FieldByName("Spc")->AsString;
                     DataModule2->Lianoz->FieldByName("Operator")->AsString=DataModule2->psiData->FieldByName("Operator")->AsString;
                     DataModule2->Lianoz->FieldByName("Msk")->AsString=DataModule2->psiData->FieldByName("Msk")->AsString;
                     DataModule2->Lianoz->FieldByName("intervalfg")->AsString=DataModule2->psiData->FieldByName("intervalgf")->AsString;
                     //DataModule2->Lianoz->FieldByName("RR1")->AsString=PM_SafeAsFloat(DataModule2->psiData->FieldByName("Rmax"))-PM_SafeAsFloat(DataModule2->psiData->FieldByName("R"));
                     DataModule2->Lianoz->FieldByName("RR1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("RR1"));
                     DataModule2->Lianoz->FieldByName("C0_C1")->AsFloat=PM_SafeAsFloat(DataModule2->psiData->FieldByName("C0_C1"));
                     DataModule2->Lianoz->FieldByName("Date")->AsString=DataModule2->psiData->FieldByName("MakeDate")->AsString;
                     DataModule2->Lianoz->FieldByName("Date1")->AsString=DataModule2->psiData->FieldByName("MakeDate1")->AsString;
                     DataModule2->Lianoz->Post();
                    }
             DataModule2->psiData->Next();
         }


        DataModule2->Print->Active=true;
        DataModule2->Print->First();
        for (int i=0;i<DataModule2->Print->RecordCount;i++){
                if (DataModule2->Print->FieldByName("ID")->AsString==DataModule2->SqlSpec->FieldByName("PrintProfile")->AsString){
                      break;
                    }
               DataModule2->Print->Next();
           }
           WD=DataModule1->Options->FieldByName("ReportDir")->AsString;
        Protokol_Data->Protokol_Types->Active=true;
          Protokol_Data->Protokol_Types->First();
          for (int hh=0; hh<Protokol_Data->Protokol_Types->RecordCount;hh++){
                  if (Protokol_Data->Protokol_Types->FieldByName("Name")->AsString==edtProtokol->Text){
                    FieldName=Protokol_Data->Protokol_Types->FieldByName("Print_Field")->AsString;
                   break;
                  }
             Protokol_Data->Protokol_Types->Next();
          }
          Protokol_Data->Protokol_Types->Active=false;
          DataModule2->Print_Files->Active=true;
           DataModule2->Print_Files->First();
           for (int i=0; i<DataModule2->Print_Files->RecordCount; i++){
               if (DataModule2->Print->FieldByName(FieldName)->AsString==DataModule2->Print_Files->FieldByName("Name")->AsString) {
                  break;
               }
            DataModule2->Print_Files->Next();
           }

          TStream *FStream;
          FStream=DataModule2->Print_Files->CreateBlobStream(DataModule2->Print_Files->FieldByName("File"),bmRead);
          frxReport1->LoadFromStream(FStream);
          DataModule2->Print_Files->Active=false;

    }


       frxReport1->PrepareReport(true);
       frxReport1->ShowPreparedReport();
       Lianoz->Close();
       DataModule1->DropLianozTable->Execute();
       DataModule1->DropStatTable->SQL->Clear();
DataModule1->DropStatTable->SQL->Add("Drop table IF EXISTS `Psi_stat_"+DataModule1->Dostup->FieldByName("ID")->AsString+"`");
DataModule1->DropStatTable->Execute();
*/
        if (edtProtokol->ItemIndex!=-1){
                ProtokolForm->edtProtokol->ItemIndex=edtProtokol->ItemIndex;
        }

ProtokolForm->ActionList1->Actions[17]->Execute();
}
//---------------------------------------------------------------------------


void __fastcall TPMForm::cmb_Protokol_IDChange(TObject *Sender)
{
edtProtokol->Enabled=true;
AnsiString MSK,Spc;
  AnsiString Measure_ID=cmb_ID->Text;
 DataModule2->psiData->Active=false;
 DataModule2->psiData->SQL->Clear();
 AnsiString Sql="Select * from psi_protokol_archive where Measure_Protokol_ID='"+cmb_Protokol_ID->Text+"'";
 DataModule2->psiData->SQL->Add(Sql);
 DataModule2->psiData->Active=true;
 if (DataModule2->psiData->RecordCount>0){
 DataModule2->psiData->First();
 MSK=DataModule2->psiData->FieldByName("MSK")->AsString;
 Spc=DataModule2->psiData->FieldByName("Spc")->AsString;
 VrProgressBar1->MaxValue=DataModule2->psiData->RecordCount;
 edtMsk->Clear();
 edtMsk->Items->Add(MSK);
 edtMsk->ItemIndex=0;
 edtSpc->Clear();
 edtSpc->Items->Add(Spc);
 edtSpc->ItemIndex=0;
 DataModule2->SqlSpec->Active=false;
DataModule2->SqlSpec->SQL->Clear();
DataModule2->SqlSpec->SQL->Add("Select * from  specification");
DataModule2->SqlSpec->Active=true;
DataModule2->SqlSpec->First();
for (int i=0;i<DataModule2->SqlSpec->RecordCount;i++){

        if (DataModule2->SqlSpec->FieldByName("Name")->AsString==Spc){

           break;
            }
        DataModule2->SqlSpec->Next();
      }

 btnPrint->Enabled=true;
 PNForm->viewNumber->Items->Clear();
 int k=0;
for (int i=0;i<DataModule2->psiData->RecordCount;i++){
             
             if (edt->Checked){
                        if  (DataModule2->psiData->FieldByName("Status")->AsString=="Годен" & DataModule2->psiData->FieldByName("Status2")->AsString=="Good"){
                                 PNForm->viewNumber->Items->Add(DataModule2->psiData->FieldByName("N")->AsString);
                                 if (DataModule2->psiData->FieldByName("PrintSelect")->AsString=="True"){
                                  PNForm->viewNumber->ItemState[k]=cbChecked;
                                  k++;
                                  }
                                  else {
                                    PNForm->viewNumber->ItemState[k]=cbUnchecked;
                                  }

                                 }
                  }
                 else{

                     PNForm->viewNumber->Items->Add(DataModule2->psiData->FieldByName("N")->AsString);
                      if (DataModule2->psiData->FieldByName("PrintSelect")->AsString=="True"){
                                  PNForm->viewNumber->ItemState[k]=cbChecked;
                                  k++;
                                  }
                                  else {
                                    PNForm->viewNumber->ItemState[k]=cbUnchecked;
                                  }

                    }


          DataModule2->psiData->Next();
          VrProgressBar1->Position=i+1;

      }

   edtProtokol->ItemIndex=PM_SafeAsFloat(DataModule2->psiData->FieldByName("ProtokolType_ID"));
  PNForm->lCount->Caption=FloatToStr(k);
  edtProtokol->Enabled=true;
  edtSpc->Enabled=true;
  btnNum->Enabled=true;



  }
}
//---------------------------------------------------------------------------

void __fastcall TPMForm::Action1Execute(TObject *Sender)
{
 edtProtokol->Enabled=true;
AnsiString MSK,Spc;
  AnsiString Measure_ID=cmb_ID->Text;
 DataModule2->psiData->Active=false;
 DataModule2->psiData->SQL->Clear();
 AnsiString Sql="Select * from psidata where Measure_ID='"+cmb_ID->Text+"'";
 DataModule2->psiData->SQL->Add(Sql);
 DataModule2->psiData->Active=true;
 if (DataModule2->psiData->RecordCount>0){
 DataModule2->psiData->First();
 MSK=DataModule2->psiData->FieldByName("MSK")->AsString;
 Spc=DataModule2->psiData->FieldByName("Spc")->AsString;
 VrProgressBar1->MaxValue=DataModule2->psiData->RecordCount;
 edtMsk->Clear();
 edtMsk->Items->Add(MSK);
 edtMsk->ItemIndex=0;
 edtSpc->Clear();
 edtSpc->Items->Add(Spc);
 edtSpc->ItemIndex=0;
 DataModule2->SqlSpec->Active=false;
DataModule2->SqlSpec->SQL->Clear();
DataModule2->SqlSpec->SQL->Add("Select * from  specification");
DataModule2->SqlSpec->Active=true;
DataModule2->SqlSpec->First();
for (int i=0;i<DataModule2->SqlSpec->RecordCount;i++){

        if (DataModule2->SqlSpec->FieldByName("Name")->AsString==Spc){

           break;
            }
        DataModule2->SqlSpec->Next();
      }

 btnPrint->Enabled=true;
 PNForm->viewNumber->Items->Clear();
 int k=0;
for (int i=0;i<DataModule2->psiData->RecordCount;i++){

             if (edt->Checked){
                        if  (DataModule2->psiData->FieldByName("Status")->AsString=="Годен" & DataModule2->psiData->FieldByName("Status2")->AsString=="Good"){
                                 PNForm->viewNumber->Items->Add(DataModule2->psiData->FieldByName("N")->AsString);
                                 if (DataModule2->psiData->FieldByName("PrintSelect")->AsString=="True"){
                                  PNForm->viewNumber->ItemState[k]=cbChecked;
                                  }
                                  else {
                                    PNForm->viewNumber->ItemState[k]=cbUnchecked;
                                  }
                                  k++;
                                 }
                  }
                 else{

                     PNForm->viewNumber->Items->Add(DataModule2->psiData->FieldByName("N")->AsString);
                      if (DataModule2->psiData->FieldByName("PrintSelect")->AsString=="True"){
                                  PNForm->viewNumber->ItemState[i]=cbChecked;
                                  }
                                  else {
                                    PNForm->viewNumber->ItemState[i]=cbUnchecked;
                                  }
                             k++;
                    }


          DataModule2->psiData->Next();
          VrProgressBar1->Position=i+1;
      }


  PNForm->lCount->Caption=FloatToStr(k);
  edtProtokol->Enabled=true;
  edtSpc->Enabled=true;
  btnNum->Enabled=true;

  }       
}
//---------------------------------------------------------------------------

void __fastcall TPMForm::cmb_IDKeyPress(TObject *Sender, char &Key)
{
        if (Key==13){
          ActionList1->Actions[0]->Execute();
        }
}
//---------------------------------------------------------------------------

void __fastcall TPMForm::edtMskKeyPress(TObject *Sender, char &Key)
{
if (Key==13){
ProtokolForm->edtMsk->Text=edtMsk->Text;
ProtokolForm->ActionList1->Actions[2]->Execute();
   SYSTEMTIME st;
GetLocalTime(&st);
AnsiString S,S1,S2,S3;
btnPrint->Enabled=true;
DataModule2->SqlSpec->Active=false;
DataModule2->SqlSpec->SQL->Clear();
DataModule2->SqlSpec->SQL->Add("Select * from  specification");
DataModule2->SqlSpec->Active=true;
DataModule2->SqlSpec->First();
VrProgressBar1->Position=0;
 S3="Select * from psidata where ";
       if (edtMsk->Text!="" || !edtMsk->Text.IsEmpty()){
       S3=S3+"msk='"+edtMsk->Text+"' ";

       }

       if (edtAn->Checked){
        S3=S3+"and Status2='Good' ";

       }
       if (edt->Checked){
       S3=S3+"and Status='Годен' ";

       }
       if (edtM->ItemIndex!=-1){

        S3=S3+"and `MSK-M`='"+edtM->Text+"' ";

       }
      if (cmb_ID->Text!=""){
        S3="Select * from psidata where Measure_ID='"+cmb_ID->Text+"' ";

       }
       S3=S3+"ORDER BY N";

DataModule2->psiData->Active=false;
DataModule2->psiData->SQL->Clear();
DataModule2->psiData->SQL->Add(S3);
DataModule2->psiData->Active=true;
DataModule2->psiData->First();
VrProgressBar1->MaxValue=DataModule2->psiData->RecordCount;
edtMsk->Items->Add(DataModule2->psiData->FieldByName("ProtokolN")->AsString);
 edtM->Items->Clear();
 cmb_ID->Items->Clear();
for (int i=0;i<DataModule2->psiData->RecordCount;i++){

              DataModule2->psiData->Next();
              VrProgressBar1->Position=i+1;


         int p=1;

          S1=DataModule2->psiData->FieldByName("MSK-M")->AsString;
          for (int j=0;j<edtM->Items->Count; j++){
               if (S1==edtM->Items->Strings[j]){
               p=0;
               break;
               }
             p=1;
          }
          if (p==1){
           edtM->Items->Add(S1);

          }
         int p1=1;
         S2=DataModule2->psiData->FieldByName("Measure_ID")->AsString;
         for (int j1=0;j1<cmb_ID->Items->Count; j1++){
               if (S2==cmb_ID->Items->Strings[j1]){
               p1=0;
               break;
               }
             p1=1;
          }
          if (p1==1){
           cmb_ID->Items->Add(S2);

          }
      }
int k=0;
 //cmb_ID->ItemIndex=0;
 for (int i=0;i<DataModule2->SqlSpec->RecordCount;i++){

        if (DataModule2->SqlSpec->FieldByName("Name")->AsString==DataModule2->psiData->FieldByName("Spc")->AsString){
           k=1;
           break;
            }
        DataModule2->SqlSpec->Next();
      }
  edtSpc->Text=DataModule2->SqlSpec->FieldByName("Name")->AsString;
 VrProgressBar1->Position=0;
DataModule2->psiData->Active=false;
DataModule2->psiData->SQL->Clear();
DataModule2->psiData->SQL->Add("Select * from psidata where msk='"+edtMsk->Text+"' ORDER BY N");
DataModule2->psiData->Active=true;
DataModule2->psiData->First();
VrProgressBar1->MaxValue=DataModule2->psiData->RecordCount;

PNForm->viewNumber->Items->Clear();
k=0;
for (int i=0;i<DataModule2->psiData->RecordCount;i++){
             
             if (edt->Checked){
                        if  (DataModule2->psiData->FieldByName("Status")->AsString=="Годен" & DataModule2->psiData->FieldByName("Status2")->AsString=="Good"){
                                 PNForm->viewNumber->Items->Add(DataModule2->psiData->FieldByName("N")->AsString);
                                 if (DataModule2->psiData->FieldByName("PrintSelect")->AsString=="True"){
                                  PNForm->viewNumber->ItemState[k]=cbChecked;
                                  k++;
                                  }
                                  else {
                                    PNForm->viewNumber->ItemState[k]=cbUnchecked;
                                  }

                                 }
                  }
                 else{

                     PNForm->viewNumber->Items->Add(DataModule2->psiData->FieldByName("N")->AsString);
                      if (DataModule2->psiData->FieldByName("PrintSelect")->AsString=="True"){
                                  PNForm->viewNumber->ItemState[k]=cbChecked;
                                  k++;
                                  }
                                  else {
                                    PNForm->viewNumber->ItemState[k]=cbUnchecked;
                                  }

                        }


          DataModule2->psiData->Next();
          VrProgressBar1->Position=i+1;
      }


  PNForm->lCount->Caption=FloatToStr(k);
    edtNewMsk->Text=edtMsk->Text+"ВП";
    edtNewFile->Text=FloatToStr(st.wDay)+FloatToStr(st.wMonth)+FloatToStr(st.wYear)+"VP.mdt";
    edtProtokol->Enabled=true;
    PNForm->Show();

}        
}
//---------------------------------------------------------------------------









void __fastcall TPMForm::edtProtokolChange(TObject *Sender)
{
 if (edtProtokol->ItemIndex!=-1){
  ProtokolForm->edtProtokol->ItemIndex=edtProtokol->ItemIndex;
  }        
}
//---------------------------------------------------------------------------


void __fastcall TPMForm::ID_ChangeExecute(TObject *Sender)
{
ProtokolForm->cmb_ID->Text=cmb_ID->Text;
  ProtokolForm->ActionList1->Actions[19]->Execute();
 edtProtokol->Enabled=true;
AnsiString MSK,Spc;
  AnsiString Measure_ID=cmb_ID->Text;
 DataModule2->psiData->Active=false;
 DataModule2->psiData->SQL->Clear();
 AnsiString Sql="Select * from psidata where Measure_ID='"+cmb_ID->Text+"'";
 DataModule2->psiData->SQL->Add(Sql);
 DataModule2->psiData->Active=true;
 if (DataModule2->psiData->RecordCount>0){
 DataModule2->psiData->First();
 MSK=DataModule2->psiData->FieldByName("MSK")->AsString;
 Spc=DataModule2->psiData->FieldByName("Spc")->AsString;
 VrProgressBar1->MaxValue=DataModule2->psiData->RecordCount;
 edtMsk->Clear();
 edtMsk->Items->Add(MSK);
 edtMsk->ItemIndex=0;
 edtSpc->Clear();
 edtSpc->Items->Add(Spc);
 edtSpc->ItemIndex=0;
 DataModule2->SqlSpec->Active=false;
DataModule2->SqlSpec->SQL->Clear();
DataModule2->SqlSpec->SQL->Add("Select * from  specification");
DataModule2->SqlSpec->Active=true;
DataModule2->SqlSpec->First();
for (int i=0;i<DataModule2->SqlSpec->RecordCount;i++){

        if (DataModule2->SqlSpec->FieldByName("Name")->AsString==Spc){

           break;
            }
        DataModule2->SqlSpec->Next();
      }

 btnPrint->Enabled=true;
 PNForm->viewNumber->Items->Clear();
 int k=0;
for (int i=0;i<DataModule2->psiData->RecordCount;i++){

             if (edt->Checked){
                        if  (DataModule2->psiData->FieldByName("Status")->AsString=="Годен" & DataModule2->psiData->FieldByName("Status2")->AsString=="Good"){
                                 PNForm->viewNumber->Items->Add(DataModule2->psiData->FieldByName("N")->AsString);
                                 if (DataModule2->psiData->FieldByName("PrintSelect")->AsString=="True"){
                                  PNForm->viewNumber->ItemState[k]=cbChecked;
                                  }
                                  else {
                                    PNForm->viewNumber->ItemState[k]=cbUnchecked;
                                  }
                                  k++;
                                 }
                  }
                 else{

                     PNForm->viewNumber->Items->Add(DataModule2->psiData->FieldByName("N")->AsString);
                      if (DataModule2->psiData->FieldByName("PrintSelect")->AsString=="True"){
                                  PNForm->viewNumber->ItemState[i]=cbChecked;
                                  }
                                  else {
                                    PNForm->viewNumber->ItemState[i]=cbUnchecked;
                                  }
                             k++;
                    }


          DataModule2->psiData->Next();
          VrProgressBar1->Position=i+1;
      }
edtOperator->Text=DataModule2->psiData->FieldByName("Operator")->AsString;
MType->Text=DataModule2->psiData->FieldByName("MachineType")->AsString;
SN->Text=DataModule2->psiData->FieldByName("Machine_Serial")->AsString;
//DataModule2->psiData->Active=false;
  PNForm->lCount->Caption=FloatToStr(k);
  edtProtokol->Enabled=true;
  edtSpc->Enabled=true;
  btnNum->Enabled=true;

  }
}
//---------------------------------------------------------------------------



