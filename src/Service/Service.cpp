#include "Service.h"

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
    cout << "Adaugat la catalog:    " << e->getTip() << ' ' << e->getMarca() << endl << endl;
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
        cout << "Cerere aruncata: Nu exista produsul in catalog" << endl << endl;
        return;
    }
    if (c->get_status() == "IMPOSIBILA")
    {
        cereri_aruncate.push_back(c);
        cout << "Cerere aruncata: Complexitate 0" << endl << endl;
        return;
    }
    c->set_pret(get_pret_catalog(c->getElectrocasnic()->getTip(), c->getElectrocasnic()->getMarca()));
    c->set_pret(c->calculeaza_pret());
    cereri_depuse.push_back(c);
    cout << c->get_timestamp() << "    Cerere inregistrata (ID: " << c->getID() << " ";
    vector<Receptioner*> receptioneri_disponibili;
    for (auto& i : angajati)
        if (i->getTip() == "Receptioner")
        {
            receptioneri_disponibili.push_back((Receptioner*)i);
        }
    int index = c->getID() % receptioneri_disponibili.size();
    Receptioner* r = receptioneri_disponibili[index];
    r->adauga_lista_ID(c->getID());
    cout << "preluata de receptionerul " << r->get_nume();
    cout << ") --- Pret estimat: " << c->get_pret()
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
            if (tehnician_eligibil((Tehnician*)i, c))    //dinamic cast functie?
                if (((Tehnician*)i)->get_nr_cereri() < min_cereri)
                {
                    tehnician_bun = (Tehnician*)i;
                    min_cereri = ((Tehnician*)i)->get_nr_cereri();
                }
    }
    return tehnician_bun;
}

bool Service::min_angajati()
{
    int nr_teh = 0;
    int nr_rec = 0;
    int nr_sup = 0;
    for (auto& i : angajati)
    {
        if (nr_teh >= 3 && nr_rec >= 1 && nr_sup >= 1)
            return true;
        if (i->getTip() == "Tehnician")
            nr_teh++;
        if (i->getTip() == "Receptioner")
            nr_rec++;
        if (i->getTip() == "Supervizor")
            nr_sup++;
    }
    return false;
}

void Service::simuleaza_tic()
{
    if (!min_angajati())
    {
        cout << "Atentie! Nu sunt suficienti angajati!" << endl;
        return;
    }
    vector<int> muncitori_tic_curent;
    if (!cereri_asignate.empty())
    {
        auto i = cereri_asignate.begin();
        bool a_muncit = false;
        while (i != cereri_asignate.end())
        {
            Cerere* c = *i;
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
            Tehnician* t = cauta_tehnician(c);
            if (t != nullptr)
            {
                cereri_asignate.push_back(c);
                c->asigneaza_tehnician(t);
                t->adauga_cerere();
                i = cereri_depuse.erase(i);
                cout << "Cererea " << c->getID() << " a fost asignata tehnicianului " << t->get_nume() << endl << endl;
            }
            else
                i++;
        }
    }
    if (!cereri_depuse.empty())
    {
        cout << "Cereri in asteptare: #";
        for (auto& i : cereri_depuse)
            cout << i->getID() << ' ';   
        cout << endl;
    }
    if (cereri_depuse.empty() && cereri_asignate.empty())
        cout << "Nu exista cereri" << endl;
    cout << "---------------------------------------------------------------------------------------";
}

void Service::incarca_date(ifstream& f)
{
    string linie;
    vector<string> angajati_posibili = {"Tehnician", "Receptioner", "Supervizor"};
    vector<string> electrocasnice_posibile = {"Televizor", "Frigider", "MasinaSpalat"};
    while(getline(f, linie))
    {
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
                        cout << "Angajat invalid..." << e.what() << endl;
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
                            this_thread::sleep_for(chrono::seconds(1));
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