---ATENTIE! : pentru ca programul sa citeasca din o cerere corect trebuie
pus si un pret, un int oricare de exemplu 0. Acest lucru nu se aplica
si atunci cand facem manual o cerere noua din program, deoarece pretul
se va lua automat din catalog.

--- normal:
{
    Ar trebui ca toate datele sa fie citite cu succes
    Cererile sunt procesate si asignate cu succes, iar apoi finalizate
    Marin nu are de lucru - are salariu de baza 
    Radu are 2 cereri de lucru deci salariu mai mare decat cel de baza 
    -Verificare in rapoarte
    Cerere noua: 
    MasinaSpalat,Whirlpool,AKZM757,2023,5000,140,2
    - o va lua Marin
}

--- date_invalide:
{
    Se testeaza lucruri precum validarea numelui, a CNP-ului
    Se testeaza daca doar produsele din catalog sunt acceptate
    in cereri
    Se testeaza cereri cu complexitate 0 (sunt aruncate)
    Desi multe date sunt invalide ele nu vor cauza erori precut segfault
}

--- echilibru:
{
    Se asteapta o incarcare echilibrata a tehnicienilor
    Dupa ce incarcam datele si simulam primul tic,
    deoarece toti stiu sa repare acelasi aparat,
    se vor asigna cele 5 cereri in mod cat de egal posibil la toti 3
}

--- lipsa_personal:
{
    Din cauza ca nu avem suficienti tehnicieni, nu vom putea simula 
    ticuri, insa putem angaja personal nou si apoi va merge foarte bine
}
