#include "Service.h"

#define DELAY 1

Service* Service::service = nullptr;

Service::Service()
{
    cout << "!!!!!!!!!! --- SERVICE PORNIT --- !!!!!!!!!!" << endl << endl;
}

Service* Service::getService()
{   
    if(service == nullptr)
        service = new Service();
    return service;
}

Service::~Service()
{
    
    for (auto* a : angajati) delete a;
    for (auto* e : electrocasnice) delete e;
    for (auto* c : cereri_depuse) delete c;
    for (auto* c : cereri_asignate) delete c;
    for (auto* c : cereri_finalizate) delete c;
    for (auto* c : cereri_aruncate) delete c;
}

void Service::angajeaza(Angajat* a)
{
    angajati.push_back(a);
    cout << "Angajat inregistrat (ID: " << a->get_ID() << ")    " 
         << a->getTip() << ' ' << a->get_nume();
    if(a->getTip() == "Tehnician")
    {
        cout << endl << "Specializari: ";
        bool primul = true;
        for (auto& i : ((Tehnician*)(a))->get_lista_electrocasnice())
        {
            if (!primul) cout << ", ";
            primul = false;
            cout << i;
        }
    }
    cout << endl << endl;
}

void Service::dezangajeaza(int id)
{
    for (auto i = angajati.begin(); i != angajati.end(); i++)
    {
        if ((*i)->get_ID() == id)
        {
            delete *i;
            angajati.erase(i);
            cout << "Angajat sters.";
            break;
        }
    }
}

double Service::get_pret_catalog(string t, string m)
{
    for (auto& i : electrocasnice)
        if (i->getTip() == t && i->getMarca() == m)
            return i->getPret();
    return -1;
}

void Service::adauga_electrocasnic(Electrocasnic* e)
{
    electrocasnice.push_back(e);
    cout << "Adaugat la catalog:    " << e->getTip() << ' ' << e->getMarca() << e->getModel() << endl << endl;
}

void Service::scoate_electrocasnic(Electrocasnic* e)
{
    for (auto i = electrocasnice.begin(); i != electrocasnice.end(); i++)
    {
        if ((*i)->getTip() == e->getTip() && (*i)->getMarca() == e->getMarca())
        {
            delete *i;
            electrocasnice.erase(i);
            break;
        }
    }
}

bool Service::exista_in_catalog(const Electrocasnic* e)
{
    for (const auto& i : electrocasnice)
    {
        if (i->getTip() == e->getTip() &&
            i->getMarca() == e->getMarca())
                return true;
    }
    return false;
}

void Service::adauga_cerere(Cerere* c)
{
    if (!exista_in_catalog(c->getElectrocasnic()))
    {
        cereri_aruncate.push_back(c);
        c->set_status("IMPOSIBIL");
        cout << "Cerere aruncata: Nu exista produsul in catalog" << endl << endl;
        return;
    }
    else if (c->get_status() == "IMPOSIBIL")
    {
        cereri_aruncate.push_back(c);
        cout << "Cerere aruncata: Complexitate 0" << endl << endl;
        return;
    }
    c->set_pret(get_pret_catalog(c->getElectrocasnic()->getTip(), c->getElectrocasnic()->getMarca()));
    c->set_pret(c->calculeaza_pret());
    c->set_pret_produs(get_pret_catalog(c->getElectrocasnic()->getTip(), c->getElectrocasnic()->getMarca()));
    cereri_depuse.push_back(c);
    cout << c->get_timestamp() << "    Cerere inregistrata (ID: " << c->getID();
    cout << ") " << c->getElectrocasnic()->getTip() << ' ' << c->getElectrocasnic()->getMarca();
    vector<Receptioner*> receptioneri_disponibili;
    for (auto& i : angajati)
        if (i->getTip() == "Receptioner")
        {
            receptioneri_disponibili.push_back((Receptioner*)i);
        }
    if (receptioneri_disponibili.empty())
    {
        cout << "EROARE: Nu exista receptioneri." << endl;
        return; 
    }
    int index = c->getID() % receptioneri_disponibili.size();
    Receptioner* r = receptioneri_disponibili[index];
    r->adauga_lista_ID(c->getID());
    cout << endl;
    cout << "                       --- preluata de receptionerul " << r->get_nume() << endl;
    cout << "                       --- Pret estimat: " << c->get_pret()
         << endl << endl;
    bool elig = false;
    for (auto& i : angajati)
        if (i->getTip() == "Tehnician")
            if (tehnician_eligibil((Tehnician*)i, c))
                elig = true;
    if (!elig)
    {
        cout << "Cerere plasata in asteptare (ID: #" << c->getID() << ")" << endl << endl;
    }
}

