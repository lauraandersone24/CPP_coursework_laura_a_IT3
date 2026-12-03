//ŠAJĀ FAILĀ VISU VARĒJU IZDARĪT PATI, KONSULTĒJOTIES AR LEKCIJU MATERIĀLIEM

//pievienotas nepieciešamās bibliotēkas
//iostream ievadei izvadei
#include <iostream>
//string teksta saglabāšanai
#include <string>
//vector pielāgojamiem baitu masīviem
#include <vector>
//hripto.h šifrēšanas funkciju izmantošanai
#include "kripto.h"

using namespace std;

//funkcija encryptText, izvēlnes pirmā sadaļa, kas prasa tekstu un paroli, nošifrē un izvada rezultātu hex formātā
void encryptText() {
    //mainīgie kas glabās tekstu un paroli
    string text, password;
    //Lietotāja ievade, teksts
    cout << "Ievadi tekstu: ";
    //nolasa visu ievadīto tekstu ar atstarpēm
    getline(cin, text); 
    //validācija, ja teksts nav ievadīts, izvada paziņojumu un atgriežas izvēlnē
    if (text.size() == 0) {
        cout << "Kļūda: teksts nedrīkst būt tukšs!" << endl;
        return;
    }
    //ja teksts ir ievadīt, jāievada parole
    cout << "Ievadi paroli: ";
    //nolasa ievadīto paroli
    getline(cin, password);

    //mainīgais, kurā encryptData glabās šifrētos baits
    byteArray result;
    //mainīgais, kurā encryptData saglabās ķļūdas tekstu, ja nu rodas kļūda
    string error;
    //šifrē, ja neizdodas, izvada kļūdas tekstu un atgriežas izvēlnē
    if (!encryptData(text, password, result, error)) {
        cout << "Kļūda: " << error << endl;
        return;
    }
    //ja izdodas, izvada šifrēto tekstu uz ekrāna hex formātā
    cout << "Šifrēts teksts (saglabā to!):" << endl;
    cout << bytesToHex(result) << endl;
}

//funkcija decryptText, izvēlnes 2 sadaļa, kas prasa šifrēto hex tekstu un paroli, atšifrē un izvada tekstu
void decryptText() {
    //mainīgie, kas glabās šifrēto hex tekstu un paroli
    string hexText, password;
    //Lietotāja ievade, šifrētais teksts
    cout << "Ievadi šifrēto tekstu (hex): ";
    //nolasa visu ievadīto tekstu
    getline(cin, hexText);

    //mainīgais, kurā hexToBytes ieliks baitus
    byteArray data;
    //pārvērš hex tekstu baitos, ja tekstā ir citi simboli, izvada kļūdu un atgriežas izvēlnē
    if (!hexToBytes(hexText, data)) {
        cout << "Kļūda: tas nav derīgs hex teksts (atļauti tikai 0-9 un a-f)!" << endl;
        return;
    }
    //pārbauda, vai garums atbilst šifrētu datu formātam, ja nē, datos ir ķļūda
    if (!isValidLength(data.size())) {
        cout << "Kļūda: šifrētais teksts ir bojāts vai nepilnīgs!" << endl;
        return;
    }

    //ja dati ir derīgi, jāievada parole
    cout << "Ievadi paroli: ";
    //nolasa ievadīto paroli
    getline(cin, password);

    //mainīgie, kuros decryptData ierakstīs atšifrēto tekstu vai kļūdas tekstu
    string text, error;
    //atšifrē, ja neizdodas, izvada kļūdu un atgriežas izvēlnē
    if (!decryptData(data, password, text, error)) {
        cout << "Kļūda: " << error << endl;
        return;
    }
    //izvada atšifrēto tekstu ekrānā
    cout << "Atšifrēts teksts: " << text << endl;
}

//funkcija encryptFile, izvēlnes 3 punkts, kas nošifrē failu, rezultātu saglabā failā <nosaukums>.enc
void encryptFile() {
    //mainīgie, kas glabās faila nosaukumu un paroli
    string fileName, password;
    //Lietotājs ievada faila nosaukumu
    cout << "Ievadi faila nosaukumu: ";
    //nolasa faila nosaukumu
    getline(cin, fileName);
    //validācija, ja nosaukums nav ievadīts, izvada kļūdu un atgriežas izvēlnē
    if (fileName.size() == 0) {
        cout << "Kļūda: faila nosaukums nedrīkst būt tukšs!" << endl;
        return;
    }

    //mainīgais, kurā readFile ieliks faila saturu
    string content;
    //nolasa failu, ja to nevar atvērt, izvada kļūdu
    if (!readFile(fileName, content)) {
        cout << "Kļūda: failu \"" << fileName << "\" nevar atvērt (vai tas eksistē?)!" << endl;
        return;
    }
    //ja fails ir tukšs, nav ko šifrēt
    if (content.size() == 0) {
        cout << "Kļūda: fails ir tukšs!" << endl;
        return;
    }

    //jāievada parole
    cout << "Ievadi paroli: ";
    //nolasa paroli
    getline(cin, password);

    //mainīgie, kuros encryptData ierakstīs šifrētos baitus vai kļūdas tekstu
    byteArray result;
    string error;
    //šifrē faila saturu, ja neizdodas, izvada kļūdu
    if (!encryptData(content, password, result, error)) {
        cout << "Kļūda: " << error << endl;
        return;
    }

    //jaunā faila nosaukums, oriģinālais + ".enc"
    string newFileName = fileName + ".enc";
    //ieraksta šifrētos baitus jaunajā failā, &result[0] ir pirmā baita adrese, (char*) pārveido to tipā, ko prasa writeFile
    if (!writeFile(newFileName, (char*)&result[0], result.size())) {
        cout << "Kļūda: neizdevās izveidot failu \"" << newFileName << "\"!" << endl;
        return;
    }
    //paziņo, ka fails nošifrēts un cik baitu ir
    cout << "Fails nošifrēts: " << newFileName
         << " (" << result.size() << " baiti)" << endl;
}

