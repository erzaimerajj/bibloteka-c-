#include <iostream>
#include <string>
using namespace std;

// Konstante: madhesite maksimale te vargjeve
const int MAX_LIBRA = 100;
const int MAX_ANETARE = 50;
const int MAX_HUAZIME = 5;


// Klasa Libri ruan te dhenat e nje libri.
class Libri {
private:
    string titulli;
    string autori;
    int isbn;       // id e librit
    int kopjet;     // kopjet e librit per huazim

public:
    Libri() {
        titulli = "";
        autori = "";
        isbn = 0;
        kopjet = 0;
    }

    // krijimi i librit me te dhenat qe fut perdorusi
    Libri(string t, string a, int i, int k) {
        titulli = t;
        autori = a;
        isbn = i;
        kopjet = k;
    }

    string getTitulli() { return titulli; }
    string getAutori() { return autori; }
    int getIsbn() { return isbn; }
    int getKopjet() { return kopjet; }

    // ndryshimi i kopjeve tlibrit
    void setKopjet(int k) {
        if (k >= 0) {
            kopjet = k;
        }
    }

    void shfaq() {
        cout << "ISBN: " << isbn << " | " << titulli << " | " << autori
             << " | Kopje: " << kopjet << endl;
    }
};


// Klasa Anetari ruan te dhenat e nje anetari te bibliotekes dhe vargun e isbn tlibrav thuazum

class Anetari {

private:
    int id;
    string emri;
    int huazuar[MAX_HUAZIME];
    int nrHuazuar;

public:
    Anetari() {
        id = 0;
        emri = "";
        nrHuazuar = 0;
    }

    Anetari(int i, string e) {
        id = i;
        emri = e;
        nrHuazuar = 0;
    }

    int getId() { return id; }
    string getEmri() { return emri; }
    int getNrHuazuar() { return nrHuazuar; }

    // Kthen ISBN-ne e librit te huazuar
    int getHuazuar(int i) {
        if (i >= 0 && i < nrHuazuar) {
            return huazuar[i];
        }
        return -1;
    }

    // Shton nje liber t'huazum
    bool shtoHuazim(int isbn) {
        if (nrHuazuar >= MAX_HUAZIME) {
            return false;
        }
        huazuar[nrHuazuar] = isbn;
        nrHuazuar++;
        return true;
    }

    // heqja e librit nga librat e huazum
    bool hiqHuazim(int isbn) {
        for (int i = 0; i < nrHuazuar; i++) {
            if (huazuar[i] == isbn) {
                // Zhvendosim elementet pas tij nga nje pozite majtas
                for (int j = i; j < nrHuazuar - 1; j++) {
                    huazuar[j] = huazuar[j + 1];
                }
                nrHuazuar--;
                return true;
            }
        }
        return false;
    }

    // Shfaqja e t'dhenave te anetarit
    void shfaq() {
        cout << "ID: " << id << " | " << emri
             << " | Libra te huazuar: " << nrHuazuar << endl;
    }
};


// menaxhon librat, anetaret dhe huazimet
class Biblioteka {

private:
    Libri libra[MAX_LIBRA];
    int nrLibrave;
    Anetari anetaret[MAX_ANETARE];
    int nrAnetareve;
    int huazimet[MAX_ANETARE][MAX_LIBRA];

    int gjejLibrin(int isbn) {
        for (int i = 0; i < nrLibrave; i++) {
            if (libra[i].getIsbn() == isbn) {
                return i;
            }
        }
        return -1;
    }

    int gjejAnetarin(int id) {
        for (int i = 0; i < nrAnetareve; i++) {
            if (anetaret[i].getId() == id) {
                return i;
            }
        }
        return -1;
    }

public:
    Biblioteka() {
        nrLibrave = 0;
        nrAnetareve = 0;
        for (int i = 0; i < MAX_ANETARE; i++) {
            for (int j = 0; j < MAX_LIBRA; j++) {
                huazimet[i][j] = 0;
            }
        }
    }

    // shtimi i nje libri te ri
    bool shtoLibr(Libri l) {
        if (nrLibrave >= MAX_LIBRA || gjejLibrin(l.getIsbn()) != -1) {
            return false;
        }
        libra[nrLibrave] = l;
        nrLibrave++;
        return true;
    }

    // regjistrimi i nje anetari te ri
    bool shtoAnetar(Anetari a) {
        if (nrAnetareve >= MAX_ANETARE || gjejAnetarin(a.getId()) != -1) {
            return false;
        }
        anetaret[nrAnetareve] = a;
        nrAnetareve++;
        return true;
    }

