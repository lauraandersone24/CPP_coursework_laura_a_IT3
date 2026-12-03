//ŠO FAILU GANDRĪZ VISU VEIDOJU PATI, AI IZMANTOJU TIKAI PIRMĀS FUNKCIJAS IZVEIDĒ, KUR NESAPRATU KĀDA IR SINTAKE, TĀLĀK PĒC PIRMĀS FUNKCIJAS PARAUGA VISU

//jauna lekcijās neapskatīta GUI bibliotēka FLTK, dod ievades un paziņojumu lodziņus vienkāršam GUI
#include <FL/fl_ask.H>
//iekļauj kripto.h failu, lai piekļūtu funkcijām
#include "kripto.h"

//funkcija encryptText teksta šifrēšanai, prasa tekstu un paroli, parāda šifrēto tekstu
void encryptText() {
    //lodziņš teksta ievadei, atgriež pointeri (adresi), kur teksts saglabāts (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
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
    //ja izdevās, parāda šifrēto tekstu ievades lodziņā, lai to varētu nokopēt (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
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
    //ja nospiests "Atcelt", atgriežas izvēlnē
    if (passwordInput == NULL)
        return;
    //saglabā paroli mainīgajā
    string password = passwordInput;

    //content - faila saturs, error - kļūdas teksts, result - šifrētie baiti
    string content, error;
    byteArray result;
    //ja failu nevar nolasīt vai tas ir tukšs, parāda kļūdu
    if (!readFile(fileName, content) || content.size() == 0) {
        fl_alert("Failu nevar atvērt vai tas ir tukšs!");
        return;
    }
    //ja šifrēšana neizdevās, parāda kļūdu
    if (!encryptData(content, password, result, error)) {
        fl_alert("%s", error.c_str());
        return;
    }
    //jaunā faila nosaukums, oriģinālais + ".enc"
    string newFileName = fileName + ".enc";
    //ieraksta šifrētos baitus jaunajā failā, ja neizdodas, parāda kļūdu
    if (!writeFile(newFileName, (char*)&result[0], result.size()))
        fl_alert("Neizdevās izveidot failu!");
    //ja izdevās, paziņo jaunā faila nosaukumu
    else
        fl_message("Fails nošifrēts: %s", newFileName.c_str());
}

//funkcija decryptFile faila atšifrēšanai, prasa šifrētā faila nosaukumu un paroli, saglabā kā .dec failu
void decryptFile() {
    //lodziņš šifrētā faila nosaukuma ievadei
    const char* file = fl_input("Ievadi šifrētā faila nosaukumu:");
    //ja nospiests "Atcelt", atgriežas izvēlnē
    if (file == NULL)
        return;
    //saglabā faila nosaukumu mainīgajā
    string fileName = file;

    //lodziņš paroles ievadei
    const char* passwordInput = fl_password("Ievadi paroli:");
    //ja nospiests "Atcelt", atgriežas izvēlnē
    if (passwordInput == NULL)
        return;
    //saglabā paroli mainīgajā
    string password = passwordInput;

    //content - faila saturs, text - atšifrētais saturs, error - kļūdas teksts
    string content, text, error;
    //ja failu nevar nolasīt, parāda kļūdu
    if (!readFile(fileName, content)) {
        fl_alert("Failu nevar atvērt!");
        return;
    }
    //faila saturs ir string, bet decryptData vajag byteArray, tāpēc pārkopē pa vienam baitam
    byteArray data;
    for (char c : content)
        data.push_back(c);
    //ja atšifrēšana neizdevās (piem. nepareiza parole), parāda kļūdu
    if (!decryptData(data, password, text, error)) {
        fl_alert("%s", error.c_str());
        return;
    }
    //jaunā faila nosaukums, oriģinālais + ".dec"
    string newFileName = fileName + ".dec";
    //ieraksta atšifrēto saturu jaunajā failā, ja neizdodas, parāda kļūdu
    if (!writeFile(newFileName, &text[0], text.size()))
        fl_alert("Neizdevās izveidot failu!");
    //ja izdevās, paziņo jaunā faila nosaukumu
    else
        fl_message("Fails atšifrēts: %s", newFileName.c_str());
}

//galvenā funkcija ar izvēlnes lodziņiem
int main() {
    //FLTK pogu nosaukumi latviski
    fl_close = "Aizvērt";
    fl_cancel = "Atcelt";

    //cikls, kas atkārto izvēlni, līdz lietotājs izvēlas "Iziet"
    while (true) {
        //pirmā izvēle: 0 - Iziet, 1 - Teksts, 2 - Fails
        int what = fl_choice("Ar ko strādāsi?", "Iziet", "Teksts", "Fails");
        if (what == 0)
            break;

        //otrā izvēle: 0 - Atpakaļ, 1 - Šifrēt, 2 - Atšifrēt
        int action = fl_choice("Ko darīt?", "Atpakaļ", "Šifrēt", "Atšifrēt");
        if (action == 0)
            continue;

        //atkarībā no abām izvēlēm izsauc vajadzīgo funkciju
        if (what == 1 && action == 1)
            encryptText();
        else if (what == 1 && action == 2)
            decryptText();
        else if (what == 2 && action == 1)
            encryptFile();
        else
            decryptFile();
    }
    return 0;
}