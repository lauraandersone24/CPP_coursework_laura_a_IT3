//ŠAJĀ FAILĀ VISU VARĒJU IZDARĪT PATI, KONSULTĒJOTIES AR LEKCIJU MATERIĀLIEM


//Vajadzīgs, lai, ja nu gadījumā citā failā nejauši tas tiek iekļauts vairākas reizes, nebūtu mainīgo definēšanas kļūdas
#ifndef KRIPTO_H
#define KRIPTO_H

//Iekļaujs string un vector bibliotēkas, lai var izmantot string datu tipu un masīvus, kas paši pielāgo izmēru
#include <string>
#include <vector>

//lai nav jāraksta visur "std::"
using namespace std;
//lai nav jāraksta visur "vector<unsigned char>"
using byteArray = vector<unsigned char>;

//Konstantes
//16 random baiti, ko pievieno klāt parolei
const int randomBytes = 16;
//16 random baiti, ar kuriem vispār sāk šifrēt
const int startBytes = 16;
//Solis, cik baitus sifrē katrā reizē, ja ir mazāk par 16, papildina līdz 16
const int stepBytes = 16;
//atslēgas garums, ar kuru šifrē
const int keyBytes = 32;
//veidojot paroles atslēgu, programma aprēķinu atkārto 100000 reizes, lai būtu grūti uzminēt paroli
const int iterations = 100000;

//funkcija bytesToHex, kas atgriež hex tekstu no baitiem, izmantojot jau padoto masīvu
string bytesToHex(byteArray& bytes);

//funkcija hexToBytes pārvērš hex tekstu atpakaļ baitos un ieraksta tos padotajā masīvā (atgriež false, ja teksts nav derīgs hex)
bool hexToBytes(string& hexText, byteArray& bytes);

//funkcija readFile nolasa visu padotā faila saturu un ieraksta to padotajā mainīgajā, atgriež false, ja failu nevar atvērt
bool readFile(string& fileName, string& content);

//funkcija writeFile ieraksta padotajā failā length baitus, sākot no pointera data (datu sākuma), atgriež false, ja failu nevar izveidot
bool writeFile(string& fileName, char* data, int length);

//funkcija isValidLength pārbauda, vai datu garums atbilst šifrētu datu formātam (vismaz 48 baiti, šifrētā daļa dalās ar 16)
bool isValidLength(int length);

//galvenā šifrēšanas funkcija encryptData, nošifrē data ar password, rezultātu saglabā result, ja ir kļūda atgriež false un ieraksta kļūdas tekstu error
bool encryptData(string& data, string& password, byteArray& result, string& error);

//galvenā atšifrēšanas funkcija decryptData, atšifrē data ar password, rezultātu saglabā result, ja ir kļūda atgriež false un ieraksta kļūdas tekstu error
bool decryptData(byteArray& data, string& password, string& result, string& error);

#endif