    // Shfaq t'gjithe librave
    void shfaqLibrat() {
        if (nrLibrave == 0) {
            cout << "Nuk ka libra." << endl;
            return;
        }
        for (int i = 0; i < nrLibrave; i++) {
            libra[i].shfaq();
        }
    }

    // search i librit
    void kerkoLibr(string tekst) {
        bool gjetur = false;
        for (int i = 0; i < nrLibrave; i++) {
            if (libra[i].getTitulli().find(tekst) != string::npos ||
                libra[i].getAutori().find(tekst) != string::npos) {
                libra[i].shfaq();
                gjetur = true;
            }
        }
        if (!gjetur) {
            cout << "Asnje rezultat." << endl;
        }
    }

    // huazimi i librit
    bool huazoLibr(int idAnetari, int isbn) {
        int a = gjejAnetarin(idAnetari);
        int l = gjejLibrin(isbn);
        if (a == -1 || l == -1) return false;
        if (libra[l].getKopjet() == 0) return false;
        if (!anetaret[a].shtoHuazim(isbn)) return false;

        libra[l].setKopjet(libra[l].getKopjet() - 1);
        huazimet[a][l]++;
        return true;
    }

    // kthimi i librit
    bool ktheLibr(int idAnetari, int isbn) {
        int a = gjejAnetarin(idAnetari);
        int l = gjejLibrin(isbn);
        if (a == -1 || l == -1) return false;
        if (!anetaret[a].hiqHuazim(isbn)) return false; //jo libri i huazum

        libra[l].setKopjet(libra[l].getKopjet() + 1);
        return true;
    }

    // huazimet aktuale
    void shfaqHuazimet(int idAnetari) {
        int a = gjejAnetarin(idAnetari);
        if (a == -1) {
            cout << "Anetari nuk u gjet." << endl;
            return;
        }
        if (anetaret[a].getNrHuazuar() == 0) {
            cout << "Ky anetar nuk ka libra te huazuar." << endl;
            return;
        }
        for (int i = 0; i < anetaret[a].getNrHuazuar(); i++) {
            int l = gjejLibrin(anetaret[a].getHuazuar(i));
            if (l != -1) {
                libra[l].shfaq();
            }
        }
    }

    // statistikat e biblotekes
    int getNrLibrave() { return nrLibrave; }
    int getNrAnetareve() { return nrAnetareve; }
    string getTitulliLibrit(int i) { return libra[i].getTitulli(); }
    string getEmriAnetarit(int i) { return anetaret[i].getEmri(); }
    int getHuazimi(int anetari, int libri) { return huazimet[anetari][libri]; }

};

// Shfaq matricen e huazimeve
void shfaqMatricen(Biblioteka &b) { // "&b" sa mos me kriju kopje tkrejt biblotekes per libra kshtu eshte si referenc ose kursim memorie
    if (b.getNrLibrave() == 0 || b.getNrAnetareve() == 0) {
        cout << "Nuk ka te dhena." << endl;
        return;
    }
    cout << "Matrica e huazimeve (rreshti = anetari, kolona = libri):" << endl;
    for (int i = 0; i < b.getNrAnetareve(); i++) {
        cout << b.getEmriAnetarit(i) << ":\t";
        for (int j = 0; j < b.getNrLibrave(); j++) {
            cout << b.getHuazimi(i, j) << " ";
        }
        cout << endl;
    }
}

// Gjen librin me te huazuar
void librIMeIHuazuar(Biblioteka &b) {
    int maksimumi = 0;
    int indeksi = -1;
    for (int j = 0; j < b.getNrLibrave(); j++) {
        int shuma = 0;
        for (int i = 0; i < b.getNrAnetareve(); i++) {
            shuma = shuma + b.getHuazimi(i, j);
        }
        if (shuma > maksimumi) {
            maksimumi = shuma;
            indeksi = j;
        }
    }
    if (indeksi == -1) {
        cout << "Asnje liber nuk eshte huazuar ende." << endl;
    } else {
        cout << "Libri me i huazuar: " << b.getTitulliLibrit(indeksi)
             << " (" << maksimumi << " here)" << endl;
    }
}

