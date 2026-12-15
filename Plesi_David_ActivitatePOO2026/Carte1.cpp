#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>

using namespace std;


class Carte {
	static int nrCarti;
	int nrPagini;
	float pret;
	char* titlu;
public:
	Carte() {
		nrCarti++;
		this->nrPagini = 200;
		this->pret = 35;
		this->titlu = new char[strlen("Titlu") + 1];
		strcpy(this->titlu, "Titlu");
	}

	Carte(int nrPagini,float pret,const char* titlu) {
		nrCarti++;
		if (nrPagini > 0)
			this->nrPagini = nrPagini;
		else
			this->nrPagini = 200;
		if (pret > 0)
			this->pret = pret;
		else
			this->pret = 35;
		if (titlu != NULL && strlen(titlu) > 0) {
			this->titlu = new char[strlen(titlu) + 1];
			strcpy(this->titlu, titlu);
		}
		else
		{
			this->titlu = new char[strlen("Titlu") + 1];
		strcpy(this->titlu, "Titlu");
		}
	}
	Carte(const Carte& c) {
		nrCarti++;
		this->nrPagini = c.nrPagini;
		this->pret = c.pret;
		this->titlu = new char[strlen(c.titlu) + 1];
		strcpy(this->titlu, c.titlu);
	}
	Carte& operator=(const Carte& c) {
		if (this != &c) {
			nrCarti++;
			this->nrPagini = c.nrPagini;
			this->pret = c.pret;
			if (this->titlu != NULL)
				delete[]this->titlu;
			this->titlu = new char[strlen(c.titlu) + 1];
			strcpy(this->titlu, c.titlu);
		}
		return *this;
	}
	~Carte() {
		if (this->titlu != NULL)
			delete[]this->titlu;
	}
	Carte operator+(const Carte& c) {
		Carte rezultat = *this;
		rezultat.nrPagini=this->nrPagini + c.nrPagini;
		return rezultat;
	}
	bool operator==(const Carte& c) const{
		if (this->nrPagini != c.nrPagini)
			return false;
		if (this->pret != c.pret)
			return false;
		if (strcmp(this->titlu, c.titlu) != 0)
			return false;
		return true;
	}
	friend ostream& operator<<(ostream& os, const Carte& c) {
		os << c.nrPagini <<" " << c.pret <<" "<< c.titlu << endl;
		return os;
	}
	friend ofstream& operator<<(ofstream& of, const Carte& c) {
		of << c.nrPagini << " " << c.pret << " " << c.titlu << endl;
		return of;
	}
	friend ifstream& operator>>(ifstream& ifs, Carte& c) {
		char buffer[100];
		ifs >> c.nrPagini >> c.pret >> buffer;
		if (c.titlu != NULL)
			delete[]c.titlu;
		c.titlu = new char[strlen(buffer) + 1];
		strcpy(c.titlu, buffer);
		return ifs;
	}

	void scriereInFisBin(fstream& f) {
		f.write((char*)&(this->nrPagini), sizeof(this->nrPagini));
		f.write((char*)&(this->pret), sizeof(this->pret));
		int len = strlen(this->titlu);
		f.write((char*)&len, sizeof(len));
		for (int i = 0;i < len;i++)
			f.write((char*)&(this->titlu[i]), sizeof(char));
	}

	void citireDinFisBin(fstream& f) {
		f.read((char*)&(this->nrPagini), sizeof(this->nrPagini));
		f.read((char*)&(this->pret), sizeof(this->pret));
		int len = 0;
		f.read((char*)&len, sizeof(len));
		if (this->titlu != NULL)
			delete[]this->titlu;
		this->titlu = new char[len + 1];
		for (int i = 0;i < len;i++)
			f.read((char*)&(this->titlu[i]), sizeof(char));
		this->titlu[len] = '\0';
	}

};

class CarteElectronica :public  Carte
{
	int marimeMb;
public:
	CarteElectronica() :Carte() {
		this->marimeMb=10;
	}
	CarteElectronica(int marimeMb,int nrPagini,float pret,char* titlu) :Carte(nrPagini,pret,titlu) {
		this->marimeMb = marimeMb;
	}
	CarteElectronica(const CarteElectronica& ce) :Carte(ce) {
		this->marimeMb = ce.marimeMb;
	}
	CarteElectronica& operator=(const CarteElectronica& ce) {
		if (this != &ce) {
			Carte::operator=(ce);
			this->marimeMb = ce.marimeMb;
		}
		return *this;
	}
	friend ostream& operator<<(ostream& os, const CarteElectronica& ce) {
		os << (const Carte&)ce << "Marime MegaBytes: " << ce.marimeMb << endl;
		return os;
	}
};
int Carte::nrCarti = 0;

void main() {
	Carte c1(200, 100, "TinTin");
	Carte c2(150, 100, "TinTin");
	//c2 = c1;
	cout << c1 + c2 << endl;
	cout << (c2 == c1) << endl;
	CarteElectronica ce;
	cout << ce << endl;
	ofstream fout("carte.txt");
	if (fout.is_open()) {
		Carte c3(256, 45, "DonQuijote");
		fout << c3 << endl;
		fout.close();
	}
	ifstream fin("carte.txt");
	if (fin.is_open()) {
		Carte c4;
		fin >> c4;
		fin.close();
		cout << "Citit din fisier: " << c4 << endl;
	}
	fstream fbout("carte.bin",ios::out|ios::binary);
	if (fbout.is_open()) {
		c1.scriereInFisBin(fbout);
		fbout.close();
	}

	fstream fbin("carte.bin", ios::in | ios::binary);
	if (fbin.is_open()) {
		Carte cCitita;
		cCitita.citireDinFisBin(fbin);
		fbin.close();
		cout << cCitita;
	}
}