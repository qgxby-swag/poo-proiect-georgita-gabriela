#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
using namespace std;
// Reseteaza starea de eroare a fluxului cin si arunca restul liniei pana la '\n'
void curataInput(){
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
// Clasa de baza care reprezinta un zbor generic
class Zbor {
protected:
    string cod, destinatie; // Date comune vizibile si in clasele derivate
    double pret;            // Pretul de baza al zborului
private:
    static int numarZboruri; // Contor partajat la nivel de clasa pentru obiectele active
public:
    // Constructor cu parametri si valori implicite (acopera si constructorul fara argumente)
    Zbor(string cod="N/A", string destinatie="Necunoscuta", double pret=50.0){
        this->cod="N/A"; this->destinatie="Necunoscuta"; this->pret=50.0;
        setCod(cod); setDest(destinatie); setPret(pret);
        numarZboruri++;
    }
    // Constructor de copiere: copiaza atributele si incrementeaza contorul de obiecte active
    Zbor(const Zbor& alt){
        this->cod=alt.cod; this->destinatie=alt.destinatie; this->pret=alt.pret;
        numarZboruri++;
    }
    // Destructor virtual: asigura apelarea destructorului clasei derivate la stergere polimorfica
    virtual ~Zbor(){
        numarZboruri--;
        cout<<"S-a sters zborul "<<cod<<"\n";
    }

    // Metoda statica: returneaza numarul curent de instante Zbor (inclusiv derivate) din memorie
    static int getNumarZboruri(){return numarZboruri;}

    // Getteri marcati const deoarece nu modifica starea obiectului
    string getCod() const {return cod;}
    string getDestinatie() const {return destinatie;}
    double getPret() const {return pret;}

    // Setteri cu validare pentru a evita date goale sau preturi negative/zero
    void setCod(string c){if(!c.empty()) cod=c; else cout<<"Cod invalid!\n";}
    void setDest(string d){if(!d.empty()) destinatie=d; else cout<<"Destinatie invalida!\n";}
    void setPret(double p){if(p>0) pret=p; else cout<<"Pret invalid!\n";}

    // Supraincarcarea metodei schimbaPret: setare directa sau modificare procentuala
    void schimbaPret(double pretNou){setPret(pretNou);}
    void schimbaPret(double procent, bool esteProcent){
        if(esteProcent) setPret(pret+pret*procent/100.0);
        else setPret(procent);
    }

    // Metode virtuale redefinite in clasele derivate pentru comportament polimorfic
    virtual double pretFinal() const {return pret;}
    virtual void afiseaza() const {
        cout<<"Zbor "<<cod<<" -> "<<destinatie<<" -> Pret final: "<<pretFinal()<<" EUR\n";
    }
};

// Initializarea membrului static in afara clasei
int Zbor::numarZboruri=0;

// Clasa derivata pentru zboruri interne, care adauga o taxa interna
class ZborIntern : public Zbor {
private:
    double taxaInterna;
public:
    // Apeleaza constructorul clasei de baza si valideaza taxa interna (>= 0)
    ZborIntern(string cod, string destinatie, double pret, double taxaInterna=10.0)
        : Zbor(cod, destinatie, pret){
        if(taxaInterna>=0) this->taxaInterna=taxaInterna;
        else {this->taxaInterna=10.0; cout<<"Taxa invalida!\n";}
    }

    // Calculeaza pretul final incluzand taxa interna
    double pretFinal() const override {return pret+taxaInterna;}

    // Afiseaza detaliile specifice unui zbor intern
    void afiseaza() const override {
        cout<<"Tip zbor: Intern        "<<cod<<" -> "<<destinatie<<" -> Pret de baza: "<<pret<<" + Taxa: "<<taxaInterna<<" = "<<pretFinal()<<" EUR\n";
    }
};

// Clasa derivata pentru zboruri internationale, care adauga o taxa de exterior
class ZborInternational : public Zbor {
private:
    double taxaExterior;
public:
    // Apeleaza constructorul clasei de baza si valideaza taxa de exterior (>= 0)
    ZborInternational(string cod, string destinatie, double pret, double taxaExterior=30.0)
        : Zbor(cod, destinatie, pret){
        if(taxaExterior>=0) this->taxaExterior=taxaExterior;
        else {this->taxaExterior=30.0; cout<<"Taxa invalida!\n";}
    }

    // Calculeaza pretul final incluzand taxa de exterior
    double pretFinal() const override {return pret+taxaExterior;}

    // Afiseaza detaliile specifice unui zbor international
    void afiseaza() const override {
        cout<<"Tip zbor: International "<<cod<<" -> "<<destinatie<<" -> Pret de baza: "<<pret<<" + Taxa ext: "<<taxaExterior<<" = "<<pretFinal()<<" EUR\n";
    }
};

// Clasa de gestiune care detine si opereaza colectia de zboruri prin pointeri la clasa de baza
class Aeroport {
private:
    vector<Zbor*> zboruri; // Retine pointeri catre ZborIntern / ZborInternational

    // Cauta pozitia unui zbor dupa cod; intoarce -1 daca nu este gasit
    int gasesteIndex(const string& cod) const {
        for(size_t i=0;i<zboruri.size();i++)
            if(zboruri[i]->getCod()==cod) return (int)i;
        return -1;
    }

public:
    // Elibereaza toata memoria alocata dinamic pentru zboruri la distrugerea obiectului Aeroport
    ~Aeroport(){for(Zbor* z : zboruri) delete z;}

    // Adauga un pointer valid de zbor in vector
    void adauga(Zbor* z){if(z!=nullptr) zboruri.push_back(z);}

    // Afiseaza toate zborurile din lista folosind apel polimorfic
    void afiseazaToate() const {
        if(zboruri.empty()){cout<<"Nu exista zboruri.\n"; return;}
        for(size_t i=0;i<zboruri.size();i++){cout<<i+1<<". "; zboruri[i]->afiseaza();}
    }

    // Cauta si afiseaza un zbor dupa cod
    void cauta(const string& cod) const {
        int idx=gasesteIndex(cod);
        if(idx==-1) cout<<"Zborul nu exista.\n";
        else zboruri[idx]->afiseaza();
    }

    // Modifica pretul de baza al unui zbor existent, verificand ca noul pret sa fie pozitiv
    void modifica(const string& cod, double pretNou){
        int idx=gasesteIndex(cod);
        if(idx==-1){cout<<"Zborul nu exista.\n"; return;}
        if(pretNou<=0){cout<<"Pretul trebuie sa fie pozitiv!\n"; return;}
        zboruri[idx]->schimbaPret(pretNou);
        cout<<"Pret actualizat.\n";
    }

    // Sterge zborul din memorie (delete) si il elimina din vector
    void sterge(const string& cod){
        int idx=gasesteIndex(cod);
        if(idx==-1){cout<<"Zborul nu exista.\n"; return;}
        delete zboruri[idx];
        zboruri.erase(zboruri.begin()+idx);
        cout<<"Zbor sters.\n";
    }

    // Calculeaza si afiseaza statistici: numar zboruri, obiecte active, suma, medie si maxim
    void statistici() const {
        if(zboruri.empty()){cout<<"Nu exista date pentru statistici.\n"; return;}
        double suma=0, maxPret=zboruri[0]->pretFinal();
        string codMax=zboruri[0]->getCod();
        for(Zbor* z : zboruri){
            double p=z->pretFinal();
            suma+=p;
            if(p>maxPret){maxPret=p; codMax=z->getCod();}
        }
        cout<<"Total zboruri: "<<zboruri.size()<<"\n";
        cout<<"Obiecte active (static): "<<Zbor::getNumarZboruri()<<"\n";
        cout<<"Total incasari estimate: "<<suma<<" EUR\n";
        cout<<"Pret mediu: "<<suma/zboruri.size()<<" EUR\n";
        cout<<"Cel mai scump zbor: "<<codMax<<" ("<<maxPret<<" EUR)\n";
    }

    // Incarca zboruri valide dintr-un fisier text (format: TIP COD DESTINATIE PRET TAXA)
    void citesteDinFisier(const string& numeFisier){
        ifstream fin(numeFisier);
        if(!fin.is_open()){cout<<"Fisierul "<<numeFisier<<" nu a fost gasit.\n"; return;}
        string tip, cod, dest; double pret, taxa; int contor=0;
        while(fin>>tip>>cod>>dest>>pret>>taxa){
            if(pret<=0||taxa<0) continue; // Ignora inregistrarile cu pret sau taxa invalide
            if(tip=="INTERN"){adauga(new ZborIntern(cod, dest, pret, taxa)); contor++;}
            else if(tip=="INTERNATIONAL"){adauga(new ZborInternational(cod, dest, pret, taxa)); contor++;}
        }
        cout<<"Incarcate "<<contor<<" zboruri din "<<numeFisier<<".\n";
    }

    // Salveaza lista zborurilor si totalul estimat intr-un fisier raport
    void scrieRaport(const string& numeFisier) const {
        ofstream fout(numeFisier);
        if(!fout.is_open()){cout<<"Eroare la scrierea in "<<numeFisier<<".\n"; return;}
        fout<<"RAPORT ZBORURI\n";
        double total=0;
        for(Zbor* z : zboruri){
            fout<<z->getCod()<<" | "<<z->getDestinatie()<<" | "<<z->pretFinal()<<" EUR\n";
            total+=z->pretFinal();
        }
        fout<<"Total: "<<total<<" EUR\n";
        cout<<"Raport salvat in "<<numeFisier<<".\n";
    }
};

// Citeste o optiune intreaga din meniu; intoarce -1 daca intrarea nu este un numar valid
int citesteOptiune(){
    int x;
    if(!(cin>>x)){curataInput(); return -1;}
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

// Punctul de intrare: incarca datele initiale si ruleaza meniul interactiv pana la iesire (0)
int main(){
    Aeroport aeroport;
    aeroport.citesteDinFisier("date.in");
    int opt;
    do {
        cout<<"\n1. Afisare\n2. Adaugare\n3. Cautare\n4. Modificare pret\n";
        cout<<"5. Stergere\n6. Statistici\n7. Salvare raport\n0. Iesire\nOptiune: ";
        opt=citesteOptiune();
        if(opt==1) aeroport.afiseazaToate();
        else if(opt==2){
            int tip; string cod, dest; double pret, taxa;
            cout<<"Tip (1=Intern, 2=International): "; tip=citesteOptiune();
            if(tip!=1&&tip!=2){cout<<"Tip invalid!\n"; continue;}
            cout<<"Cod: "; getline(cin, cod);
            cout<<"Destinatie: "; getline(cin, dest);
            // Valideaza pretul de baza (trebuie sa fie numar > 0)
            cout<<"Pret baza: "; if(!(cin>>pret)||pret<=0){curataInput(); cout<<"Pret invalid!\n"; continue;}
            // Valideaza taxa (trebuie sa fie numar >= 0)
            cout<<"Taxa: "; if(!(cin>>taxa)||taxa<0){curataInput(); cout<<"Taxa invalida!\n"; continue;}
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if(tip==1) aeroport.adauga(new ZborIntern(cod, dest, pret, taxa));
            else aeroport.adauga(new ZborInternational(cod, dest, pret, taxa));
        } else if(opt==3){
            string cod; cout<<"Cod cautat: "; getline(cin, cod); aeroport.cauta(cod);
        } else if(opt==4){
            string cod; double pretNou;
            cout<<"Cod zbor: "; getline(cin, cod);
            cout<<"Pret nou: "; if(!(cin>>pretNou)){curataInput(); cout<<"Valoare invalida!\n"; continue;}
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            aeroport.modifica(cod, pretNou);
        } else if(opt==5){
            string cod; cout<<"Cod de sters: "; getline(cin, cod); aeroport.sterge(cod);
        } else if(opt==6) aeroport.statistici();
        else if(opt==7) aeroport.scrieRaport("raport.out");
        else if(opt==0) cout<<"La revedere!\n";
        else cout<<"Optiune invalida!\n";
    } while(opt!=0);
    return 0;
}