// Gjen anetarin me aktiv
void anetariMeAktiv(Biblioteka &b) {
    int maksimumi = 0;
    int indeksi = -1;
    for (int i = 0; i < b.getNrAnetareve(); i++) {
        int shuma = 0;
        for (int j = 0; j < b.getNrLibrave(); j++) {
            shuma = shuma + b.getHuazimi(i, j);
        }
        if (shuma > maksimumi) {
            maksimumi = shuma;
            indeksi = i;
        }
    }
    if (indeksi == -1) {
        cout << "Asnje anetar nuk ka huazuar ende." << endl;
    } else {
        cout << "Anetari me aktiv: " << b.getEmriAnetarit(indeksi)
             << " (" << maksimumi << " huazime)" << endl;
    }
}


// Shfaq menynë kryesore
void shfaqMenune() {
    cout << "\n===== BIBLIOTEKA =====" << endl;
    cout << "1. Shto liber" << endl;
    cout << "2. Shfaq te gjithe librat" << endl;
    cout << "3. Kerko liber (titull / autor)" << endl;
    cout << "4. Regjistro anetar" << endl;
    cout << "5. Huazo liber" << endl;
    cout << "6. Kthe liber" << endl;
    cout << "7. Shfaq librat e huazuar nga nje anetar" << endl;
    cout << "8. Statistika" << endl;
    cout << "0. Dil" << endl;
    cout << "Zgjedhja: ";
}

// menyja ekzekutohet deri sa perdorusi zgjedh "0"
#include <iostream>
#include <string>
using namespace std;

// Konstante: madhesite maksimale te vargjeve
const int MAX_LIBRA = 100;
const int MAX_ANETARE = 50;
const int MAX_HUAZIME = 5;


// Klasa Libri ruan te dhenat e nje libri.
class Libri {
private:
    string titulli;
    string autori;
    int isbn;       // id e librit
    int kopjet;     // kopjet e librit per huazim

public:
    Libri() {
        titulli = "";
        autori = "";
        isbn = 0;
        kopjet = 0;
    }

    // krijimi i librit me te dhenat qe fut perdorusi
    Libri(string t, string a, int i, int k) {
        titulli = t;
        autori = a;
        isbn = i;
        kopjet = k;
    }

    string getTitulli() { return titulli; }
    string getAutori() { return autori; }
    int getIsbn() { return isbn; }
    int getKopjet() { return kopjet; }

    // ndryshimi i kopjeve tlibrit
    void setKopjet(int k) {
        if (k >= 0) {
            kopjet = k;
        }
    }

    void shfaq() {
        cout << "ISBN: " << isbn << " | " << titulli << " | " << autori
             << " | Kopje: " << kopjet << endl;
    }
};


// Klasa Anetari ruan te dhenat e nje anetari te bibliotekes dhe vargun e isbn tlibrav thuazum

class Anetari {
private:
    int id;
    string emri;
    int huazuar[MAX_HUAZIME];
    int nrHuazuar;

public:
    Anetari() {
        id = 0;
        emri = "";
        nrHuazuar = 0;
    }

    Anetari(int i, string e) {
        id = i;
        emri = e;
        nrHuazuar = 0;
    }

    int getId() { return id; }
    string getEmri() { return emri; }
    int getNrHuazuar() { return nrHuazuar; }

    // Kthen ISBN-ne e librit te huazuar
    int getHuazuar(int i) {
        if (i >= 0 && i < nrHuazuar) {
            return huazuar[i];
        }
        return -1;
    }

    // Shton nje liber t'huazum
    bool shtoHuazim(int isbn) {
        if (nrHuazuar >= MAX_HUAZIME) {
            return false;
        }
        huazuar[nrHuazuar] = isbn;
        nrHuazuar++;
        return true;
    }

    // heqja e librit nga librat e huazum
    bool hiqHuazim(int isbn) {
        for (int i = 0; i < nrHuazuar; i++) {
            if (huazuar[i] == isbn) {
                // Zhvendosim elementet pas tij nga nje pozite majtas
                for (int j = i; j < nrHuazuar - 1; j++) {
                    huazuar[j] = huazuar[j + 1];
                }
                nrHuazuar--;
                return true;
            }
        }
        return false;
    }

    // Shfaqja e t'dhenave te anetarit
    void shfaq() {
        cout << "ID: " << id << " | " << emri
             << " | Libra te huazuar: " << nrHuazuar << endl;
    }
};


// menaxhon librat, anetaret dhe huazimet
class Biblioteka {
private:
    Libri libra[MAX_LIBRA];
    int nrLibrave;
    Anetari anetaret[MAX_ANETARE];
    int nrAnetareve;
    int huazimet[MAX_ANETARE][MAX_LIBRA];

    int gjejLibrin(int isbn) {
        for (int i = 0; i < nrLibrave; i++) {
            if (libra[i].getIsbn() == isbn) {
                return i;
            }
        }
        return -1;
    }

