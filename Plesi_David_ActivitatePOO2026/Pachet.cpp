#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>

using namespace std;
class PachetTuristic {
	int nrZile;
	float pretPeZi;
	string* excursii;
	int nrExcursii;
	static int nrPachete;
public:
	PachetTuristic() {
		this->nrZile = 2;
		this->pretPeZi = 30;
		this->nrExcursii = 2;
		this->excursii = new string[2];
		this->excursii[0] = "Excursia 1";
		this->excursii[1] = "Excursia 2";
	}
	PachetTuristic(int nrZile, float pretPeZi, int nrExcursii, string* excursii) {
		this->nrZile = nrZile;
		this->pretPeZi = pretPeZi;
		this->nrExcursii = nrExcursii;
		this->excursii = new string[nrExcursii];
		for (int i = 0;i < nrExcursii;i++)
			this->excursii[i] = excursii[i];
	}
	PachetTuristic(const PachetTuristic& p) {
		this->nrZile = p.nrZile;
		this->pretPeZi = p.pretPeZi;
		this->nrExcursii = p.nrExcursii;
		this->excursii = new string[nrExcursii];
		for (int i = 0;i < nrExcursii;i++)
			this->excursii[i] = p.excursii[i];
	}
	PachetTuristic operator=(const PachetTuristic& p) {
		if (this != &p) {
			this->nrZile = p.nrZile;
			this->pretPeZi = p.pretPeZi;
			this->nrExcursii = p.nrExcursii;
			if (this->excursii != NULL)
				delete[]this->excursii;
			this->excursii = new string[nrExcursii];
			for (int i = 0;i < nrExcursii;i++)
				this->excursii[i] = p.excursii[i];
		}
		return *this;
	}
	~PachetTuristic() {
		if (this->excursii != NULL)
			delete[]this->excursii;
	}
	PachetTuristic& operator--(int nrZile) {
		if (this->nrZile > 1)
			this->nrZile--;
		return *this;
	}
	PachetTuristic operator*(float factor) {
		PachetTuristic rez = *this;
		rez.pretPeZi = rez.pretPeZi * factor;
		return rez;
	}
	bool operator>=(const PachetTuristic& p) {
		if (this->nrZile * this->pretPeZi >= p.nrZile * p.pretPeZi)
			return true;
		else
			false;
	}
	bool operator!() {
		return (this->nrExcursii == 0) || (this->excursii == NULL);
	}
	string& operator[](int index) {
		if (index > 0 && index < this->nrExcursii)
			return this->excursii[index];
		else

			return this->excursii[0];
	}
	friend ostream& operator<<(ostream& os, const PachetTuristic& p) {
		os << p.nrZile << p.pretPeZi << p.nrExcursii;
		for (int i = 0;i < p.nrExcursii;i++) {
			os << p.excursii[i];
		}
		return os;
	}
	friend ofstream& operator<<(ofstream& ofs, const PachetTuristic& p) {
		ofs << p.nrZile << p.pretPeZi << p.nrExcursii;
		for (int i = 0;i < p.nrExcursii;i++) {
			ofs << p.excursii[i];
		}
		return ofs;
	}
	friend ifstream& operator>>(ifstream& ifs, PachetTuristic& p) {
		int a[100];
		ifs >> a[100];
		ifs >> p.nrZile >> p.pretPeZi >> p.nrExcursii;
		if (p.excursii != NULL)
			delete[]p.excursii;
		p.excursii = new string[p.nrExcursii];
		for (int i = 0;i < p.nrExcursii;i++) {
			ifs >> p.excursii[i];
		}
		return ifs;
	}
};

class PachetAllInclusive :public PachetTuristic {
	string regimMasa;
public:
	PachetAllInclusive() :PachetTuristic() {
		this->regimMasa = "All inclusive";
	}
	PachetAllInclusive(string regimMasa, int nrZile, float pretPeZi, int nrExcursii, string* excursii) :
		PachetTuristic(nrZile, pretPeZi, nrExcursii, excursii) {
		this->regimMasa = regimMasa;
	}
	PachetAllInclusive(const PachetAllInclusive& pa) :PachetTuristic(pa) {
		this->regimMasa = pa.regimMasa;
	}
	PachetAllInclusive operator=(const PachetAllInclusive& pa) {
		PachetTuristic::operator=(pa);
		if (this != &pa) {
			this->regimMasa = pa.regimMasa;
		}
		return *this;
	}
	friend ostream& operator<<(ostream& os, const PachetAllInclusive& pa) {
		os << pa.regimMasa;
		return os;
	}
};
int PachetTuristic::nrPachete;
void main() {
	PachetTuristic p1;
	PachetTuristic p2;
	PachetTuristic p3(p1);
	p2 = p1;
	cout << (p1--);
	cout << p2 * 2;
	cout << (p1 >= p2);
	cout << !p1;
	cout << p1[1];

	PachetAllInclusive pa3;
	PachetAllInclusive pa2(pa3);
	PachetAllInclusive pa1;
	pa1 = pa2;
	cout << pa1;
	ifstream fin("PachetTuristic.txt");
	if (fin.is_open()) {
		fin >> p1;
		fin.close();
		cout << p1;
	}

	ofstream fout("PachetTuristic.txt");
	if (fout.is_open()) {
		fout << p1;
		fout.close();
	}
}