bool Service::tehnician_eligibil(Tehnician* t, Cerere* c)
{
    string tip_necesar = c->getElectrocasnic()->getTip();
    string marca_necesara = c->getElectrocasnic()->getMarca();
    string tehnician_tip;
    string tehnician_marca;
    for (const auto& i : t->get_lista_electrocasnice())
    {
        stringstream cuvinte(i);
        cuvinte >> tehnician_tip >> tehnician_marca;
        if (tehnician_tip == tip_necesar && 
            tehnician_marca == marca_necesara)
                return true;
    }
    return false;
}

Tehnician* Service::cauta_tehnician(Cerere*c)
{
    Tehnician* tehnician_bun = nullptr;
    int min_cereri = 3;
    for (const auto& i : angajati)
    {
        if (i->getTip() == "Tehnician")
            if (tehnician_eligibil((Tehnician*)i, c))    
                if (((Tehnician*)i)->get_nr_cereri() < min_cereri)
                {
                    tehnician_bun = (Tehnician*)i;
                    min_cereri = ((Tehnician*)i)->get_nr_cereri();
                }
    }
    return tehnician_bun;
}

void Service::afisare_lista_electrocasnice()
{
    cout << endl << "-----CATALOG-----" << endl << endl;
    for (auto i : electrocasnice)
    {
        i->Electrocasnic::afisare(cout);
        cout << endl;
    }
}

bool Service::min_angajati()
{
    int nr_teh = 0;
    int nr_rec = 0;
    int nr_sup = 0;
    for (auto& i : angajati)
    {
        if (nr_teh >= 3 && nr_rec >= 1 && nr_sup >= 1)
            break;
        if (i->getTip() == "Tehnician")
            nr_teh++;
        if (i->getTip() == "Receptioner")
            nr_rec++;
        if (i->getTip() == "Supervizor")
            nr_sup++;
    }
    if (nr_teh >= 3 && nr_rec >= 1 && nr_sup >= 1)
        return true;
    return false;
}

void Service::afiseaza_tic()
{
    cout << "┌─────────┐" << endl;
    if (tics < 9)
        cout << "│ TIC " <<  tics << "   │    " << genereaza_timestamp() << endl;
    else if (tics < 99)
        cout << "│ TIC " <<  tics << "  │    " << genereaza_timestamp() << endl;
    else 
        cout << "│ TIC " <<  tics << " │    " << genereaza_timestamp() << endl;
    cout << "└─────────┘" << endl << endl;
}

void Service::simuleaza_tic()
{
    this_thread::sleep_for(chrono::milliseconds(200));
    if (!min_angajati())
    {
        cout << "Atentie! Nu sunt suficienti angajati!" << endl;
        return;
    }
    tics++;
    afiseaza_tic();
    vector<int> muncitori_tic_curent;
    if (!cereri_asignate.empty())
    {
        auto i = cereri_asignate.begin();
        while (i != cereri_asignate.end())
        {
            Cerere* c = *i;
            if (c->get_tehnician() == nullptr) {
                i = cereri_asignate.erase(i); 
                continue;
            }
            bool a_muncit = false;
            for (auto& j : muncitori_tic_curent)
                if (c->get_tehnician()->get_ID() == j)
                    a_muncit = true;
            if (!a_muncit)
            {
                c->proceseaza_tic();
                muncitori_tic_curent.push_back(c->get_tehnician()->get_ID());
                cout << "Tehnicianul " << c->get_tehnician()->get_nume() << " (ID: " 
                    << c->get_tehnician()->get_ID() << ") "
                    << "proceseaza cererea cu ID: " << c->getID() << endl;
                cout << "Au mai ramas " << c->get_timp_ramas() << " ticuri" << endl;
                if(c->get_status() == "FINALIZATA")
                {
                    c->get_tehnician()->adauga_bonus(0.02 * c->get_pret());
                    cereri_finalizate.push_back(c);
                    i = cereri_asignate.erase(i);
                    c->get_tehnician()->scoate_cerere_activa(c->getID());
                    cout << "Cererea " << c->getID() << " a fost finalizata cu succes" << endl;
                }
                else i++;
            }
            else i++;
        }
    }
    if (!cereri_depuse.empty())
    {
        auto i = cereri_depuse.begin();
        while (i != cereri_depuse.end())
        {
            Cerere* c = *i;
            if (c->get_status() == "IMPOSIBIL") {
                i++; 
                continue;
            }
            Tehnician* t = cauta_tehnician(c);
            if (t != nullptr)
            {
                cereri_asignate.push_back(c);
                c->asigneaza_tehnician(t);
                if (c->get_tehnician() == nullptr) {
                     cout << "Asignare esuata pentru cererea " << c->getID() << endl;
                     cereri_asignate.pop_back(); 
                     i++;
                     continue;
                }
                t->adauga_cerere_activa(c->getID());
                i = cereri_depuse.erase(i);
                cout << c->get_timestamp() << "    Cererea " << c->getID() << " a fost asignata tehnicianului " << t->get_nume()
                     << "(ID: " << c->get_tehnician()->get_ID() << ")" << endl << endl;
            }
            else
                i++;
        }
    }
    if (!cereri_depuse.empty())
    {
        cout << "Cereri in asteptare: ";
        for (auto& i : cereri_depuse)
            cout << "#" << i->getID() << ' ';   
        cout << endl;
    }
    if (cereri_depuse.empty() && cereri_asignate.empty())
        cout << "Nu exista cereri" << endl;
    cout << "---------------------------------------------------------------------------------------";
    cout << endl;
}