    int gjejAnetarin(int id) {
        for (int i = 0; i < nrAnetareve; i++) {
            if (anetaret[i].getId() == id) {
                return i;
            }
        }
        return -1;
    }

public:
    Biblioteka() {
        nrLibrave = 0;
        nrAnetareve = 0;
        for (int i = 0; i < MAX_ANETARE; i++) {
            for (int j = 0; j < MAX_LIBRA; j++) {
                huazimet[i][j] = 0;
            }
        }
    }

    // shtimi i nje libri te ri
    bool shtoLibr(Libri l) {
        if (nrLibrave >= MAX_LIBRA || gjejLibrin(l.getIsbn()) != -1) {
            return false;
        }
        libra[nrLibrave] = l;
        nrLibrave++;
        return true;
    }

    // regjistrimi i nje anetari te ri
    bool shtoAnetar(Anetari a) {
        if (nrAnetareve >= MAX_ANETARE || gjejAnetarin(a.getId()) != -1) {
            return false;
        }
        anetaret[nrAnetareve] = a;
        nrAnetareve++;
        return true;
    }

    // Shfaq t'gjithe librave
    void shfaqLibrat() {
        if (nrLibrave == 0) {
            cout << "Nuk ka libra." << endl;
            return;
        }
        for (int i = 0; i < nrLibrave; i++) {
            libra[i].shfaq();
        }
    }

    // search i librit
    void kerkoLibr(string tekst) {
        bool gjetur = false;
        for (int i = 0; i < nrLibrave; i++) {
            if (libra[i].getTitulli().find(tekst) != string::npos ||
                libra[i].getAutori().find(tekst) != string::npos) {
                libra[i].shfaq();
                gjetur = true;
            }
        }
        if (!gjetur) {
            cout << "Asnje rezultat." << endl;
        }
    }

    // huazimi i librit
    bool huazoLibr(int idAnetari, int isbn) {
        int a = gjejAnetarin(idAnetari);
        int l = gjejLibrin(isbn);
        if (a == -1 || l == -1) return false;
        if (libra[l].getKopjet() == 0) return false;
        if (!anetaret[a].shtoHuazim(isbn)) return false;

        libra[l].setKopjet(libra[l].getKopjet() - 1);
        huazimet[a][l]++;
        return true;
    }

    // kthimi i librit
    bool ktheLibr(int idAnetari, int isbn) {
        int a = gjejAnetarin(idAnetari);
        int l = gjejLibrin(isbn);
        if (a == -1 || l == -1) return false;
        if (!anetaret[a].hiqHuazim(isbn)) return false; //jo libri i huazum

        libra[l].setKopjet(libra[l].getKopjet() + 1);
        return true;
    }

    // huazimet aktuale
    void shfaqHuazimet(int idAnetari) {
        int a = gjejAnetarin(idAnetari);
        if (a == -1) {
            cout << "Anetari nuk u gjet." << endl;
            return;
        }
        if (anetaret[a].getNrHuazuar() == 0) {
            cout << "Ky anetar nuk ka libra te huazuar." << endl;
            return;
        }
        for (int i = 0; i < anetaret[a].getNrHuazuar(); i++) {
            int l = gjejLibrin(anetaret[a].getHuazuar(i));
            if (l != -1) {
                libra[l].shfaq();
            }
        }
    }

    // statistikat e biblotekes
    int getNrLibrave() { return nrLibrave; }
    int getNrAnetareve() { return nrAnetareve; }
    string getTitulliLibrit(int i) { return libra[i].getTitulli(); }
    string getEmriAnetarit(int i) { return anetaret[i].getEmri(); }
    int getHuazimi(int anetari, int libri) { return huazimet[anetari][libri]; }
};

// Shfaq matricen e huazimeve
void shfaqMatricen(Biblioteka &b) { // "&b" sa mos me kriju kopje tkrejt biblotekes per libra kshtu eshte si referenc ose kursim memorie
    if (b.getNrLibrave() == 0 || b.getNrAnetareve() == 0) {
        cout << "Nuk ka te dhena." << endl;
        return;
    }
    cout << "Matrica e huazimeve (rreshti = anetari, kolona = libri):" << endl;
    for (int i = 0; i < b.getNrAnetareve(); i++) {
        cout << b.getEmriAnetarit(i) << ":\t";
        for (int j = 0; j < b.getNrLibrave(); j++) {
            cout << b.getHuazimi(i, j) << " ";
        }
        cout << endl;
    }
}

