#include <iostream>
#include <vector>
#include<regex>
#include<ctime>
#include<sstream>
using namespace std;

enum Specializacija {
	KARDIOLOGIJA, ORTOPEDIJA, DERMATOLOGIJA, PEDIJATRIJA, OPSTA_MEDICINA
};

const char* SpecializacijaNazivi[] = {
	"KARDIOLOGIJA", "ORTOPEDIJA", "DERMATOLOGIJA", "PEDIJATRIJA", "OPSTA MEDICINA"
};

const char* crt = "\n-------------------------------------------\n";
char* AlocirajNiz(const char* sadrzaj, bool dealociraj = false) {
	if (sadrzaj == nullptr)return nullptr;
	int vel = strlen(sadrzaj) + 1;
	char* temp = new char[vel];
	strcpy_s(temp, vel, sadrzaj);
	if (dealociraj)
		delete[]sadrzaj;
	return temp;
}
int zadnjeDvije()
{
	time_t t = time(0);
	tm now;
	localtime_s(&now, &t);
	return(now.tm_year + 1900) % 100;
}
char* GenerisiSifru(const char* imeprezime, int broj)
{
	if (imeprezime == nullptr)
		return nullptr;
	char inicijlaIme = imeprezime[0];
	const char* prezime = strchr(imeprezime, ' ');
	char inicijalPrezime = prezime[1];
	if (islower(inicijlaIme))
		inicijlaIme = toupper(inicijlaIme);
	if (islower(inicijalPrezime))
		inicijalPrezime = toupper(inicijalPrezime);
	int godine = zadnjeDvije();
	char* ID = new char[20];
	sprintf_s(ID, 20, "%02d-%c%c-%03d", godine, inicijlaIme, inicijalPrezime, broj);
	return ID;
}
bool ValidirajSifru(string sifra)
{
	return regex_match(sifra, regex("[1-9]{2}[-][A-Z]{2}[-][0-9]{3}"));
}
template<class T1, class T2, int max>
class KolekcijaG1 {
	T1* _elementi1[max];
	T2* _elementi2[max];
	int _trenutno;
public:
	KolekcijaG1()
	{
		_trenutno = 0;
	}
	KolekcijaG1(const KolekcijaG1& obj)
	{
		_trenutno = obj._trenutno;
		for (int i = 0; i < _trenutno; i++)
		{
			_elementi1[i] = new T1(*obj._elementi1[i]);
			_elementi2[i] = new T2(*obj._elementi2[i]);
		}
	}
	KolekcijaG1& operator=(const KolekcijaG1& obj)
	{
		if (this != &obj)
		{
			for (int i = 0; i < _trenutno; i++)
			{
				delete _elementi1[i]; _elementi1[i] = nullptr;
				delete _elementi2[i]; _elementi2[i] = nullptr;
			}
			_trenutno = obj._trenutno;
			for (int i = 0; i < _trenutno; i++)
			{
				_elementi1[i] = new T1(*obj._elementi1[i]);
				_elementi2[i] = new T2(*obj._elementi2[i]);
			}
		}return *this;
	}
	void AddElement(T1 el1, T2 el2)
	{
		_elementi1[_trenutno] = new T1(el1);
		_elementi2[_trenutno] = new T2(el2);
		_trenutno++;
	}
	KolekcijaG1<T1, T2, max>InsertAt(int lokacija, T1 el1, T2 el2)
	{
		for (int i = _trenutno; i > lokacija; i--)
		{
			_elementi1[i] = _elementi1[i - 1];
			_elementi2[i] = _elementi2[i - 1];
		}
		_elementi1[lokacija] = new T1(el1);
		_elementi2[lokacija] = new T2(el2);
		_trenutno++;
		KolekcijaG1<T1, T2, max>novi = *this;
		return novi;
	}
	KolekcijaG1<T1, T2, max>* RemoveRange(int OD, int DO)
	{
		if (OD<0 || DO >= _trenutno || OD>DO)
			throw exception("Neispravan opseg");
		KolekcijaG1<T1, T2, max>* novi = new KolekcijaG1();
		for (int i = OD; i <= DO; i++)
		{
			novi->AddElement(*_elementi1[i], *_elementi2[i]);
			delete _elementi1[i]; _elementi1[i] = nullptr;
			delete _elementi2[i]; _elementi2[i] = nullptr;
		}
		int kol = DO - OD + 1;
		for (int i = DO + 1; i < _trenutno; i++)
		{
			_elementi1[i - kol] = _elementi1[i];
			_elementi2[i - kol] = _elementi2[i];
		}
		for (int i = _trenutno - kol; i < _trenutno; i++)
		{
			_elementi1[i] = nullptr;
			_elementi2[i] = nullptr;
		}
		_trenutno -= kol;
		return novi;
	}
	~KolekcijaG1()
	{
		for (int i = 0; i < _trenutno; i++)
		{
			delete _elementi1[i]; _elementi1[i] = nullptr;
			delete _elementi2[i]; _elementi2[i] = nullptr;
		}
	}
	T1& getElement1(int lokacija) const { return *_elementi1[lokacija]; }
	T2& getElement2(int lokacija) const { return *_elementi2[lokacija]; }
	int getTrenutno() const { return _trenutno; }
	friend ostream& operator<< (ostream& COUT, KolekcijaG1& obj) {
		for (size_t i = 0; i < obj._trenutno; i++)
			COUT << obj.getElement1(i) << " " << obj.getElement2(i) <<
			endl;
		return COUT;
	}
};
class Termin {
	int* _sati; int* _minute; int* _sekunde;
public:
	Termin(int s = 0, int m = 0, int k = 0) {
		_sati = new int(s);
		_minute = new int(m);
		_sekunde = new int(k);
	}
	Termin(const Termin& obj)
	{
		_sati = new int(*obj._sati);
		_minute = new int(*obj._minute);
		_sekunde = new int(*obj._sekunde);
	}
	Termin& operator=(const Termin& obj)
	{
		if (this != &obj)
		{
			*_sati = *obj._sati;
			*_minute = *obj._minute;
			*_sekunde = *obj._sekunde;
		}return *this;
	}
	bool operator==(const Termin& obj)const
	{
		return *_sati == *obj._sati,
			* _minute == *obj._minute,
			* _sekunde == *obj._sekunde;
	}
	~Termin() {
		delete _sati; delete _minute; delete _sekunde;
	}
	int getSati() const { return *_sati; }
	int getMinute() const { return *_minute; }
	int getSekunde() const { return *_sekunde; }
	friend ostream& operator<<(ostream& COUT, const Termin& t) {
		COUT << *t._sati << ":" << *t._minute << ":" << *t._sekunde;
		return COUT;
	}
};
class Dogadjaj {
protected:
	Termin _termin;
public:
	Dogadjaj(Termin termin) : _termin(termin) {}
	virtual ~Dogadjaj() {}
	virtual string Info() const = 0;
	const Termin& getTermin() const { return _termin; }
	virtual Dogadjaj* Clone()const = 0;
};
class Predavanje :public Dogadjaj {
	char* _tema;
	Specializacija _specijalizacija;
public:
	Predavanje(Termin& termin, const char* tema, Specializacija spec) :Dogadjaj(termin)
	{
		_tema = AlocirajNiz(tema);
		_specijalizacija = spec;
	}
	Predavanje(const Predavanje& obj) :Dogadjaj(obj)
	{
		_tema = AlocirajNiz(obj._tema);
		_specijalizacija = obj._specijalizacija;
	}
	Predavanje& operator=(const Predavanje& obj)
	{
		if (this != &obj)
		{
			delete[] _tema;
			_tema = AlocirajNiz(obj._tema);
			_specijalizacija = obj._specijalizacija;
		}return *this;
	}
	~Predavanje() {
		delete[] _tema;
	}
	virtual string Info() const override
	{
		stringstream ss;
		ss << _termin.getSati() << ":" << _termin.getMinute() << ":" << _termin.getSekunde() << " "
			<< _tema << " " << SpecializacijaNazivi[_specijalizacija] << endl;
		return ss.str();
	}
	virtual Dogadjaj* Clone()const override
	{
		return new Predavanje(*this);
	}
	const char* GetTema() const { return _tema; }
	Specializacija GetSpecijalizacija() const {
		return _specijalizacija;
	}
};
class Ucesnik {
	static int _id; //iskoristiti za praæenje rednog broja ucesnika i generisanje jedinstvene sifre
	char* _sifra; //sifra u formatu GG-IN-BBB, pojasnjena u main funkciji, generisati prilikom kreiranja objekta
	char* _imePrezime;
	vector<Dogadjaj*> _prijavljeni;
public:
	Ucesnik(const char* imePrezime) {
		_imePrezime = AlocirajNiz(imePrezime);
		_sifra = GenerisiSifru(_imePrezime, _id++);
	}
	Ucesnik(const Ucesnik& obj)
	{
		_imePrezime = AlocirajNiz(obj._imePrezime);
		_sifra = AlocirajNiz(obj._sifra);
		for (int i = 0; i < _prijavljeni.size(); i++)
		{
			_prijavljeni.push_back(obj._prijavljeni[i]->Clone());
		}
	}
	Ucesnik& operator=(const Ucesnik& obj)
	{
		if (this != &obj)
		{
			delete[] _imePrezime;
			delete[] _sifra;
			for (auto prijava : _prijavljeni)
				delete prijava;
			_prijavljeni.clear();
			_imePrezime = AlocirajNiz(obj._imePrezime);
			_sifra = AlocirajNiz(obj._sifra);
			for (int i = 0; i < _prijavljeni.size(); i++)
			{
				_prijavljeni.push_back(obj._prijavljeni[i]->Clone());
			}
		}return *this;
	}
	bool operator==(const Ucesnik& obj)
	{
		return strcmp(_imePrezime, obj._imePrezime) == 0;
	}
	bool PrijaviSe(Predavanje pred)
	{
		for (int i = 0; i < _prijavljeni.size(); i++)
		{
			if (pred.getTermin() == _prijavljeni[i]->getTermin())
				return false;
		}
		_prijavljeni.push_back(new Predavanje(pred));
		return true;
	}
	//metoda provjerava da li ucesnik ima taj broj predavanja
	bool provjeriBrojPredavanja(int brojPredavanja)
	{
		return _prijavljeni.size() >= brojPredavanja;
	}
	~Ucesnik() {
		delete[] _imePrezime;
		delete[] _sifra;
		for (auto prijava : _prijavljeni)
			delete prijava;
		_prijavljeni.clear();
	}
	const char* getSifra() const { return _sifra; }
	const char* getImePrezime() const { return _imePrezime; }
	vector<Dogadjaj*>& getDogadjaji() { return _prijavljeni; }
	friend ostream& operator<<(ostream& COUT, const Ucesnik& obj) {
		COUT << obj.getImePrezime() << obj.getSifra() << endl;
		return COUT;
	}
};
int Ucesnik::_id = 1;
class Tim {
	char* _naziv;
	vector<Ucesnik> _clanovi;
public:
	Tim(const char* naziv) {
		_naziv = AlocirajNiz(naziv);
	}
	Tim(const Tim& obj)
	{
		_naziv = AlocirajNiz(obj._naziv);
		_clanovi = obj._clanovi;
	}
	Tim& operator=(const Tim& obj)
	{
		if (this != &obj)
		{
			delete[] _naziv;
			_naziv = AlocirajNiz(obj._naziv);
			_clanovi = obj._clanovi;
		}return *this;
	}
	void DodajUcesnika(Ucesnik ucesnik)
	{
		for (int i = 0; i < _clanovi.size(); i++)
		{
			if (ucesnik == _clanovi[i])
				throw exception("Ucesnik je vec clan");
		}
		_clanovi.push_back(ucesnik);
	}

