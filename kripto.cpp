//ŠAJĀ FAILĀ LIELĀKO DAĻU SPĒJU IZDARĪT PATI, TAČU DAŽVIET KONSULLTĒJOS AR AI (TAS IR KODĀ NORĀDĪTS)
//iekļauj kripto.h failu
#include "kripto.h"

//bibliotēka priekš failu apstrādāšanas
#include <fstream>
//lekcijās neizmantotā bibliotēka, priekš atslēgas izveides no paroles un datu šifrēšanas un atšifrēšanas
#include <openssl/evp.h>
//lekcijās neizmantotā bibliotēka, priekš random baitu ģenerēšanas
#include <openssl/rand.h>

using namespace std;

//funkcija bytesToHex, kas pārvērš baitus tekstā, katrs baits kļūst par 2 simboliem
string bytesToHex(byteArray& bytes) {
    string hexSymbols = "0123456789abcdef";
    string result = "";
    //cikls, kas iet cauri visiem baitiem
    for (unsigned char b : bytes) {
        //pirmais simbols - cik reizes dalās ar 16, rezultātu pievieno teksta beigās
        result += hexSymbols[b / 16];
        //otrias simbols - atlikums, rezultātu pievieno teksta beigās
        result += hexSymbols[b % 16];
    }
    return result;
}

//funkcija hexSymbolValue atgriež hex simbola vērtību
int hexSymbolValue(char c) {
    //hex simbolu virkne, sanāk kopā 16 simboli
    string hexSymbols = "0123456789abcdef";
    //cikls, kas iet cauri visiem simboliem
    for (int i = 0; i < 16; i++) {
        //ja simbols ir atrasts, tad atrgiež tā vietu sarakstā (no 1-15)
        if (hexSymbols[i] == c)
            return i;
    }
    //simbols netika atrasts, tad tas nav hex simbols, atgriež -1
    return -1;
}

//funkcija hexToBytes pārvērš hex tekstu atpakaļ uz baitiem, un saglabā tos padotajā masīva bytes
bool hexToBytes(string& hexText, byteArray& bytes) {
    //nosaka kāds ir teksta garums (cik simbolu ir)
    int length = hexText.size();
    //ja garums nedalās ar 2, atgriež false (katrs baits ir 2 simboli)
    if (length % 2 != 0)
        return false;
    //iztukšo masīvu, lai garantētu, ka tur nav novecojusi info
    bytes.clear();
    //cikls, kas iet cauri tekstam pa pāriem (2 simboli = 1 baits)
    for (int i = 0; i < length; i += 2) {
        //pirmā simbola skaitlis
        int first = hexSymbolValue(hexText[i]);
        //otrā simbola skaitlis
        int second = hexSymbolValue(hexText[i + 1]);
        //ja kāds no simboliem nav hex, tad atgriež false
        if (first == -1 || second == -1)
            return false;
        //no iegūtā pāra saliek vienu baitu un to pievieno masīva beigās
        bytes.push_back(first * 16 + second);
    }
    return true;
}

//funkcija readFile, kas atver failu un nolasa faila saturu un saglabā mainīgajā content
bool readFile(string& fileName, string& content) {
    //Atver failu binārajā režīmā, lai to nolasītu (binārajā, jo tas var nolasīt jebkuru failu ne tikai tekstu)
    ifstream file(fileName, ios::in | ios::binary);
    //ja failu nevar atvērt, atgriež false
    if (!file)
        return false;
    //iztukšo mainīgo kurā liks saturu, lai nebūtu novecojis info
    content = "";
    //mainīgai, kas glabās vienu baitu
    char c;
    //Cikls, kas nolasa vienu baitu mainīgajā c, kas nebeidzās kamēr failu var nolasīt
    while (file.get(c))
        //pievieno nolasīto baita saturu beigās
        content += c;
    //aizver failu pēc veiksmīgas nolasīšanas
    file.close();
    return true;
}

//funkcija writeFile ieraksta failā length baitus, sākot no pointera data (sākuma), atgriež false, ja neizdodas
bool writeFile(string& fileName, char* data, int length) {
    //atver vai izveido, ja nav, failu rakstīšanai binārajā režīmā un, ja fails jau eksistē, tā saturs tiek izdzēsts
    ofstream file(fileName, ios::out | ios::binary);
    //ja failu nevar izveidot, atgriež false
    if (!file)
        return false;
    //ieraksta failā length baitus, sākot no data
    file.write(data, length);
    //pārbauda, vai rakstīšana sanāca
    bool success = file.good();
    //aizver failu
    file.close();
    return success;
}

