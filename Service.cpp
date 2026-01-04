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
}

void Service::angajeaza(Angajat* a)
{
    angajati.push_back(a);
    cout << "Angajat inregistrat (ID: " << a->get_ID() << ")" << endl; 
}

void Service::adauga_electrocasnic(Electrocasnic* e)
{
    electrocasnice.push_back(e);
    cout << "Adaugat la catalog (" << e->getTip() << ")" << endl; 
}

void Service::adauga_cerere(Cerere* c)
{
    cereri_depuse.push_back(c);
    cout << "Cerere inregistrata (ID: " << c->getID() << ")" << endl; 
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

void Service::simuleaza_tic()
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
            cout << "Cererea " << c->getID() << " a fost asignata tehnicianului " << t->get_nume() << endl;
        }
        else
            i++;
    }
    i = cereri_asignate.begin();
    while (i != cereri_asignate.end())
    {
        Cerere* c = *i;
        c->proceseaza_tic();
        if(c->get_status() == "FINALIZATA")
        {
            cereri_finalizate.push_back(c);
            i = cereri_asignate.erase(i);
            cout << "Cererea " << c->getID() << " a fost finalizata cu succes" << endl;
        }
        else
        i++;
    }
}