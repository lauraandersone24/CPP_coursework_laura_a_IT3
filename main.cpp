//ŠAJĀ FAILĀ VISU DARĪJU PATI, KONSULTĒJOTIES AR LEKCIJU MATERIĀLIEM
//pievienotas nepieciešamās bibliotēkas
//iostream ievadei izvadei
#include <iostream>
//string teksta saglabāšanai
#include <string>
//terminal.h izvēlnes funkcijām (encryptText, decryptText, encryptFile, decryptFile)
#include "terminal.h"

using namespace std;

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
