//ŠO FAILU GANDRĪZ VISU VEIDOJU PATI, AI IZMANTOJU TIKAI PIRMĀS FUNKCIJAS IZVEIDĒ, KUR NESAPRATU KĀDA IR SINTAKE, TĀLĀK PĒC PIRMĀS FUNKCIJAS PARAUGA VISU RAKSTĪJU PATI

//jauna lekcijās neapskatīta GUI bibliotēka FLTK, dod ievades un paziņojumu lodziņus vienkāršam GUI
#include <FL/fl_ask.H>
//iekļauj kripto.h failu, lai piekļūtu funkcijām
#include "kripto.h"

//funkcija encryptText teksta šifrēšanai, prasa tekstu un paroli, parāda šifrēto tekstu
void encryptText() {
    //lodziņš teksta ievadei, atgriež pointeri (adresi), kur teksts saglabāts (ŠO PALĪDZĒJA SAPRAST UN UZRAKSĪT AI)
    const char* input = fl_input("Ievadi tekstu:");
    //ja nospiests "Atcelt", atgriežas izvēlnē
    if (input == NULL)
        return;
    //uzreiz saglabā tekstu mainīgajā (nākamais lodziņš to pārrakstītu)
    string text = input;

    //lodziņš paroles ievadei (rāda •••), atgriež pointeri (adresi), kur parole saglabāta
    const char* passwordInput = fl_password("Ievadi paroli:");
    //ja nospiests "Atcelt", atgriežas izvēlnē
    if (passwordInput == NULL)
        return;
    //saglabā paroli mainīgajā
    string password = passwordInput;

    //mainīgie, kuros encryptData ierakstīs šifrētos baitus vai kļūdas tekstu
    byteArray result;
    string error;
    //ja izdevās, parāda šifrēto tekstu ievades lodziņā, lai to varētu nokopēt (ŠO PALĪDZĒJA SAPRAST UN UZRAKSĪT AI)
    if (encryptData(text, password, result, error))
        fl_input("Šifrētais teksts (nokopē to):", bytesToHex(result).c_str());
    //ja neizdevās, parāda kļūdas lodziņu
    else
        fl_alert("%s", error.c_str());
}

//funkcija decryptText teksta atšifrēšanai, prasa šifrēto hex tekstu un paroli, parāda atšifrēto tekstu
void decryptText() {
    //lodziņš šifrētā teksta ievadei, atgriež pointeri (adresi), kur teksts saglabāts
    const char* input = fl_input("Ievadi šifrēto tekstu:");
    //ja nospiests "Atcelt", atgriežas izvēlnē
    if (input == NULL)
        return;
    //saglabā tekstu mainīgajā
    string hexText = input;

    //lodziņš paroles ievadei
    const char* passwordInput = fl_password("Ievadi paroli:");
    //ja nospiests "Atcelt", atgriežas izvēlnē
    if (passwordInput == NULL)
        return;
    //saglabā paroli mainīgajā
    string password = passwordInput;

    //data - šifrētie baiti, text - atšifrētais teksts, error - kļūdas teksts
    byteArray data;
    string text, error;
    //ja hex tekstu nevar pārvērst baitos, parāda kļūdu
    if (!hexToBytes(hexText, data))
        fl_alert("Tas nav derīgs šifrēts teksts!");
    //ja atšifrēšana izdevās, parāda atšifrēto tekstu
    else if (decryptData(data, password, text, error))
        fl_message("Atšifrētais teksts: %s", text.c_str());
    //ja cita iemesla pēc neizdevās (piem. nepareiza parole), parāda kļūdu
    else
        fl_alert("%s", error.c_str());
}

//funkcija encryptFile faila šifrēšanai, prasa faila nosaukumu un paroli, saglabā kā .enc failu
void encryptFile() {
    //lodziņš faila nosaukuma ievadei, atgriež pointeri (adresi), kur nosaukums saglabāts
    const char* file = fl_input("Ievadi faila nosaukumu:");
    //ja nospiests "Atcelt", atgriežas izvēlnē
    if (file == NULL)
        return;
    //saglabā faila nosaukumu mainīgajā
    string fileName = file;

    //lodziņš paroles ievadei
    const char* passwordInput = fl_password("Ievadi paroli:");
    //ja