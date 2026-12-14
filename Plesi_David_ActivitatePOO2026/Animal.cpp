#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>

using namespace std;

class Animal {
	float greutate;
	int varsta;
	char* specie;
	bool domesticit;
public: 
	Animal() {
		this->specie = new char[strlen("Necunoscuta") + 1];
		strcpy(specie, "Necunoscuta");
		this->varsta = 5;
		this->greutate = 20;
		this->domesticit = false;
	}
	Animal(const char* specie,bool domesticit) {
		this->specie = new char[strlen(specie) + 1];
		strcpy(this->specie, specie);
		this->varsta = 5;
		this->greutate = 20;
		this->domesticit = domesticit;
	}
	Animal(const char* specie,int varsta,float greutate, bool domesticit) {
		this->specie = new char[strlen(specie) + 1];
		strcpy(this->specie, specie);
		this->varsta = varsta;
		this->greutate = greutate;
		this->domesticit = domesticit;
	}
	Animal(const Animal& a) {
		this->specie = new char[strlen(a.specie) + 1];
		strcpy(this->specie, a.specie);
		this->varsta = a.varsta;
		this->greutate = a.greutate;
		this->domesticit = a.domesticit;
	}
	Animal& operator=(const Animal& a) {
		if (this != &a) {
			if (specie != NULL)
				delete[]this->specie;
			this->specie = new char[strlen(a.specie) + 1];
			strcpy(this->specie, a.specie);
			this->varsta = a.varsta;
			this->greutate = a.greutate;
			this->domesticit = a.domesticit;
		}
		return *this;
	}
	friend istream& operator>>(istream& is, Animal& a) {
		char buffer[100];//citesc temporar textul de la tastatura
		cout << "Specie: ";
		is >> buffer;//pune textul intr un tablou de fix 100 de caractere
		a.setSpecie(buffer);//aloca exact cat e nevoie , dinamic
		cout << "Varsta , greutate , domesticit (1/0): ";
			is >> a.varsta >> a.greutate >> a.domesticit;
		return is;
	}
	friend ostream& operator<<(ostream& os, const Animal& a) {
		os << "Specie / varsta / greutate / domesticit: "
			<< (a.specie ? a.specie:"Specie Necunoscuta") << " " << a.varsta << " " << a.greutate << " " << a.domesticit;
		return os;
	}
	friend ifstream& operator>>(ifstream& ifs, Animal& a) {
		char buffer[100];
		ifs >> buffer >> a.varsta >> a.greutate >> a.domesticit;
		a.setSpecie(buffer);
		return ifs;
	}
	friend ofstream& operator<<(ofstream& ofs, const Animal& a) {
		ofs << (a.specie ? a.specie : "Specie Necunoscuta") << endl;
		ofs << a.varsta << endl;
		ofs << a.greutate << endl;
		ofs << (a.domesticit ? "E domesticit" : "Nu e domesticit") << endl;
		return ofs;
	}


	void scrieInFisierBinar(fstream& file)const {
		int len = (this->specie != nullptr) ? strlen(this->specie) : 0;
		file.write((char*)&len, sizeof(len));
		if (len > 0) {
			file.write(this->specie, len);
		}
		file.write((char*)&this->varsta, sizeof(this->varsta));
		file.write((char*)&this->greutate, sizeof(this->greutate));
		file.write((char*)& this->domesticit, sizeof(this->domesticit));
	}


	void citireDinFisierBinar(fstream& file) {
		int len = 0;
		file.read((char*)&len, sizeof(len));
		if (this->specie != NULL)
			delete[]this->specie;
		if (len > 0) {
			this->specie = new char[len + 1];//spatiu pt len caractere + '\0'
			file.read(this->specie, len);//scrie pe indicii 0.. len-1
			this->specie[len] = '\0';//inchide sirul la indexul len
		}
		file.read((char*)&this->varsta, sizeof(this->varsta));
		file.read((char*)&this->greutate, sizeof(this->greutate));
		file.read((char*)&this->domesticit, sizeof(this->domesticit));
	}

	//getteri si setteri
	char* getSpecie() {
		return this->specie;
	}
	void setSpecie(const char* nouaSpecie) {
		delete[]this->specie;
		this->specie = nullptr;
		if (nouaSpecie != nullptr) {
			this->specie = new char[strlen(nouaSpecie) + 1];
			strcpy(specie, nouaSpecie);
		}
	}
	//destructor
	~Animal() {
		delete[]this->specie;
	}
};