// Gjen librin me te huazuar
void librIMeIHuazuar(Biblioteka &b) {
    int maksimumi = 0;
    int indeksi = -1;
    for (int j = 0; j < b.getNrLibrave(); j++) {
        int shuma = 0;
        for (int i = 0; i < b.getNrAnetareve(); i++) {
            shuma = shuma + b.getHuazimi(i, j);
        }
        if (shuma > maksimumi) {
            maksimumi = shuma;
            indeksi = j;
        }
    }
    if (indeksi == -1) {
        cout << "Asnje liber nuk eshte huazuar ende." << endl;
    } else {
        cout << "Libri me i huazuar: " << b.getTitulliLibrit(indeksi)
             << " (" << maksimumi << " here)" << endl;
    }
}

// Gjen anetarin me aktiv
void anetariMeAktiv(Biblioteka &b) {
    int maksimumi = 0;
    int indeksi = -1;
    for (int i = 0; i < b.getNrAnetareve(); i++) {
        int shuma = 0;
        for (int j = 0; j < b.getNrLibrave(); j++) {
            shuma = shuma + b.getHuazimi(i, j);
        }
        if (shuma > maksimumi) {
            maksimumi = shuma;
            indeksi = i;
        }
    }
    if (indeksi == -1) {
        cout << "Asnje anetar nuk ka huazuar ende." << endl;
    } else {
        cout << "Anetari me aktiv: " << b.getEmriAnetarit(indeksi)
             << " (" << maksimumi << " huazime)" << endl;
    }
}

// Shfaq menynë kryesore
void shfaqMenune() {
    cout << "\n===== BIBLIOTEKA =====" << endl;
    cout << "1. Shto liber" << endl;
    cout << "2. Shfaq te gjithe librat" << endl;
    cout << "3. Kerko liber (titull / autor)" << endl;
    cout << "4. Regjistro anetar" << endl;
    cout << "5. Huazo liber" << endl;
    cout << "6. Kthe liber" << endl;
    cout << "7. Shfaq librat e huazuar nga nje anetar" << endl;
    cout << "8. Statistika" << endl;
    cout << "0. Dil" << endl;
    cout << "Zgjedhja: ";
}

// menyja ekzekutohet deri sa perdorusi zgjedh "0"
int main() {
    Biblioteka b;
    int zgjedhja;

    do {
        shfaqMenune();
        cin >> zgjedhja;
        cin.ignore(1000, '\n');   // pastron rreshtin e ri pas nr

        if (zgjedhja == 1) {
            string titulli, autori;
            int isbn, kopjet;
            cout << "Titulli: ";
            getline(cin, titulli);
            cout << "Autori: ";
            getline(cin, autori);
            cout << "ISBN: ";
            cin >> isbn;
            cout << "Kopje: ";
            cin >> kopjet;
            if (b.shtoLibr(Libri(titulli, autori, isbn, kopjet))) {
                cout << "Libri u shtua." << endl;
            } else {
                cout << "Gabim: ISBN ekziston ose biblioteka eshte plot." << endl;
            }
        }
        else if (zgjedhja == 2) {
            b.shfaqLibrat();
        }
        else if (zgjedhja == 3) {
            string tekst;
            cout << "Kerko: ";
            getline(cin, tekst);
            b.kerkoLibr(tekst);
        }
        else if (zgjedhja == 4) {
            int id;
            string emri;
            cout << "ID: ";
            cin >> id;
            cin.ignore(1000, '\n');
            cout << "Emri: ";
            getline(cin, emri);
            if (b.shtoAnetar(Anetari(id, emri))) {
                cout << "Anetari u regjistrua." << endl;
            } else {
                cout << "Gabim: ID ekziston ose lista eshte plot." << endl;
            }
        }
        else if (zgjedhja == 5) {
            int id, isbn;
            cout << "ID e anetarit: ";
            cin >> id;
            cout << "ISBN: ";
            cin >> isbn;
            if (b.huazoLibr(id, isbn)) {
                cout << "Libri u huazua." << endl;
            } else {
                cout << "Nuk u huazua (kontrollo ID, ISBN, kopjet ose limitin)." << endl;
            }
        }
        else if (zgjedhja == 6) {
            int id, isbn;
            cout << "ID e anetarit: ";
            cin >> id;
            cout << "ISBN: ";
            cin >> isbn;
            if (b.ktheLibr(id, isbn)) {
                cout << "Libri u kthye." << endl;
            } else {
                cout << "Nuk u kthye (kontrollo ID dhe ISBN)." << endl;
            }
        }
        else if (zgjedhja == 7) {
            int id;
            cout << "ID e anetarit: ";
            cin >> id;
            b.shfaqHuazimet(id);
        }
        else if (zgjedhja == 8) {
            shfaqMatricen(b);
            librIMeIHuazuar(b);
            anetariMeAktiv(b);
        }
        else if (zgjedhja != 0) {
            cout << "Zgjedhje e pavlefshme." << endl;
        }
    } while (zgjedhja != 0);

    cout << "Mirupafshim!" << endl;
    return 0;
}#include <iostream>
#include <string>
using namespace std;

