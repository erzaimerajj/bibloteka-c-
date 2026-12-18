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

};


// menaxhon librat, anetaret dhe huazimet
class Biblioteka {

};

// Shfaq matricen e huazimeve
void shfaqMatricen(Biblioteka &b) { // "&b" sa mos me kriju kopje tkrejt biblotekes per libra kshtu eshte si referenc ose kursim memorie

}

// Gjen librin me te huazuar
void librIMeIHuazuar(Biblioteka &b) {
   
}

// Gjen anetarin me aktiv
void anetariMeAktiv(Biblioteka &b) {
   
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
    
}