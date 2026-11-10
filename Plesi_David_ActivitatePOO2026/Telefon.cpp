#define _CRT_SECURE_NO_WARNINGS

#include <iostream>

using namespace std;

class Telefon {
	char* producator;
	char* model;
	char* furnizorDeTelefonie;
	int capacitateBaterieInmAh;
	bool portTipC;
public:
	Telefon() {
		this->producator = new char[strlen("Samsung") + 1];
		strcpy(this->producator, "Samsung");
		this->model = new char[strlen("S23+") + 1];
		strcpy(this->model, "S23+");
		this->furnizorDeTelefonie = new char[strlen("Orange") + 1];
		strcpy(this->furnizorDeTelefonie, "Orange");
		this->capacitateBaterieInmAh = 4700;
		this->portTipC = true;
	}
	Telefon(char* producator, char* model, char* furnizorDeTelefonie) {
		this->producator = new char[strlen(producator) + 1];
		strcpy(this->producator, producator);
		this->model = new char[strlen(model) + 1];
		strcpy(this->model, model);
		this->furnizorDeTelefonie = new char[strlen(furnizorDeTelefonie) + 1];
		strcpy(this->furnizorDeTelefonie, furnizorDeTelefonie);
		this->capacitateBaterieInmAh = capacitateBaterieInmAh;
		this->portTipC = portTipC;
	}
	Telefon(const Telefon& t) {
		this->producator = new char[strlen(t.producator) + 1];
		strcpy(this->producator, t.producator);
		this->model = new char[strlen(t.model) + 1];
		strcpy(this->model, t.model);
		this->furnizorDeTelefonie = new char[strlen(t.furnizorDeTelefonie) + 1];
		strcpy(this->furnizorDeTelefonie, t.furnizorDeTelefonie);
		this->capacitateBaterieInmAh = t.capacitateBaterieInmAh;
		this->portTipC = t.portTipC;
	}
	~Telefon();
	//getterii
	Telefon& operator=(const Telefon& t1) {
		if (this != &t1) {
			if (this->producator != NULL) {
				delete[]this->producator;
			}
			this->producator = new char[strlen(t1.producator) + 1];
			strcpy(this->producator, t1.producator);
		}

		if (this->model != NULL) {
			delete[]this->model;
		}
		this->model = new char[strlen(t1.model) + 1];
		strcpy(this->model, t1.model);

		if (this->furnizorDeTelefonie != NULL) {
			delete[]this->furnizorDeTelefonie;
		}
		this->furnizorDeTelefonie = new char[strlen(t1.furnizorDeTelefonie) + 1];
		strcpy(this->furnizorDeTelefonie, t1.furnizorDeTelefonie);
		this->portTipC = t1.portTipC;
		this->capacitateBaterieInmAh = t1.capacitateBaterieInmAh;

		return *this;
	}
	

	
};
Telefon::~Telefon(){
	delete[]this->producator;
	delete[]this->furnizorDeTelefonie;
	delete[]this->model;
}
void main() {

}