// Konstante: madhesite maksimale te vargjeve
const int MAX_LIBRA = 100;
const int MAX_ANETARE = 50;
const int MAX_HUAZIME = 5;


// Klasa Libri ruan te dhenat e nje libri.
class Libri {
private:
    string titulli;
    string autori;
    int isbn;       // id e librit
    int kopjet;     // kopjet e librit per huazim

public:
    Libri() {
        titulli = "";
        autori = "";
        isbn = 0;
        kopjet = 0;
    }

    // krijimi i librit me te dhenat qe fut perdorusi
    Libri(string t, string a, int i, int k) {
        titulli = t;
        autori = a;
        isbn = i;
        kopjet = k;
    }

    string getTitulli() { return titulli; }
    string getAutori() { return autori; }
    int getIsbn() { return isbn; }
    int getKopjet() { return kopjet; }

    // ndryshimi i kopjeve tlibrit
    void setKopjet(int k) {
        if (k >= 0) {
            kopjet = k;
        }
    }

    void shfaq() {
        cout << "ISBN: " << isbn << " | " << titulli << " | " << autori
             << " | Kopje: " << kopjet << endl;
    }
};


// Klasa Anetari ruan te dhenat e nje anetari te bibliotekes dhe vargun e isbn tlibrav thuazum

class Anetari {
private:
    int id;
    string emri;
    int huazuar[MAX_HUAZIME];
    int nrHuazuar;

public:
    Anetari() {
        id = 0;
        emri = "";
        nrHuazuar = 0;
    }

    Anetari(int i, string e) {
        id = i;
        emri = e;
        nrHuazuar = 0;
    }

    int getId() { return id; }
    string getEmri() { return emri; }
    int getNrHuazuar() { return nrHuazuar; }

    // Kthen ISBN-ne e librit te huazuar
    int getHuazuar(int i) {
        if (i >= 0 && i < nrHuazuar) {
            return huazuar[i];
        }
        return -1;
    }

    // Shton nje liber t'huazum
    bool shtoHuazim(int isbn) {
        if (nrHuazuar >= MAX_HUAZIME) {
            return false;
        }
        huazuar[nrHuazuar] = isbn;
        nrHuazuar++;
        return true;
    }

    // heqja e librit nga librat e huazum
    bool hiqHuazim(int isbn) {
        for (int i = 0; i < nrHuazuar; i++) {
            if (huazuar[i] == isbn) {
                // Zhvendosim elementet pas tij nga nje pozite majtas
                for (int j = i; j < nrHuazuar - 1; j++) {
                    huazuar[j] = huazuar[j + 1];
                }
                nrHuazuar--;
                return true;
            }
        }
        return false;
    }

    // Shfaqja e t'dhenave te anetarit
    void shfaq() {
        cout << "ID: " << id << " | " << emri
             << " | Libra te huazuar: " << nrHuazuar << endl;
    }
};


// menaxhon librat, anetaret dhe huazimet
class Biblioteka {
private:
    Libri libra[MAX_LIBRA];
    int nrLibrave;
    Anetari anetaret[MAX_ANETARE];
    int nrAnetareve;
    int huazimet[MAX_ANETARE][MAX_LIBRA];

    int gjejLibrin(int isbn) {
        for (int i = 0; i < nrLibrave; i++) {
            if (libra[i].getIsbn() == isbn) {
                return i;
            }
        }
        return -1;
    }

    int gjejAnetarin(int id) {
        for (int i = 0; i < nrAnetareve; i++) {
            if (anetaret[i].getId() == id) {
                return i;
            }
        }
        return -1;
    }

public:
    Biblioteka() {
        nrLibrave = 0;
        nrAnetareve = 0;
        for (int i = 0; i < MAX_ANETARE; i++) {
            for (int j = 0; j < MAX_LIBRA; j++) {
                huazimet[i][j] = 0;
            }
        }
    }