//funkcija isValidLength pārbauda, vai datu garums atbilst šifrētu datu formātam
bool isValidLength(int length) {
    //aprēķina sākuma daļas garumu ar randomBytes + startBytes = 32 baiti
    int startPart = randomBytes + startBytes;    
    //ja dati ir īsāki par sākuma daļu + vienu soli (32 + 16 = 48), tie nav derīgi
    if (length < startPart + stepBytes)
        return false;
    //šifrētās daļas garumam jādalās ar 16, savādāk dati nav derīgi
    if ((length - startPart) % stepBytes != 0)
        return false;
    //garums ir derīgs
    return true;
}

//AR AI PALĪDZĪBU (TAS NORĀDĪTS PIE KODA RINDĀM)
//funkcija createKey no paroles un random baitiem uztaisa 32 baitu atslēgu; atgriež false, ja neizdodas
bool createKey(string& password, unsigned char* randomData, unsigned char* key) {
    //OpenSSL funkcija, kas uztaisa atslēgu (ŠO PALĪDZĒJA DEFINĒT AI)
    int result = PKCS5_PBKDF2_HMAC(
        //Padod paroli un tās garumu, c_str() pārvērš string par C stila tekstu, savākās openSSL nesaprot (ŠO PALĪDZĒJA SAPRAST UZ UZRAKSTĪT AI)
        password.c_str(), password.size(),  
        //padod random baitus un to skaitu (16) (ŠO PALĪDZĒJA SAPRAST UN UZRAKSĪT AI)
        randomData, randomBytes,
        //cik reizes atkārtoti pārrēķināt (100 000) (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
        iterations,
        //ar kādu metodi pārrēķināt(SHA-256) (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
        EVP_sha256(),
        //atslēgas garums (32) un kur to ielikt (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
        keyBytes, key);
    //atgriež true, ja OpenSSL atbildēja ar 1 (izdevās)
    return result == 1;
}

//AR AI PALĪDZĪBU (TAS NORĀDĪTS PIE KODA RINDĀM)
//funkcija encrypt nošifrē tekstu ar atslēgu un sākuma datiem, atgriež šifrētos baitus (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
byteArray encrypt(string& text, unsigned char* key, unsigned char* startData) {
    //sagatavo OpenSSL binliotēku šifrēšanai, izveido vietu, kur to darīt (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    //padod OpenSSL, ka jāšifrē ar AES-256-CBC metodi, ar konkrēto atslēgu un konkrētiem sākuma datiem (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
    EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, startData);

    //Sagatavo masīvu, kurā saglabāt rezultātus (teksta garums un 16 baitu apstrādes solis) (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
    byteArray buffer(text.size() + stepBytes);
    //mainīgie, kuros OpenSSL ierakstīs, cik baitu nošifrēja (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
    int length1 = 0, length2 = 0;

    //šifrē visus pilnos 16 baitu soļus, saglabā buffer, length1 saglabā, cik baitu nošifrēja (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
    EVP_EncryptUpdate(ctx, &buffer[0], &length1, (unsigned char*)&text[0], text.size());
    //atlikušos baitus papildina līdz 16 un nošifrē, raksta aiz jau nošifrētā, length2 saglabā, cik baitu (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
    EVP_EncryptFinal_ex(ctx, &buffer[length1], &length2);
    //kad teksts ir nošifrēts un saglabāts, atbrīvo OpenSSL šifrēšanas vietu (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
    EVP_CIPHER_CTX_free(ctx);

    //buffer var būt garāks par vajadzīgo info, tāpēc nokopē tikai īstos nošifrētos baitus (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
    byteArray result;
    for (int i = 0; i < length1 + length2; i++)
        result.push_back(buffer[i]);
    return result;
}

//funkcija decrypt atšifrē šifrētos baitus ar atslēgu un sākuma datiem, tekstu ieraksta text, atgriež false, ja neizdodas
bool decrypt(byteArray& encrypted, unsigned char* key, unsigned char* startData, string& text) {
    //sagatavo OpenSSL bibliotēku atšifrēšanai, izveido vietu, kur to darīt
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    //padod OpenSSL, ka jāatšifrē ar to pašu AES-256-CBC metodi, kā šifrējot, ar konkrēto atslēgu un sākuma datiem
    EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, startData);

    //Sagatavo masīvu, kurā saglabāt rezultātus (šifrēto datu garums + 16 baitu apstrādes solis)
    byteArray buffer(encrypted.size() + stepBytes);
    //mainīgie, kuros OpenSSL ierakstīs, cik baitu atšifrēja
    int length1 = 0, length2 = 0;

    //atšifrē pilnos 16 baitu soļus, saglabā buffer, length1 saglabā cik baitu, result1 saglabā vai izdevās (1)
    int result1 = EVP_DecryptUpdate(ctx, &buffer[0], &length1, &encrypted[0], encrypted.size());
    //atšifrē pēdējo soli un noņem papildinājumu, raksta aiz jau atšifrētā, length2 saglabā cik baitu, result2 saglabā vai izdevās (1)
    int result2 = EVP_DecryptFinal_ex(ctx, &buffer[length1], &length2);
    //kad teksts ir atšifrēts un saglabāts, atbrīvo OpenSSL šifrēšanas vietu
    EVP_CIPHER_CTX_free(ctx);

    //ja viens no soļiem neizdevās, atgriež false
    if (result1 != 1 || result2 != 1)
        return false;

    //iztukšo mainīgo text, kurā liks atšifrēto tekstu
    text = "";
    //cikls, kas iet cauri atšifrētajiem baitiem
    for (int i = 0; i < length1 + length2; i++)
        //katru atšifrēto baitu pievieno mainīgajam text
        text += buffer[i];
    return true;
}