class Ingrijitor {
	bool eFemeie;
public:
	friend class Pisica;
	Ingrijitor() {
		this->eFemeie = true;
	}
	Ingrijitor(bool eFemeie) {
		this->eFemeie = eFemeie;
	}
	Ingrijitor(const Ingrijitor& i) {
		this->eFemeie = i.eFemeie;
	}
	Ingrijitor operator=(const Ingrijitor& i) {
		this->eFemeie = i.eFemeie;
		return *this;
	}
	friend istream& operator>>(istream& is, Ingrijitor& ing) {
		cout << "Ingrijitorul e femeie (1/0): ";
		is >> ing.eFemeie;
		return is;
	}
	friend ostream& operator<<(ostream& os, const Ingrijitor& ing) {
		os << ing.eFemeie ? "Da" : "Nu";
		return os;
	}
	friend ifstream& operator>>(ifstream& ifs, Ingrijitor& ing) {
		ifs >> ing.eFemeie;
		return ifs;
	}
	friend ofstream& operator<<(ofstream& ofs, const Ingrijitor& ing) {
		ofs << ing.eFemeie ? "Da" : "Nu";
	}
};

class Pisica :public Animal {
	int nrVieti;
	Ingrijitor ingrijitor;//relatia HAS A: Pisica are un Ingrijitor
public:
	Pisica() :Animal(), ingrijitor() {
		setSpecie("Pisica");
		this->nrVieti = 9;
	}
	Pisica(int nrVieti,const char* specie, int varsta, float greutate, bool domesticit)
		:Animal(specie, varsta, greutate, domesticit) ,ingrijitor(){
		this->nrVieti = nrVieti;
	}
	Pisica(const Pisica& p) :Animal(p) ,ingrijitor(p.ingrijitor){
		this->nrVieti = p.nrVieti;
	}
	Pisica& operator=(const Pisica& p) {
		if (this != &p) {
			Animal::operator=(p);//apelez operatorul= din clasa parinte pt a copia atributele mostenite
			this->ingrijitor = p.ingrijitor;
			this->nrVieti = p.nrVieti;
		}
		return *this;
	}
	//operator>>
	friend istream& operator>>(istream& is, Pisica& p) {
		is >> (Animal&)p;//afiseaza obiectul p ca pe un animal si citeste partea mostenita
		cout << "Nr vieti , Ingrijitorul e femeie(1/0): ";
		is >> p.nrVieti >> p.ingrijitor;
		return is;
	}
	//operator<<
	friend ostream& operator<<(ostream& os, const Pisica& p) {
		os << (const Animal&)p;
		os << "Nr vieti , Ingrijitor femeie(1/0): " << p.ingrijitor;
		return os;
	}//citire in fis text
	friend ifstream& operator>>(ifstream& ifs, Pisica& p) {
		ifs >> (Animal&)p;
		ifs >> p.nrVieti >> p.ingrijitor;
		return ifs;
	}//scriere in fis text
	friend ofstream& operator<<(ofstream& ofs, const Pisica& p) {
		ofs << (Animal&)p;//afisez obiectul p ca pe un animal si imi afiseaza atributele din animal
		ofs << p.nrVieti << endl;
		ofs << p.ingrijitor << endl;
		return ofs;
	}

	void scriereInFisierBinar(fstream& file) {
		Animal::scrieInFisierBinar(file);
		file.write((char*)this->nrVieti, sizeof(this->nrVieti));
		file.write((char*)&ingrijitor.eFemeie, sizeof(ingrijitor.eFemeie));
	}

	void citireDinFisierBinar(fstream& file) {
		Animal::citireDinFisierBinar(file);
		file.read((char*)&this->nrVieti, sizeof(this->nrVieti));
		file.read((char*)&this->ingrijitor, sizeof(this->ingrijitor));
	}
};

void main() {
	Animal a("Felina", 5, 2, true);
	//constructor fara parametrii
	Pisica p;
	//constructor cu parametrii
	Pisica p1(9, "Felina", 2, 4.5f, true);
	//constructor de copiere
	Pisica p2(p1);
	//operator=
	p = p1;
	Ingrijitor i;
	fstream file("fisier.txt", ios::binary | ios::out);
	a.scrieInFisierBinar(file);
	file.close();

	fstream fis("fisier.txt", ios::binary | ios::in);
	a.citireDinFisierBinar(fis);
	fis.close();
	//cout << a;

	Animal aTextScriere("Caine", true);
	ofstream fout("text.txt");
	if (fout.is_open()) {
		fout << aTextScriere << endl;
		fout.close();
	}
	Animal aTextCitire;
	ifstream fin("text.txt");
	if (fin.is_open()) {
		fin >> aTextCitire;
		fin.close();
	}
	cout << aTextCitire;
}