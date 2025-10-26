#include <iostream>
#include <string>
using namespace std;

class SortieAudio {
public:
    virtual void ouvrir() = 0;
    virtual void jouer(const string &morceau) = 0;
    virtual void fermer() = 0;
    virtual ~SortieAudio() { cout << "Destruction SortieAudio" << endl; }
};

class HautParleur : public SortieAudio {
public:
    void ouvrir() override {
        cout << "HautParleur ouvert" << endl;
    }
    void jouer(const string &morceau) override {
        cout << "HautParleur joue : " << morceau << endl;
    }
    void fermer() override {
        cout << "HautParleur ferme" << endl;
    }
    ~HautParleur() {
        cout << "Destruction HautParleur" << endl;
    }
};

class CasqueBT : public SortieAudio {
public:
    void ouvrir() override {
        cout << "CasqueBT connecte" << endl;
    }
    void jouer(const string &morceau) override {
        cout << "CasqueBT joue : " << morceau << endl;
    }
    void fermer() override {
        cout << "CasqueBT deconnecte" << endl;
    }
    ~CasqueBT() {
        cout << "Destruction CasqueBT" << endl;
    }
};

class SortieHDMI : public SortieAudio {
public:
    void ouvrir() override {
        cout << "SortieHDMI activee" << endl;
    }
    void jouer(const string &morceau) override {
        cout << "SortieHDMI diffuse : " << morceau << endl;
    }
    void fermer() override {
        cout << "SortieHDMI desactivee" << endl;
    }
    ~SortieHDMI() {
        cout << "Destruction SortieHDMI" << endl;
    }
};

void tester(SortieAudio *sortie) {
    sortie->ouvrir();
    sortie->jouer("Ma musique preferee");
    sortie->fermer();
    cout << "-------------------------" << endl;
}

int main() {
    SortieAudio *sorties[3];
    sorties[0] = new HautParleur();
    sorties[1] = new CasqueBT();
    sorties[2] = new SortieHDMI();

    for (int i = 0; i < 3; ++i) {
        tester(sorties[i]);
    }


    return 0;
}