//funkcija decryptFile, izvēlnes 4 punkts, kas atšifrē failu un saglabā rezultātu lietotāja norādītā failā
void decryptFile() {
    //mainīgie, kas glabās šifrētā faila nosaukumu, paroli un jaunā faila nosaukumu
    string fileName, password, newFileName;
    //Lietotāja ievade, šifrētā faila nosaukums
    cout << "Ievadi šifrētā faila nosaukumu: ";
    //nolasa lietotāja ievadi
    getline(cin, fileName);
    //validācija, ja nosaukums nav ievadīts, izvada kļūdu un atgriežas izvēlnē
    if (fileName.size() == 0) {
        cout << "Kļūda: faila nosaukums nedrīkst būt tukšs!" << endl;
        return;
    }

    //mainīgais, kurā readFile ieliks faila saturu
    string content;
    //nolasa failu; ja to nevar atvērt, izvada kļūdu
    if (!readFile(fileName, content)) {
        cout << "Kļūda: failu \"" << fileName << "\" nevar atvērt (vai tas eksistē?)!" << endl;
        return;
    }
    //pārbauda, vai fails vispār ir šifrēts
    if (!isValidLength(content.size())) {
        cout << "Kļūda: šis nav šifrēts fails vai tas ir bojāts!" << endl;
        return;
    }

    //jāievada parole
    cout << "Ievadi paroli: ";
    //nolasa paroli
    getline(cin, password);

    //jāievada, kur saglabāt atšifrēto failu
    cout << "Ievadi faila nosaukumu, kur saglabāt rezultātu: ";
    //nolasa faila nosaukumu
    getline(cin, newFileName);
    //validācija, ja nosaukums nav ievadīts, izvada kļūdu
    if (newFileName.size() == 0) {
        cout << "Kļūda: faila nosaukums nedrīkst būt tukšs!" << endl;
        return;
    }
    //validācija ja nu cenšas pārrakstīt šifrēto failu tajā pašā failā
    if (newFileName == fileName) {
        cout << "Kļūda: rezultātu nevar saglabāt tajā pašā failā!" << endl;
        return;
    }

    //faila saturs ir string, bet decryptData vajag byteArray, tāpēc pārkopē pa vienam baitam
    byteArray data;
    //cikls, kas iet cauri katram baitam un pārkopē tos
    for (char c : content)
        data.push_back(c);

    //mainīgie, kuros decryptData ierakstīs atšifrēto saturu vai kļūdas tekstu
    string text, error;
    //atšifrē, ja neizdodas, izvada kļūdu
    if (!decryptData(data, password, text, error)) {
        cout << "Kļūda: " << error << endl;
        return;
    }

        //ieraksta atšifrēto saturu jaunajā failā, &text[0] ir pirmā simbola adrese
    if (!writeFile(newFileName, &text[0], text.size())) {
        cout << "Kļūda: neizdevās izveidot failu \"" << newFileName << "\"!" << endl;
        return;
    }
    //izvada, ka fails atšifrēts un cik baitu tajā ir
    cout << "Fails atšifrēts: " << newFileName
         << " (" << text.size() << " baiti)" << endl;
}

//Galvenā funkcija ar izvēlnēm un funkciju izsaukšanām
int main() {
    //mainīgais, kurā glabājas lietotāja izvēle
    string choice;

    //Lietotāju termināļa interface
    while (true) {
        cout << endl;
        cout << "===== Šifrēšanas programma (AES-256-CBC) =====" << endl;
        cout << "1 - Šifrēt tekstu" << endl;
        cout << "2 - Atšifrēt tekstu" << endl;
        cout << "3 - Šifrēt failu" << endl;
        cout << "4 - Atšifrēt failu" << endl;
        cout << "0 - Iziet" << endl;
        cout << "Izvēle: ";

        //ja ievade beigusies, iziet no cikla
        if (!getline(cin, choice))
            break;

        //Atbilstoši izvēlētajai sadaļai, izsauc funkciju un izpilda darbību
        if (choice == "1")
            encryptText();
        else if (choice == "2")
            decryptText();
        else if (choice == "3")
            encryptFile();
        else if (choice == "4")
            decryptFile();
        else if (choice == "0")
            break;
        else
            cout << "Kļūda: nav tādas izvēles! Ievadi 1, 2, 3, 4 vai 0." << endl;
    }

    cout << "Programma beidz darbu." << endl;
    return 0;
}