void Service::incarca_date(string nume_fisier)
{
    ifstream f(nume_fisier);
    string linie;
    int nr_linie = 0;
    vector<string> angajati_posibili = {"Tehnician", "Receptioner", "Supervizor"};
    vector<string> electrocasnice_posibile = {"Televizor", "Frigider", "MasinaSpalat"};
    while(getline(f, linie))
    {
        nr_linie++;
        vector<string> data = split(linie, ',');
        for (auto& i : angajati_posibili)
            if (i == data[0])
                {
                    try
                    {
                        Angajat* a = AngajatFactory::creareAngajat(linie);
                        if (a->getTip() == "Tehnician" && data.size() > 8)
                        {
                            for (int j = 8; j < data.size(); j++)
                                ((Tehnician*)a)->adauga_lista_electrocasnice(data[j]);
                        }
                        angajeaza(a);
                    }
                    catch(const std::exception& e)
                    {
                        cout << "Angajat invalid pe linia " << nr_linie << ": " << e.what() << endl << endl;
                    }        
                }
        for (auto& i : electrocasnice_posibile)
            if (i == data[0])
                {
                    if (data.size() == 6)
                    {
                        try
                        {
                            Electrocasnic* e = ElectrocasnicFactory::creareElectrocasnic(linie);
                            adauga_electrocasnic(e);
                        }
                        catch(const std::exception& e)
                        {
                            cout << "Electrocasnic invalid..." << e.what() << endl;
                        }
                    }
                    else if (data.size() == 7)
                    {
                        try
                        {
                            Electrocasnic* e = ElectrocasnicFactory::creareElectrocasnic(linie);
                            int complexitate = stoi(data[6]);  
                            Cerere* c = new Cerere(e, complexitate);
                            adauga_cerere(c); 
                            this_thread::sleep_for(chrono::seconds(DELAY));
                        } 
                        catch(const std::exception& e)
                        {
                            cout << "Cerere invalida..." << e.what() << endl;
                        }
                    }
                }
    }
    f.close();
}

void Service::afisare_dupa_CNP(string cnp)
{
    for (auto& i : angajati)
        if (i->get_CNP() == cnp)
            cout << *i;
}

void Service::afisare_lista_angajati()
{
    cout << endl << "-----LISTA ANGAJATI-----" << endl << endl;
    for (auto& i : angajati)
        cout << *i << endl;
}

void Service::afisare_status_curent()
{
    cout << "       ┌──────────────┐       " << endl;
    cout << "       │    STATUS    │       " << endl;
    cout << "       └──────────────┘       " << endl << endl;
    afiseaza_tic();
    cout << "-----Cereri in lucru-----" << endl << endl;
    if (cereri_asignate.empty())
        cout << "Nu sunt cereri in lucru." << endl << endl;
    else
    {
        for (auto& c : cereri_asignate)
        {
            cout << " | ID: " << c->getID() << endl
                 << " | Produs: " << c->getElectrocasnic()->getTip() << ' ' << c->getElectrocasnic()->getMarca() << endl 
                 << " | Tehnician: " << c->get_tehnician()->get_nume() << "(ID: "<< c->get_tehnician()->get_ID() << ")";
            if(c->get_tehnician()->get_id_cereri_active()[0] == c->getID())
            cout << "           [ACTIVA]";
            cout << endl
                 << " | Timp ramas: " << c->get_timp_ramas() << " ticuri" << endl
                 << " | Pret: " << c->get_pret() << endl << endl;
        }
    }
    cout << "-----Cereri in asteptare-----" << endl << endl;
    if (cereri_depuse.empty())
        cout << "Nu sunt cereri in asteptare." << endl;
    else
    {
        for (auto& c : cereri_depuse)
        {
            bool exista_tehnician = false;
            cout << " | ID: " << c->getID() << endl
                 << " | Produs: " << c->getElectrocasnic()->getTip() << ' ' << c->getElectrocasnic()->getMarca() << endl;
            for (const auto& i : angajati)
            {
                if (i->getTip() == "Tehnician")
                    if (tehnician_eligibil((Tehnician*)i, c))    
                        exista_tehnician = true;
            }
            if (!exista_tehnician)
                cout << "           ---->  Tehnicienii nostri nu repara astfel de model!";
            cout << endl << endl;
        }
    }
}

