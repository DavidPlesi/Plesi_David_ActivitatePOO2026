#define _CRT_SECURE_NO_WARNINGS

#include <iostream>

using namespace std;

class Centrala {
	char* producator;
	int putere;//in kW
	float orePornita;//in ore
	bool on;

public:
	Centrala() {
		this->producator = new char[strlen("Tefal") + 1];
		strcpy(producator, "Tefal");
		this->putere = 6;
		this->orePornita = 1;
		this->on = true;
	}
	Centrala(const char* producator) {
		this->producator = new char[strlen(producator) + 1];
		strcpy(this->producator, producator);
		this->putere = 6;
		this->orePornita = 1;
		this->on = true;
	}
	Centrala(const Centrala& c) {
		this->producator = new char[strlen(c.producator) + 1];
		strcpy(this->producator, c.producator);
		this->putere = c.putere;
		this->orePornita = c.orePornita;
		this->on = c.on;
	}

	~Centrala();//declarare destructor

	//operatori
	friend istream& operator>>(istream& i, Centrala& c) {
		cout << "Putere in kW: ";
		i >> c.putere;
		cout << "Ore pornita: ";
		i >> c.orePornita;
		return i;
	}
	friend ostream& operator<<(ostream& o, const Centrala& c) {
		o << c.putere * c.orePornita;
		return o;
	}
	float operator()() {
		return putere * orePornita;
	}
	//operator de cast/conversie
	explicit operator float() {
		return putere * orePornita;
	}
	explicit operator bool() {
		return putere > 5;
	}
	explicit operator int() {
		return (int)(putere * orePornita);
	}
	/*bool operator!() {
		return !this->on;
	}*/
	bool operator!() {
		return this->putere == 0;
	}
	/*bool operator!() {
		return this->producator == nullptr || strlen(producator) == 0;
	}*/
};

Centrala::~Centrala() {//implementare destructor
	delete[]this->producator;
}
void main() {
	Centrala c;
	
	cin >> c;
	Centrala* pCentrala = new Centrala("Bosch");
	// 1. Pointer la un singur obiect (foloseste constructorul cu parametru char*)
	cout << "Consum pCentrala: " << *pCentrala << " kWh" << endl;
	Centrala* vCentrale = new Centrala[2];
	// 2. Vector dinamic de 2 obiecte (apeleaza constructorul fara parametri)
	cout << "Consum a doua centrala din vector: " << vCentrale[1] << " kWh" << endl;
	Centrala** vpCentrale = new Centrala * [2];
	vpCentrale[0] = new Centrala("Viessman");
	vpCentrale[1] = new Centrala ("Ariston");
	for (int i = 0;i < 2;i++) {
		cout << "Consum vpCentrale " << i << " " << *vpCentrale[i] << endl;
	}


	delete pCentrala;
	delete[] vCentrale;
	for (int i = 0;i < 2;i++) {
		delete vpCentrale[i];
	}
	delete[] vpCentrale;
	/*cout << "Centrala consuma: " << c() << "kWh";
	cout << "Centrala consuma: " << c << "kWh";*/
	cout << "Centrala consuma: " << (float)c << "kWh" << endl;
	if ((bool)c == 1)
		cout << "Puterea este mai mare de 5 kWh" << endl;
	cout << (int)c << endl;
	if (!c) 
		cout << "Puterea este 0";
	else
		cout << "Puterea nu este 0";
	
}