	bool provjeraUcesnika(const char* sifra)
	{
		for (int i = 0; i < _clanovi.size(); i++)
		{
			if (strcmp(sifra, _clanovi[i].getSifra()) == 0)
				return true;
		}
		return false;
	}
	~Tim() {
		delete[] _naziv;
	}
	vector<Ucesnik>& getUcesnici() { return _clanovi; }
	const char* getNaziv() const { return _naziv; }
	friend ostream& operator<<(ostream& COUT, const Tim& obj) {
		COUT << obj._naziv << endl;
		for (int i = 0; i < obj._clanovi.size(); i++)
		{
			COUT << obj._clanovi[i].getImePrezime() << endl;
			COUT << obj._clanovi[i].getSifra() << endl;
		}
		return COUT;
	}
};
/*
Klasa Konferencija omogucava organizaciju i pracenje koji timovi i
ucesnici prisustvuju kojim predavanjima,
ali sama ne sadrzi direktno predavanja, vec ih povezuje preko ucesnika
i timova.
*/
class Konferencija {
	char* _naziv;
	KolekcijaG1<Tim*, Tim*, 20> _timovi;
public:
	Konferencija(const char* naziv)
	{
		_naziv = AlocirajNiz(naziv);
	}
	Konferencija(const Konferencija& obj)
	{
		_naziv = AlocirajNiz(obj._naziv);
		_timovi = obj._timovi;
	}
	Konferencija& operator=(const Konferencija& obj)
	{
		if (this != &obj)
		{
			delete[] _naziv; _naziv = nullptr;
			_naziv = AlocirajNiz(obj._naziv);
			_timovi = obj._timovi;
		}
	}
	void DodajTimove(Tim& t1, Tim& t2)
	{

		_timovi.AddElement(&t1, &t2);

	}
	bool postojeciTim(const char* naziv)
	{
		for (int i = 0; i < _timovi.getTrenutno(); i++)
		{
			if (strcmp(naziv, _timovi.getElement1(i)->getNaziv()) == 0
				|| strcmp(naziv, _timovi.getElement1(i)->getNaziv()) == 0)
				return true;
		}
		return false;
	}
	bool PrijaviDogadjaj(const char* naziv, const char* sifra, Predavanje pred)
	{
		if (!postojeciTim(naziv))
			return false;
		for (int i = 0; i < _timovi.getTrenutno(); i++)
		{
			if (strcmp(naziv, _timovi.getElement1(i)->getNaziv()) == 0
				|| strcmp(naziv, _timovi.getElement1(i)->getNaziv()) == 0) {
				if (strcmp(naziv, _timovi.getElement1(i)->getNaziv()) == 0)
				{
					if (!_timovi.getElement1(i)->provjeraUcesnika(sifra))
						return false;
					for (int j = 0; j < _timovi.getElement1(i)->getUcesnici().size(); j++)
					{
						if (strcmp(sifra, _timovi.getElement1(i)->getUcesnici()[j].getSifra()) == 0)
						{
							return _timovi.getElement1(i)->getUcesnici()[j].PrijaviSe(pred);
						}
					}
				}
				else
				{
					if (!_timovi.getElement2(i)->provjeraUcesnika(sifra))
						return false;
					for (int j = 0; j < _timovi.getElement2(i)->getUcesnici().size(); j++)
					{
						if (strcmp(sifra, _timovi.getElement2(i)->getUcesnici()[j].getSifra()) == 0)
						{
							return _timovi.getElement2(i)->getUcesnici()[j].PrijaviSe(pred);
						}
					}
				}
			}
		}
	}
	vector<Ucesnik*>operator()(int brojPredavanja)
	{
		vector<Ucesnik*>temp;
		for (int i = 0; i < _timovi.getTrenutno(); i++)
		{
			for (int j = 0; j < _timovi.getElement1(i)->getUcesnici().size(); j++)
			{
				if (_timovi.getElement1(i)->getUcesnici()[j].provjeriBrojPredavanja(brojPredavanja))
					temp.push_back(new Ucesnik(_timovi.getElement1(i)->getUcesnici()[j]));
			}
			for (int j = 0; j < _timovi.getElement2(i)->getUcesnici().size(); j++)
			{
				if (_timovi.getElement2(i)->getUcesnici()[j].provjeriBrojPredavanja(brojPredavanja))
					temp.push_back(new Ucesnik(_timovi.getElement2(i)->getUcesnici()[j]));
			}
		}
		return temp;
	}
	~Konferencija() {
		delete[] _naziv; _naziv = nullptr;
	}
	char* getNaziv() const { return _naziv; }
	KolekcijaG1<Tim*, Tim*, 20>& getTimovi() { return _timovi; }
	friend ostream& operator<<(ostream& COUT, const Konferencija& obj) {
		COUT << obj._naziv << endl;
		for (int i = 0; i < obj._timovi.getTrenutno(); i++)
		{
			Tim* tim1 = obj._timovi.getElement1(i);
			Tim* tim2 = obj._timovi.getElement2(i);

			if (tim1)
			{
				COUT << *tim1;
			}
			if (tim2)
			{
				COUT << *tim2;
			}
		}
		return COUT;
	}
};