void Service::afisare_produse_finalizate()
{
    if (!cereri_finalizate.empty())
    {
        cout << "-----Produse reparate-----" << endl << endl;
        for (auto i : cereri_finalizate)
            cout << (*i->getElectrocasnic()) << endl;
    }
    else
        cout << "Nu exista produse reparate inca." << endl;
}

void Service::afisare_produse_aruncate()
{
    cout << "-----Produse aruncate-----" << endl << endl;
    if (!cereri_aruncate.empty())
    {
        map<string, int> aparitii_aruncate;
        for (auto i : cereri_aruncate)
        {
            aparitii_aruncate[i->getElectrocasnic()->getMarca() + " " + i->getElectrocasnic()->getModel()]++;
        }

        vector<pair<string, int>> lista_aparitii_aruncate;
        for (auto i : aparitii_aruncate)
        {
            lista_aparitii_aruncate.push_back(i);
        }

        pair<string, int> aux;
        for (int i = 0; i < lista_aparitii_aruncate.size() - 1; i++)
            for (int j = i + 1; j < lista_aparitii_aruncate.size(); j++)
                if (lista_aparitii_aruncate[i].second < lista_aparitii_aruncate[j].second)
                {
                    aux = lista_aparitii_aruncate[i];
                    lista_aparitii_aruncate[i] = lista_aparitii_aruncate[j];
                    lista_aparitii_aruncate[j]= aux;
                }

        for (auto i : lista_aparitii_aruncate)
        {
            if (i.second > 1)
                cout << "   -" << i.first << "    (apare de " << i.second << " ori)";
            else
                cout << "   -"  << i.first;
            cout << endl << endl;
        }
    }
    else
        cout << "Nu exista produse aruncate" << endl;
}

void Service::generare_raport_top_3()
{
    ofstream g("../raport_top3.csv");
    if (!min_angajati())
    {
        cout << "Nu a putut fi generat raportul top 3: Nu sunt suficienti angajati!" << endl; 
        return;
    }
    vector <Tehnician*> tehnicieni;
    for (auto& angajat : angajati)
    {
        if (angajat->getTip() == "Tehnician")
        {
            tehnicieni.push_back((Tehnician*)angajat);
        }
    }
    Tehnician* aux;
    for (auto i = tehnicieni.begin(); i != tehnicieni.end() - 1; i++)
        for (auto j = i + 1; j != tehnicieni.end(); j++)
            if ((*i)->get_salariu() < (*j)->get_salariu())
            {
                aux = *i;
                *i = *j;
                *j = aux;
            }
    vector <Tehnician*> tehnicieni_top_3;
    for (int k = 0; k < 3; k ++)
        tehnicieni_top_3.push_back(tehnicieni[k]);

    bool schimba;
    for (auto i = tehnicieni_top_3.begin(); i != tehnicieni_top_3.end() - 1; i++)
        for (auto j = i + 1; j != tehnicieni_top_3.end(); j++)
        {
            schimba = false;
            if ((*i)->get_nume() > (*j)->get_nume())
                schimba = true;
            else if ((*i)->get_nume() == (*j)->get_nume() &&
                     (*i)->get_prenume() > (*j)->get_prenume())
                        schimba = true; 
            if (schimba)
            {
                aux = *i;
                *i = *j;
                *j = aux;
            }
        }
    g << "----- TOP 3 -----" << endl << endl;
    for (int k = 0; k < 3; k++)
        g << *tehnicieni_top_3[k];
    g.close();
    cout << "Raport top 3 generat." << endl;
}