    // shtimi i nje libri te ri
    bool shtoLibr(Libri l) {
        if (nrLibrave >= MAX_LIBRA || gjejLibrin(l.getIsbn()) != -1) {
            return false;
        }
        libra[nrLibrave] = l;
        nrLibrave++;
        return true;
    }

    // regjistrimi i nje anetari te ri
    bool shtoAnetar(Anetari a) {
        if (nrAnetareve >= MAX_ANETARE || gjejAnetarin(a.getId()) != -1) {
            return false;
        }
        anetaret[nrAnetareve] = a;
        nrAnetareve++;
        return true;
    }

    // Shfaq t'gjithe librave
    void shfaqLibrat() {
        if (nrLibrave == 0) {
            cout << "Nuk ka libra." << endl;
            return;
        }
        for (int i = 0; i < nrLibrave; i++) {
            libra[i].shfaq();
        }
    }

    // search i librit
    void kerkoLibr(string tekst) {
        bool gjetur = false;
        for (int i = 0; i < nrLibrave; i++) {
            if (libra[i].getTitulli().find(tekst) != string::npos ||
                libra[i].getAutori().find(tekst) != string::npos) {
                libra[i].shfaq();
                gjetur = true;
            }
        }
        if (!gjetur) {
            cout << "Asnje rezultat." << endl;
        }
    }

    // huazimi i librit
    bool huazoLibr(int idAnetari, int isbn) {
        int a = gjejAnetarin(idAnetari);
        int l = gjejLibrin(isbn);
        if (a == -1 || l == -1) return false;
        if (libra[l].getKopjet() == 0) return false;
        if (!anetaret[a].shtoHuazim(isbn)) return false;

        libra[l].setKopjet(libra[l].getKopjet() - 1);
        huazimet[a][l]++;
        return true;
    }

    // kthimi i librit
    bool ktheLibr(int idAnetari, int isbn) {
        int a = gjejAnetarin(idAnetari);
        int l = gjejLibrin(isbn);
        if (a == -1 || l == -1) return false;
        if (!anetaret[a].hiqHuazim(isbn)) return false; //jo libri i huazum

        libra[l].setKopjet(libra[l].getKopjet() + 1);
        return true;
    }

    // huazimet aktuale
    void shfaqHuazimet(int idAnetari) {
        int a = gjejAnetarin(idAnetari);
        if (a == -1) {
            cout << "Anetari nuk u gjet." << endl;
            return;
        }
        if (anetaret[a].getNrHuazuar() == 0) {
            cout << "Ky anetar nuk ka libra te huazuar." << endl;
            return;
        }
        for (int i = 0; i < anetaret[a].getNrHuazuar(); i++) {
            int l = gjejLibrin(anetaret[a].getHuazuar(i));
            if (l != -1) {
                libra[l].shfaq();
            }
        }
    }

    // statistikat e biblotekes
    int getNrLibrave() { return nrLibrave; }
    int getNrAnetareve() { return nrAnetareve; }
    string getTitulliLibrit(int i) { return libra[i].getTitulli(); }
    string getEmriAnetarit(int i) { return anetaret[i].getEmri(); }
    int getHuazimi(int anetari, int libri) { return huazimet[anetari][libri]; }
};

// Shfaq matricen e huazimeve
void shfaqMatricen(Biblioteka &b) { // "&b" sa mos me kriju kopje tkrejt biblotekes per libra kshtu eshte si referenc ose kursim memorie
    if (b.getNrLibrave() == 0 || b.getNrAnetareve() == 0) {
        cout << "Nuk ka te dhena." << endl;
        return;
    }
    cout << "Matrica e huazimeve (rreshti = anetari, kolona = libri):" << endl;
    for (int i = 0; i < b.getNrAnetareve(); i++) {
        cout << b.getEmriAnetarit(i) << ":\t";
        for (int j = 0; j < b.getNrLibrave(); j++) {
            cout << b.getHuazimi(i, j) << " ";
        }
        cout << endl;
    }
}

// Gjen librin me te huazuar
void librIMeIHuazuar(Biblioteka &b) {
    int maksimumi = 0;
    int indeksi = -1;
    for (int j = 0; j < b.getNrLibrave(); j++) {
        int shuma = 0;
        for (int i = 0; i < b.getNrAnetareve(); i++) {
            shuma = shuma + b.getHuazimi(i, j);
        }
        if (shuma > maksimumi) {
            maksimumi = shuma;
            indeksi = j;
        }
    }
    if (indeksi == -1) {
        cout << "Asnje liber nuk eshte huazuar ende." << endl;
    } else {
        cout << "Libri me i huazuar: " << b.getTitulliLibrit(indeksi)
             << " (" << maksimumi << " here)" << endl;
    }
}