const char* GetOdgovorNaPrvoPitanje() {
	cout << "Pitanje -> Pojasnite razliku izmeðu virtualnih i cistih virtualnih metoda, te korelaciju virtualnih metoda sa polimorfizmom (navesti kratki primjer) ? \n";
	return "Odgovor -> OVDJE UNESITE VAS ODGOVOR";
}
const char* GetOdgovorNaDrugoPitanje() {
	cout << "Pitanje -> Pojasniti razliku izmedju konstruktora kopije i move konstruktora, razlike u implementaciji, te navesti primjere implicitnog i eksplicitnog poziva ? \n";
	return "Odgovor -> OVDJE UNESITE VAS ODGOVOR";
}
int main() {

	cout << GetOdgovorNaPrvoPitanje() << endl;
	cin.get();
	cout << GetOdgovorNaDrugoPitanje() << endl;
	cin.get();
	/* sifra korisnika treba biti u formatu GG-IN-BBB pri cemu su:
	GG - posljednje dvije cifre trenutne godine (npr.za 2025 -> 25), preuzeti vrijednost iz sistema
	IN - inicijali ucesnika, velika slova(prvo slovo imena i prezimena)
	BBB ? trocifreni redni broj ucesnika kreiran na osnovu _id-a (npr. 001, 023, 105)

	validnom sifrom treba smatrati i onu koja umjesto znaka crtica
	'-' ima znak razmak npr: 25 DM 003 ili 25 DM-003
	*/
	cout << GenerisiSifru("Denis Music", 3) << endl;//treba vratiti 25-DM-003
	cout << GenerisiSifru("Jasmin Azemovic", 14) << endl;//treba vratiti 25-JA-014
	cout << GenerisiSifru("Goran skondric", 156) << endl;//treba vratiti 25-GS-156
	cout << GenerisiSifru("emina junuz", 798) << endl;//treba vratiti 25-EJ-798
	//Za validaciju sifre koristiti funkciju ValidirajSifru koja treba, koristeci regex, osigurati postivanje osnovnih pravila
	//vezanih za format koja su definisana u prethodnom dijelu zadatka.Pored navedenih,
	if (ValidirajSifru("25-DM-003"))
		cout << "SIFRA VALIDNA" << endl;
	if (ValidirajSifru("25-JA-014") && ValidirajSifru("25-JA 014"))
		cout << "SIFRA VALIDNA" << endl;
	if (!ValidirajSifru("25-GS-15") || !ValidirajSifru("25-Gs-135") || !ValidirajSifru("25-GS-153G"))
		cout << "SIFRA NIJE VALIDNA" << endl;

	int kolekcijaTestSize = 9;
	KolekcijaG1<int, string, 10> kolekcija1;
	for (int i = 0; i < kolekcijaTestSize; i++)
		kolekcija1.AddElement(i, "Vrijednost -> " + to_string(i));
	cout << kolekcija1 << crt;
	/* metoda InsertAt treba da doda vrijednosti drugog i treceg
   parametra na lokaciju koja je definisana prvim parametrom. Povratna
   vrijednost metode
	je objekat (pozivaoc metode, u konkretnom slucaju objekat
   kolekcija1) u okviru koga su, na definisanu lokaciju, dodati
   proslijedjeni parametri.
	Nakon izvrsenja metode InsertAt, oba objekta, parovi1 i parovi2,
   bi trebali posjedovati sljedeci sadrzaj:
	0 Vrijednost -> 0
	10 Vrijednost -> 10
	1 Vrijednost -> 1
	2 Vrijednost -> 2
	* ....
	*/
	KolekcijaG1<int, string, 10> kolekcija2 = kolekcija1.InsertAt(1, 10, "Vrijednost -> 10");
	cout << kolekcija2 << crt;
	/*Metoda RemoveRange kao prvi parametar prihvata pocetnu lokaciju
   a kao drugi parametar broj elemenata koje, od pocetne lokacije uklanja
   iz kolekcije koja je pozvala
	tu metodu. U slucaju da zahtijevani broj elemenata ne postoji u
   kolekciji metoda treba baciti izuzetak.
	Na kraju, metoda treba da vrati pokazivac na novi objekat tipa
   Kolekcija koji sadrzi samo uklonjene elemente*/
	KolekcijaG1<int, string, 10>* kolekcija3 =
		kolekcija1.RemoveRange(1, 3);//uklanja 3 elementa pocevsi od lokacije

	cout << "Uklonjeni:\n" << *kolekcija3;
	cout << "Preostali:\n" << kolekcija1;
	try {
		kolekcija3->RemoveRange(2, 3); //pokusavaju se ukloniti nepostojeæi elementi
	}
	catch (exception& e) {
		cout << "Exception: " << e.what() << crt;
	}
	delete kolekcija3;
	kolekcija1 = kolekcija2;
	cout << kolekcija1 << crt;
	Termin termin1(19, 02, 30), termin2(10, 30, 40), termin3(14, 15, 20), termin4(16, 45, 20);

	Predavanje oboljenja_srca(termin1, "Oboljenja srca", KARDIOLOGIJA);
	Predavanje uv_zracenja(termin2, "Uloga UV zracenja u koznim oboljenjima", DERMATOLOGIJA);
	Predavanje anemije(termin3, "Anemije u svakodnevnoj praksi", OPSTA_MEDICINA);

	Ucesnik emina("Emina Junuz"), goran("Goran Skondric"), azra("Azra Maric"), tajib("Tajib Hero");
	//metoda PrijaviSe dodaje prijavu na predavanje ucesniku, ukoliko je prijava uspjesna, vraca true, a usuprotnom false.
	//onemoguciti dupliranje prijava na isto predavanje emina.PrijaviSe(oboljenja_srca);
	emina.PrijaviSe(oboljenja_srca);
	goran.PrijaviSe(anemije);
	goran.PrijaviSe(uv_zracenja);
	tajib.PrijaviSe(uv_zracenja);
	//info metoda vraca sve detalje o dogadjaju u string formatu npr.: 19:02 : 30 Oboljenja srca KARDIOLOGIJA
	if (!emina.PrijaviSe(oboljenja_srca)) {
		cout << "Ucesnik " << emina.getImePrezime() << " vec prijavljen na predavanje " << oboljenja_srca.Info() << crt;
	}
	Tim timAlpha("Tim Alpha"), timBeta("Tim Beta");
	//metoda DodajUcesnika treba da doda ucesnika u tim, ukoliko ucesnik vec nije clan tima, u suprotnom treba baciti izuzetak.

	timAlpha.DodajUcesnika(emina); timAlpha.DodajUcesnika(goran);
	timBeta.DodajUcesnika(azra); timBeta.DodajUcesnika(tajib);
	try {
		timAlpha.DodajUcesnika(emina);//emina je vec clanica tima Alpha
	}
	catch (exception& e) {
		cout << "Exception: " << e.what() << "\n";
	}

	Konferencija savremena_medicina("Umjetna inteligencija u dijagnostici i lijecenju – novo lice medicine");
	savremena_medicina.DodajTimove(timAlpha, timBeta);
	//ispisuje naziv konferencije, nazive timova i podatke o svim clanovima tima
	cout << savremena_medicina;
	//metoda PrijaviDogadjaj treba omoguciti prijavu dogadjaja / predavanja ucesniku / clanu proslijedjenog tima.na osnovu poruka
	//koje se ispisuju u nastavku, implementirati metodu PrijaviDogadjaj tako da se prijave vrse samo na osnovu ispravnih podataka.
	if (savremena_medicina.PrijaviDogadjaj(timAlpha.getNaziv(), emina.getSifra(), uv_zracenja))
		cout << "Prijava uspjesna" << crt;
	if (!savremena_medicina.PrijaviDogadjaj("Tim Gamma", emina.getSifra(), anemije))
		cout << "Pokusaj prijave dogadjaja za nepostojeci tim" << crt;
	if (!savremena_medicina.PrijaviDogadjaj(timAlpha.getNaziv(), emina.getSifra(), uv_zracenja))
		cout << "Pokusaj dupliranja prijave predavanja" << crt;
	if (!savremena_medicina.PrijaviDogadjaj(timAlpha.getNaziv(), azra.getSifra(), uv_zracenja))
		cout << "Ucesnik nije clan proslijedjenog tima" << crt;
	if (!savremena_medicina.PrijaviDogadjaj(timAlpha.getNaziv(), "24-GX-002", anemije))
		cout << "Prijava sa nepostojecom sifrom nije uspjela." << crt;
	// metoda vraca sve ucesnike koji su se na odredjenoj konferenciji prijavili na minimalno proslijedjeni broj predavanja
	vector<Ucesnik*> vrijedniUcesnici = savremena_medicina(2);
	for (auto ucesnik : vrijedniUcesnici)
		cout << ucesnik->getImePrezime() << "\n";
	/*
	//Funkcija UcitajUcesnike ima zadatak ucitati podatke o ucesnicima i
 //  njihovim timovima iz fajla cije ime se proslijedjuje kao parametar
	//(fajl mozete pronaci zajedno sa ispitnim zadatkom). Svaka linija u
 //  fajlu treba biti u formatu "ime i prezime|naziv tima". Funkcija za
	//svaki red u fajlu:
	//- unutar vector-a, po nazivu, pronadje ranije dodati ili
 //  kreira novi tim,
	//- kreira novog ucesnika ukoliko vec nije dio tog tima,
	//- dodaje ucesnika u odgovarajuci tim (onemoguciti dupliciranje
 //  korisnika u istom timu).
	//Na kraju, svi timovi sa svojim clanovima se nalaze u
 //  proslijedjenom vektoru timovi.
	//Funkcija vraca true ako je ucitavanje podataka bilo ouspjesno, a
 //  false ako se desilo nesto neocekivano.
	//Primjer sadrzaja fajla:
	//Goran Skondric|Tim Alpha
	//Emina Junuz|Tim Alpha
	//Azra Maric|Tim Beta
	//Tajib Hero|Tim Beta
	//*/
	//vector<Tim> timoviIzFajla;
	//if (UcitajUcesnike("ucesnici.txt", timoviIzFajla))
	//	cout << "Ucitavanje podataka USPJESNO.\n";
	//else
	//	cout << "Ucitavanje podataka NEUSPJESNO.\n";
	//for (auto& tim : timoviIzFajla)
	//	cout << tim << crt;
	cin.get();
	return 0;
}