void Service::generare_raport_electrocasnice()
{
    bool schimba;
    ofstream g("../cereri_asteptare.csv");
    vector<Cerere*> cereri_aux = cereri_depuse;
    if (cereri_aux.size() > 2)
    {
        Cerere* aux;
        for (auto i = cereri_aux.begin(); i != cereri_aux.end() - 1; i++)
            for (auto j = i + 1; j != cereri_aux.end(); j++)
            {
                schimba = false;
                if ((*i)->getElectrocasnic()->getTip() > (*j)->getElectrocasnic()->getTip())
                    schimba = true;
                else if ((*i)->getElectrocasnic()->getTip() == (*j)->getElectrocasnic()->getTip())
                    if ((*i)->getElectrocasnic()->getMarca() > (*j)->getElectrocasnic()->getMarca())
                            schimba = true;
                    else if ((*i)->getElectrocasnic()->getMarca() == (*j)->getElectrocasnic()->getMarca()) 
                        if ((*i)->getElectrocasnic()->getModel() > (*j)->getElectrocasnic()->getModel())
                            schimba = true;
                if (schimba)
                {
                    aux = *i;
                    *i = *j;
                    *j = aux;
                }
            }
        string last_tip = "";
        string last_marca = "";
        for (auto c : cereri_aux)
        {
            string tip_crt = c->getElectrocasnic()->getTip();
            string marca_crt = c->getElectrocasnic()->getMarca();
            string model_crt = c->getElectrocasnic()->getModel();
            if (tip_crt != last_tip) 
            {
                g << endl << "-----" << tip_crt << "-----" << endl;
                last_tip = tip_crt;
                last_marca = ""; 
            }
            if (marca_crt != last_marca)
            {
                g << "   ---" << marca_crt << "---" << endl;
                last_marca = marca_crt;
            }
            g << "      " << model_crt << " (ID: " << c->getID() << ")" << endl;
        }
        g.close();
    }
    cout << "Raport cereri asteptare generat." << endl;
}

void Service::generare_rapoarte()
{
    generare_raport_top_3();

    if (!cereri_asignate.empty())
    {
        ofstream g("../tehnician_durata.csv");
        int durata;
        int Max = -1;
        Tehnician* t;
        for (auto& i : cereri_asignate)
            if (i->get_timp_ramas() > Max)
            {
                Max = i->get_timp_ramas();
                t = i->get_tehnician();
            }
        g << *t << endl << "Durata totala: " << Max;
        g.close();
        cout << "Raport tehnician generat." << endl;
    }
    else
        cout <<"Raportul tehnician nu a putut fi generat: Nu exista cereri asignate." << endl;

    generare_raport_electrocasnice();
}

void Service::afisare_lista_cereri()
{
    cout << "-----Cereri in lucru-----" << endl << endl;
    if (cereri_asignate.empty())
        cout << "   Nu sunt cereri in lucru." << endl << endl;
    else
        for (auto& c : cereri_asignate)
            cout << *c << endl;
            
    cout << "-----Cereri in asteptare-----" << endl << endl;
    if (cereri_depuse.empty())
        cout << "   Nu sunt cereri in asteptare." << endl << endl;
    else
        for (auto& c : cereri_depuse)
            cout << *c << endl;

    cout << "-----Cereri finalizate-----" << endl << endl;
    if (cereri_finalizate.empty())
        cout << "   Nu sunt cereri finalizate." << endl << endl;
    else
        for (auto& c : cereri_finalizate)
            cout << "   " << *c << endl;

    cout << "-----Cereri aruncate-----" << endl << endl;
    if (cereri_aruncate.empty())
        cout << "   Nu sunt cereri aruncate." << endl << endl;
    else
        for (auto& c : cereri_aruncate)
            cout << *c << endl;
}

void wait_enter() {
    cout << endl << "[Apasati ENTER pentru a continua...]";
    cin.get();
}

void Service::cerere_noua()
{
    clear_screen();
    afisare_lista_electrocasnice();
    cout << "Introduceti cererea noua: " << endl;
    cout << "(Tip[Televizor, Frigider, MasinaSpalat],Marca,Model,An fabricatie,Specificatie[Diagonala, Congelator, Capacitate],Complexitate[0-5])" << endl;
    string data;
    getline(cin, data);
    vector<string> date;
    date = split(data, ',');
    if (date.size() < 6)
    {
        cout << "EROARE: Date insuficiente" << endl;
        cout << endl << "[Apasati ENTER pentru a continua...]";
        cin.get();
        return;
    }
    if (date.size() == 6)
    {
        date.push_back("");
            for (int i = 5; i >= 4; i--) 
            {
                date[i + 1] = date[i];
            }
            date[4] = "0"; 
    }
    string date_nou="";
    for (int i = 0; i < 6; i++) 
            date_nou += date[i] + ",";
    date_nou.pop_back();
    try
        {  
            Electrocasnic* e;
            e = ElectrocasnicFactory::creareElectrocasnic(date_nou);
            Cerere* c = new Cerere(e, stoi(date[6]));
            c->set_pret(c->calculeaza_pret());
            c->set_pret_produs(get_pret_catalog(c->getElectrocasnic()->getTip(), c->getElectrocasnic()->getMarca()));
            adauga_cerere(c);
        }
        catch(const std::exception& e)
        {
            cout << "Electrocasnic invalid" << e.what() << endl << endl;
        }
        cout << endl << "[Apasati ENTER pentru a continua...]";
        cin.get();
}

