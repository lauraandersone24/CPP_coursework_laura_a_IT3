//ŠAJĀ FAILĀ VISU VARĒJU IZDARĪT PATI, KONSULTĒJOTIES AR LEKCIJU MATERIĀLIEM
//termināļa versijas izvēlnes funkciju prototipi
//pašas funkcijas ir failā terminal.cpp, bet main.cpp tās izsauc

//#ifndef aizsardzība, lai fails netiktu iekļauts divreiz (L8 s22-26)
#ifndef TERMINAL_H
#define TERMINAL_H

//funkcija encryptText, izvēlnes 1. punkts, prasa tekstu un paroli, nošifrē un izvada rezultātu hex formātā
void encryptText();

//funkcija decryptText, izvēlnes 2. punkts, prasa šifrēto hex tekstu un paroli, atšifrē un izvada tekstu
void decryptText();

//funkcija encryptFile, izvēlnes 3. punkts, nošifrē failu un saglabā rezultātu failā <nosaukums>.enc
void encryptFile();

//funkcija decryptFile, izvēlnes 4. punkts, atšifrē failu un saglabā rezultātu lietotāja norādītā failā
void decryptFile();

#endif