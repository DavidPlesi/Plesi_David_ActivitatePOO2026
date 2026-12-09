#define _CRT_SECURE_NO_WARNINGS
#include <iostream>

class Animal {
	float greutate;
	int varsta;
	char* specie;
	bool domesticit;
public: 
	Animal() {
		this->specie = new char[strlen("Necunoscut") + 1];
		strcpy(specie, "Necunoscut");
		this->varsta = 5;
		this->greutate = 20;
		this->domesticit = false;
	}
	Animal(char* specie,bool domesticit) {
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
};

void main() {
	Animal a;
	//constructir fara parametrii
	Pisica p;
	Pisica p1(9, "Felina", 2, 3, true);
	Ingrijitor i;

}