//AR AI PALĪDZĪBU (TAS NORĀDĪTS PIE KODA RINDĀM)
//Galvenā šifrēšanas funkcija encryptData, nofšifrē datus ar password, rezultātu saglabā result
bool encryptData(string& data, string& password, byteArray& result, string& error) {
    //Validācija, pārbauda vai ir dati un parole, jo, ja to nav, nevar veikt tālākas darbības
    if (data.size() == 0) {
        error = "Nav datu, ko šifrēt!";
        return false;
    }
    if (password.size() == 0) {
        error = "Parole nedrīkst būt tukša!";
        return false;
    }

    //masīvi random baitiem: 16 baiti parolei un 16 baiti šifrēšanas sākumam (konkstantes nodefinētas kripto.h) 
    unsigned char randomData[randomBytes];
    unsigned char startData[startBytes];

    //aizpilda abus masīvus ar random baitiem (OpenSSL), ja neizdodas, atgriež false (ŠO PALĪDZĒJA SAPRAST UN UZRAKSTĪT AI)
    if (RAND_bytes(randomData, randomBytes) != 1 || RAND_bytes(startData, startBytes) != 1) {
        error = "Neizdevās ģenerēt random baitus!";
        return false;
    }

    //masīvs atslēgai (32 baiti), konstante definēta kripto.h
    unsigned char key[keyBytes];
    //no paroles un random baitiem izveido atslēgu, ja neizdodas, atgriež false
    if (!createKey(password, randomData, key)) {
        error = "Neizdevās izveidot atslēgu!";
        return false;
    }

    //nošifrē datus ar atslēgu un sākuma datiem
    byteArray encrypted = encrypt(data, key, startData);

    //iztukšo result un saliek tajā randomData + startData + šifrētie dati
    result.clear();
    //pievieno 16 random baitus
    for (int i = 0; i < randomBytes; i++)
        result.push_back(randomData[i]);
    //pievieno 16 sākuma baitus
    for (int i = 0; i < startBytes; i++)
        result.push_back(startData[i]);
    //pievieno šifrētos datus
    for (unsigned char b : encrypted)
        result.push_back(b);
    return true;
}

//Galvenā atšifrēšanas funkcija decryptData, atfšifrē datus ar password, rezultātu saglabā result
bool decryptData(byteArray& data, string& password, string& result, string& error) {
    //Validācija, pārbauda vai dati vispār ir šifrētu un nav bojāti, vai parole nav tukša
    if (!isValidLength(data.size())) {
        error = "Dati nav šifrēti ar šo programmu vai ir bojāti!";
        return false;
    }
    if (password.size() == 0) {
        error = "Parole nedrīkst būt tukša!";
        return false;
    }

    //pointeris uz random baitu sākumu (vieta 0, jo pirmie ir random baiti)
    unsigned char* randomData = &data[0];
    //pointeris uz sākuma baitu sākumu (vieta 16, jo tur sākās baitu sākums)
    unsigned char* startData = &data[randomBytes];

    //tukšs masīvs šifrētajam tekstam
    byteArray encrypted;
    //nolasa, cik baitu ir visos datos
    int length = data.size();
    //cikls sākās randomBytes + startBytes, jo tikai pēc tam sākas reālais šifrētais teksts
    for (int i = randomBytes + startBytes; i < length; i++)
        //katru baitu ievieto masīvā
        encrypted.push_back(data[i]);

    //izveido tukšu 32 baitu masīvu atslēgai
    unsigned char key[keyBytes];
    //no paroles un tiem pašiem random baitiem izveido atslēgu
    if (!createKey(password, randomData, key)) {
        error = "Neizdevās izveidot atslēgu!";
        return false;
    }

    //atšifrē, bet ja neizdodas, tas jābūt, ka parole ir nepareiza
    if (!decrypt(encrypted, key, startData, result)) {
        error = "Nepareiza parole!";
        return false;
    }
    return true;
}