// Gjen anetarin me aktiv
void anetariMeAktiv(Biblioteka &b) {
    int maksimumi = 0;
    int indeksi = -1;
    for (int i = 0; i < b.getNrAnetareve(); i++) {
        int shuma = 0;
        for (int j = 0; j < b.getNrLibrave(); j++) {
            shuma = shuma + b.getHuazimi(i, j);
        }
        if (shuma > maksimumi) {
            maksimumi = shuma;
            indeksi = i;
        }
    }
    if (indeksi == -1) {
        cout << "Asnje anetar nuk ka huazuar ende." << endl;
    } else {
        cout << "Anetari me aktiv: " << b.getEmriAnetarit(indeksi)
             << " (" << maksimumi << " huazime)" << endl;
    }
}

// Shfaq menynë kryesore
void shfaqMenune() {
    cout << "\n===== BIBLIOTEKA =====" << endl;
    cout << "1. Shto liber" << endl;
    cout << "2. Shfaq te gjithe librat" << endl;
    cout << "3. Kerko liber (titull / autor)" << endl;
    cout << "4. Regjistro anetar" << endl;
    cout << "5. Huazo liber" << endl;
    cout << "6. Kthe liber" << endl;
    cout << "7. Shfaq librat e huazuar nga nje anetar" << endl;
    cout << "8. Statistika" << endl;
    cout << "0. Dil" << endl;
    cout << "Zgjedhja: ";
}

// menyja ekzekutohet deri sa perdorusi zgjedh "0"
int main() {
    Biblioteka b;
    int zgjedhja;

    do {
        shfaqMenune();
        cin >> zgjedhja;
        cin.ignore(1000, '\n');   // pastron rreshtin e ri pas nr

        if (zgjedhja == 1) {
            string titulli, autori;
            int isbn, kopjet;
            cout << "Titulli: ";
            getline(cin, titulli);
            cout << "Autori: ";
            getline(cin, autori);
            cout << "ISBN: ";
            cin >> isbn;
            cout << "Kopje: ";
            cin >> kopjet;
            if (b.shtoLibr(Libri(titulli, autori, isbn, kopjet))) {
                cout << "Libri u shtua." << endl;
            } else {
                cout << "Gabim: ISBN ekziston ose biblioteka eshte plot." << endl;
            }
        }
        else if (zgjedhja == 2) {
            b.shfaqLibrat();
        }
        else if (zgjedhja == 3) {
            string tekst;
            cout << "Kerko: ";
            getline(cin, tekst);
            b.kerkoLibr(tekst);
        }
        else if (zgjedhja == 4) {
            int id;
            string emri;
            cout << "ID: ";
            cin >> id;
            cin.ignore(1000, '\n');
            cout << "Emri: ";
            getline(cin, emri);
            if (b.shtoAnetar(Anetari(id, emri))) {
                cout << "Anetari u regjistrua." << endl;
            } else {
                cout << "Gabim: ID ekziston ose lista eshte plot." << endl;
            }
        }
        else if (zgjedhja == 5) {
            int id, isbn;
            cout << "ID e anetarit: ";
            cin >> id;
            cout << "ISBN: ";
            cin >> isbn;
            if (b.huazoLibr(id, isbn)) {
                cout << "Libri u huazua." << endl;
            } else {
                cout << "Nuk u huazua (kontrollo ID, ISBN, kopjet ose limitin)." << endl;
            }
        }
        else if (zgjedhja == 6) {
            int id, isbn;
            cout << "ID e anetarit: ";
            cin >> id;
            cout << "ISBN: ";
            cin >> isbn;
            if (b.ktheLibr(id, isbn)) {
                cout << "Libri u kthye." << endl;
            } else {
                cout << "Nuk u kthye (kontrollo ID dhe ISBN)." << endl;
            }
        }
        else if (zgjedhja == 7) {
            int id;
            cout << "ID e anetarit: ";
            cin >> id;
            b.shfaqHuazimet(id);
        }
        else if (zgjedhja == 8) {
            shfaqMatricen(b);
            librIMeIHuazuar(b);
            anetariMeAktiv(b);
        }
        else if (zgjedhja != 0) {
            cout << "Zgjedhje e pavlefshme." << endl;
        }
    } while (zgjedhja != 0);

    cout << "Mirupafshim!" << endl;
    return 0;
}