void Service::afisare_optiuni()
{
    cout << "       ┌───────────────┐" << endl;
    cout << "       │ MENIU SERVICE │" << endl;
    cout << "       └───────────────┘" << endl << endl;
    cout << "┌─────────────────────────────┐" << endl;
    cout << "│0. Iesire                    │" << endl << "│                             │" << endl;
    cout << "│1. Incarcare date din fisier │" << endl << "│                             │" << endl;
    cout << "│2. Simulare n ticuri         │" << endl << "│                             │" << endl;
    cout << "│3. Simulare 1 tic            │" << endl << "│                             │" << endl;
    cout << "│4. Gestiune angajati         │" << endl << "│                             │" << endl;
    cout << "│5. Gestiune electrocasnice   │" << endl << "│                             │" << endl;
    cout << "│6. Cerere noua               │" << endl << "│                             │" << endl;
    cout << "│7. Generare rapoarte         │" << endl << "│                             │" << endl;
    cout << "│8. Lista cereri              │" << endl << "│                             │" << endl;
    cout << "│9. Afisare status curent     │" << endl;
    cout << "└─────────────────────────────┘" << endl;
}

void Service::meniu_angajati()
{
    int opt, opt2, id_cautat;
    bool gasit;
    string data, info_nou;
    vector<string> date;
    Angajat* a;
    vector<string> angajati_posibili = {"Tehnician", "Receptioner", "Supervizor"};
    bool ruleaza = true;
    while (ruleaza)
    {
            clear_screen();
            cout << "      ┌────────────────┐" << endl;
            cout << "      │ MENIU ANGAJATI │" << endl;
            cout << "      └────────────────┘" << endl << endl;
            cout << "┌─────────────────────────────┐" << endl;
            cout << "│0. Inapoi                    │" << endl << "│                             │" << endl;
            cout << "│1. Adauga angajat            │" << endl << "│                             │" << endl;
            cout << "│2. Modifica angajat          │" << endl << "│                             │" << endl;
            cout << "│3. Sterge angajat            │" << endl << "│                             │" << endl;
            cout << "│4. Cautare Angajat dupa CNP  │" << endl << "│                             │" << endl;
            cout << "│5. Afisare lista angajati    │" << endl << "│                             |" << endl;
            cout << "└─────────────────────────────┘" << endl << endl;
            opt = validare_int(" > Introduceti optiunea dvs: ");
        switch (opt)
        {
            case 0:
                ruleaza = false;
                break;
            case 1:
                clear_screen();
                cout << "Introduceti datele angajatului: " << endl;
                cout << "(Tip[Tehnician, Receptioner, Supervizor],Nume,Prenume,CNP,zi_angajare,luna_angajare,an_angajare,Oras)" << endl;
                getline(cin, data);
                date = split(data, ',');
                cout << endl;
                if (date.size() < 8)
                {
                    cout << "EROARE: Date insuficiente!" << endl;
                    cout << endl << "[Apasati ENTER pentru a continua...]";
                    cin.ignore(1000, '\n');
                    break;
                }
                for (auto& i : angajati_posibili)
                    if (i == date[0])
                    {
                        try
                        {
                            a = AngajatFactory::creareAngajat(data);
                            if (a->getTip() == "Tehnician" && date.size() > 8)
                            {
                                for (int j = 8; j < date.size(); j++)
                                    ((Tehnician*)a)->adauga_lista_electrocasnice(date[j]);
                            }
                            angajeaza(a);
                            }
                        catch(const std::exception& e)
                        {
                            cout << "Angajat invalid" << e.what() << endl << endl;
                        }        
                    }
                a = nullptr;
                cout << endl << "[Apasati ENTER pentru a continua...]";
                cin.ignore(1000, '\n');
                break;
            case 2:
                clear_screen();
                if (angajati.empty())
                {
                    cout << "Nu exista angajati!" << endl;
                    wait_enter();
                    break;
                }
                afisare_lista_angajati();
                id_cautat = validare_int("Alegeti ID-ul: ");
                clear_screen();
                gasit = false;
                for (auto& i : angajati)
                {
                    if (i->get_ID() == id_cautat)
                    {
                        gasit = true;
                        a = i;
                    }
                }
                if (!gasit)
                {
                    cout << "EROARE: ID-ul nu a fost gasit";
                    wait_enter();
                    break;
                }
                opt = 4;
                    cout << *a << endl << endl
                        << "0. Inapoi" << endl << endl 
                        << "1. Modifica nume" << endl << endl 
                        << "2. Modifica prenume" << endl << endl 
                        << "3. Modifica oras" << endl << endl;
                    cout <<" > Introduceti optiunea dvs: ";
                    cin >> opt2;
                    if (opt2 == 0)
                        break;
                    else if (opt2 == 1)
                    {
                        cout <<" > Introduceti numele nou: ";
                        cin >> info_nou;
                        a->set_nume(info_nou);
                    }
                    else if (opt2 == 2)
                    {
                        cout <<" > Introduceti prenumele nou: ";
                        cin >> info_nou;
                        a->set_prenume(info_nou);
                    }
                    else if (opt2 == 3)
                    {
                        cout <<" > Introduceti orasul nou: ";
                        cin >> info_nou;
                        a->set_oras(info_nou);
                    }
                    else 
                    {
                        cout << "Introduceti o optiune de la 0 la 5";
                        cout << endl << "[Apasati ENTER pentru a continua...]";
                        cin.get();
                        break;
                    }
                cout << "Modificare efectuata!" << endl;
                wait_enter();
                break;
            case 3:
                clear_screen();
                if (angajati.empty())
                {
                    cout << "Nu exista angajati!" << endl;
                    wait_enter();
                    break;
                }
                afisare_lista_angajati();
                id_cautat = validare_int("Alegeti ID-ul: ");
                clear_screen();
                gasit = false;
                for (auto& i : angajati)
                {
                    if (i->get_ID() == id_cautat)
                    {
                        gasit = true;
                        a = i;
                        break;
                    }
                }
                if (!gasit)
                {
                    cout << "EROARE: ID-ul nu a fost gasit" << endl;
                    wait_enter();
                    break;
                }
                for (auto i = angajati.begin(); i != angajati.end(); i++)
                {
                    if ((*i)->get_ID() == id_cautat)
                    {
                        if ((*i)->getTip() == "Tehnician")
                        {
                            auto j = cereri_asignate.begin();
                            while (j != cereri_asignate.end())
                            {
                                if ((*j)->get_tehnician()->get_ID() == id_cautat)
                                {   
                                    (*j)->set_status("DEPUSA");
                                    (*j)->set_tehnician(nullptr);
                                    cereri_depuse.push_back(*j);
                                    j = cereri_asignate.erase(j);
                                }
                                else
                                    j++;
                            }
                        }
                        else if ((*i)->getTip() == "Receptioner")
                        {
                            Receptioner* r = nullptr;
                            Receptioner* i_sters = (Receptioner*)(*i);
                            for (auto& j : angajati)
                            {
                                if (j->getTip() == "Receptioner" &&
                                    j->get_ID() != id_cautat)
                                    {
                                        r = (Receptioner*)j;
                                    }
                            }  
                            if (r != nullptr)
                            {
                                for (auto k : i_sters->get_lista_ID())
                                    r->adauga_lista_ID(k);
                            }                                  
                        }
                        dezangajeaza((*i)->get_ID());
                        break;
                    }
                }
                wait_enter();
                break;
            case 4:
                clear_screen();
                cout << "Alegeti CNP-ul: ";
                cin >> info_nou;
                gasit = false;
                for (auto& i : angajati)
                {
                    if (i->get_CNP() == info_nou)
                    {
                        gasit = true;
                        a = i;
                    }
                }
                if (!gasit)
                {
                    cout << "EROARE: CNP-ul nu a fost gasit";
                    wait_enter();
                    break;
                }
                afisare_dupa_CNP(info_nou);
                wait_enter();
                break;
            case 5:
                clear_screen();
                if (angajati.empty())
                {
                    cout << "Nu exista angajati!" << endl;
                    wait_enter();
                    break;
                }
                afisare_lista_angajati();
                wait_enter();
                break;
            default:
                clear_screen();
                cout << "Introduceti o optiune de la 0 la 5";
                cout << endl << "[Apasati ENTER pentru a continua...]";
                cin.get();
                break;
        }
    }
}

