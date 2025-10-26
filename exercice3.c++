#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <sstream>
using namespace std;

class Plugin {
public:
    virtual string nom() const = 0;
    virtual string traiter(const string& texte) = 0;
    virtual ~Plugin() = default;
    static unique_ptr<Plugin> creerPlugin(const string& type);
};

class CorrecteurOrthographique : public Plugin {
public:
    string nom() const override { return "Correcteur Orthographique"; }
    string traiter(const string& texte) override {
        string resultat = texte;
        size_t pos;
        if ((pos = resultat.find("bonour")) != string::npos) resultat.replace(pos, 6, "bonjour");
        if ((pos = resultat.find("mercie")) != string::npos) resultat.replace(pos, 6, "merci");
        if ((pos = resultat.find("sava")) != string::npos) resultat.replace(pos, 4, "ca va");
        return resultat;
    }
};

class TraducteurAnglais : public Plugin {
public:
    string nom() const override { return "Traducteur Anglais"; }
    string traiter(const string& texte) override {
        string resultat = texte;
        size_t pos;
        if ((pos = resultat.find("bonjour")) != string::npos) resultat.replace(pos, 7, "hello");
        if ((pos = resultat.find("merci")) != string::npos) resultat.replace(pos, 5, "thank you");
        if ((pos = resultat.find("monde")) != string::npos) resultat.replace(pos, 5, "world");
        return resultat;
    }
};

class AnalyseurStyle : public Plugin {
public:
    string nom() const override { return "Analyseur de Style"; }
    string traiter(const string& texte) override {
        string resultat = texte;
        int phrasesLongues = 0;
        stringstream ss(texte);
        string phrase;
        while (getline(ss, phrase, '.')) {
            if (phrase.size() > 40) phrasesLongues++;
        }
        if (phrasesLongues > 0) {
            resultat += "\n[Analyseur] Attention : " + to_string(phrasesLongues) + " phrase(s) longue(s).";
        }
        return resultat;
    }
};

unique_ptr<Plugin> Plugin::creerPlugin(const string& type) {
    if (type == "correcteur") return make_unique<CorrecteurOrthographique>();
    if (type == "traducteur") return make_unique<TraducteurAnglais>();
    if (type == "analyseur")  return make_unique<AnalyseurStyle>();
    return nullptr;
}

int main() {
    vector<unique_ptr<Plugin>> plugins;
    plugins.push_back(Plugin::creerPlugin("correcteur"));
    plugins.push_back(Plugin::creerPlugin("traducteur"));
    plugins.push_back(Plugin::creerPlugin("analyseur"));

    string texte;
    cout << "Entrez un texte : ";
    getline(cin, texte);

    cout << "\n=== Traitement du texte par les plugins ===\n";
    for (auto& plugin : plugins) {
        texte = plugin->traiter(texte);
        cout << "[" << plugin->nom() << "]\n" << texte << "\n\n";
    }

    return 0;
}