void Service::meniu_electrocasnice()
{
    int opt;
    bool gasit;
    string data;
    vector<string> date;
    Electrocasnic* e;
    vector<string> electrocasnice_posibile = {"Televizor", "Frigider", "MasinaSpalat"};
    bool ruleaza = true;
    while (ruleaza)
    {
            clear_screen();
            cout << "   ┌──────────────────────┐" << endl;
            cout << "   │ MENIU ELECTROCASNICE │" << endl;
            cout << "   └──────────────────────┘" << endl << endl;
            cout << "┌─────────────────────────────┐" << endl;
            cout << "│0. Inapoi                    │" << endl << "│                             │" << endl;
            cout << "│1. Adauga electrocasnic      │" << endl << "│                             │" << endl;
            cout << "│2. Sterge electrocasnic      │" << endl << "│                             │" << endl;
            cout << "│3. Afisare catalog           │" << endl << "│                             │" << endl;
            cout << "│4. Afisare Lista reparatii   │" << endl << "│                             │" << endl;
            cout << "│5. Afisare aparate aruncate  │" << endl << "│                             |" << endl;
            cout << "└─────────────────────────────┘" << endl << endl;
            opt = validare_int(" > Introduceti optiunea dvs: ");
        switch (opt)
        {
            case 0:
                ruleaza = false;
                break;
            case 1:
                clear_screen();
                cout << "Introduceti datele aparatului: " << endl;
                cout << "(Tip[Televizor, Frigider, MasinaSpalat],Marca,Model,An fabricatie,Pret catalog,Specificatie[Diagonala, Congelator, Capacitate])" << endl;
                getline(cin, data);
                date = split(data, ',');
                cout << endl;
                if (date.size() < 6)
                {
                    cout << "EROARE: Date insuficiente!" << endl;
                    cout << endl << "[Apasati ENTER pentru a continua...]";
                    cin.ignore(1000, '\n');
                    break;
                }
                for (auto& i : electrocasnice_posibile)
                    if (i == date[0])
                    {
                        try
                        {
                            e = ElectrocasnicFactory::creareElectrocasnic(data);
                            adauga_electrocasnic(e);
                        }
                        catch(const std::exception& e)
                        {
                            cout << "Electrocasnic invalid" << e.what() << endl << endl;
                        }        
                    }
                e = nullptr;
                cout << endl << "[Apasati ENTER pentru a continua...]";
                cin.get();
                break;      
            case 2:
                clear_screen();
                if (electrocasnice.empty())
                {
                    cout << "Nu exista electrocasnice in catalog!" << endl;
                    wait_enter();
                    break;
                }
                afisare_lista_electrocasnice();
                cout << "Alegeti marca si modelul: " << endl;
                cout << "(Marca Model)" << endl << endl;
                getline(cin, data);
                clear_screen();
                gasit = false;
                for (auto i = electrocasnice.begin(); i != electrocasnice.end(); i++)
                {
                    if ((*i)->getMarca() + " " + (*i)->getModel() == data)
                    {
                        delete *i;
                        electrocasnice.erase(i);
                        gasit = true;
                        break;
                    }
                }
                if (!gasit)
                {
                    cout << "EROARE: aparatul nu a fost gasit" << endl;
                    cout << endl << "[Apasati ENTER pentru a continua...]";
                    cin.get();
                    break;
                }
                else
                    cout << "Electrocasnic sters.";
                cout << endl << "[Apasati ENTER pentru a continua...]";
                cin.get();
                break;
            case 3:
                clear_screen();
                if (electrocasnice.empty())
                {
                    cout << "Nu exista electrocasnice!" << endl;
                    wait_enter();
                    break;
                }
                afisare_lista_electrocasnice();
                wait_enter();
                break;
            case 4:
                clear_screen();
                afisare_produse_finalizate();
                wait_enter();
                break;
            case 5:
                clear_screen();
                afisare_produse_aruncate();
                wait_enter();
                break;
            default:
                clear_screen();
                cout << "Introduceti o optiune de la 0 la 5";
                cout << endl << "[Apasati ENTER pentru a continua...]";
                cin.get();
                break;
        }
    }
}

void Service::meniu()
{
    bool ruleaza = true;
    string nume_fisier{""};
    while(ruleaza)
    {
        clear_screen();
        afisare_optiuni();
        int opt;
        opt = validare_int(" > Introduceti optiunea dvs: "); 
        switch (opt)
        {
            case 0:
                ruleaza = false;
                break;

            case 1:
                clear_screen();
                cout << "Introduceti numele testului (normal, date_invalide, echilibru, lipsa_personal): " << endl;
                cin >> nume_fisier;
                nume_fisier = "../tests/" + nume_fisier + ".csv";
                cout << endl;
                incarca_date(nume_fisier);
                cin.ignore(1000, '\n');
                wait_enter();
                break;

            case 2:
                clear_screen();
                if (min_angajati())
                {
                    int nr_ticuri = validare_int("Introduceti numarul de ticuri: ");
                    for (int i = 0; i < nr_ticuri; i++)
                        simuleaza_tic();
                }
                else
                    cout << "Atentie! Nu sunt suficienti angajati!" << endl;
                wait_enter();
                break;

            case 3:
                clear_screen();
                simuleaza_tic();
                wait_enter();
                break;

            case 4:
                clear_screen();
                meniu_angajati();
                break;

            case 5:
                clear_screen();
                meniu_electrocasnice();
                break;

            case 6:
                clear_screen();
                cerere_noua();
                break;

            case 7:
                clear_screen();
                generare_rapoarte();
                wait_enter();
                break;

            case 8:
                clear_screen();
                afisare_lista_cereri();
                wait_enter();
                break;

            case 9:
                clear_screen();
                afisare_status_curent();
                wait_enter();
                break;

            default:
                clear_screen();
                cout << "Optiune invalida!" << endl;
                cout << endl << "[Apasati ENTER pentru a continua...]";
                cin.get();
                break;
        }
    }
}