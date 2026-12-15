#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
using namespace std;

class BaterieExterna {
	static int nrBaterii;
	int capacitateMah;
	float pret;
	char* brand;
public:
	BaterieExterna() {
		nrBaterii++;
		this->capacitateMah = 3000;
		this->pret = 100.0f;
		this->brand = new char[strlen("Samsung") + 1];
		strcpy(brand, "Samsung");
	}
	BaterieExterna(int capacitateMah,float pret,const char* brand) {
		nrBaterii++;
		if (capacitateMah > 0)
			this->capacitateMah = capacitateMah;
		else
			this->capacitateMah = 3000;
		if (pret > 0)
			this->pret = pret;
		else
			this->pret = 100.0f;
		if (brand != NULL && strlen(brand)>0) {
			this->brand = new char[strlen(brand) + 1];
			strcpy(this->brand, brand);
		}
		else
		{
			this->brand = new char[strlen("Samsung") + 1];
			strcpy(this->brand, "Samsung");
		}
	}
	BaterieExterna(const BaterieExterna& b) {
		nrBaterii++;
		this->capacitateMah = b.capacitateMah;
		this->pret = b.pret;
		this->brand = new char[strlen(b.brand) + 1];
		strcpy(this->brand, b.brand);
	}

	BaterieExterna& operator=(const BaterieExterna& b)
	{
		if (this != &b) {
			this->capacitateMah = b.capacitateMah;
			this->pret = b.pret;
			if (this->brand != NULL)
				delete[]this->brand;
			this->brand = new char[strlen(b.brand) + 1];
			strcpy(this->brand, b.brand);
		}
		return *this;
	}

	friend ostream& operator<<(ostream& os, const BaterieExterna& b) {
		os << "CapacitateMah: " << b.capacitateMah << "; Pret: " << b.pret << "; Brand: " << b.brand;
		return os;
	}

	BaterieExterna operator+=(const BaterieExterna& b) {
		this->capacitateMah += b.capacitateMah;
		return *this;
	}
	bool operator!=(const BaterieExterna& b) {
		if (this->capacitateMah != b.capacitateMah)
			return true;
		if (this->pret != b.pret)
			return true;
		if (strcmp(this->brand,b.brand)!=0)
			return true;
		return false;
	}

	friend ofstream& operator<<(ofstream& ofs, const BaterieExterna& b) {
		ofs << b.capacitateMah  <<" "<< b.pret<<" " << b.brand;
		return ofs;
	}
	friend ifstream& operator>>(ifstream& ifs, BaterieExterna& b) {
		char buffer[100];
		ifs >> b.capacitateMah >> b.pret >> buffer;
		if (b.brand != NULL)
			delete[]b.brand;
		b.brand = new char[strlen(buffer) + 1];
		strcpy(b.brand, buffer);
		return ifs;
	}
	//void scriereInFisBin(fstream& f) {
	//	f.write((char*)&(this->capacitateMah), sizeof(this->capacitateMah));
	//	f.write((char*)&(this->pret), sizeof(this->pret));
	//	int a = strlen(this->brand);
	//	f.write((char*)&a, sizeof(a));
	//	for (int i = 0;i < a;i++)
	//		f.write((char*)&(this->brand[i]), sizeof(char));
	//	
	//}
	void scriereInFisBin(fstream& f) {
		f.write((char*)&(this->capacitateMah), sizeof(this->capacitateMah));
		f.write((char*)&(this->pret), sizeof(this->pret));
		int a = strlen(this->brand);
		f.write((char*)&a, sizeof(a));
		for (int i = 0;i < a;i++)
			f.write((char*)&(this->brand[i]), sizeof(char));
	}

	/*void citireInFisBin(fstream& f) {
		f.read((char*)&(this->capacitateMah), sizeof(this->capacitateMah));
		f.read((char*)&(this->pret), sizeof(this->pret));
		int len = 0;
		f.read((char*)&len, sizeof(len));
		if (this->brand != NULL)
			delete[]this->brand;
		this->brand = new char[len + 1];
		for (int i = 0;i < len;i++) 
			f.read((char*)&(this->brand[i]), sizeof(char));
		this->brand[len] = '\0';
	}*/

	void citireDinFisBin(fstream& f) {
		f.read((char*)&(this->capacitateMah), sizeof(this->capacitateMah));
		f.read((char*)&(this->pret), sizeof(this->pret));
		int len = 0;
		f.read((char*)&len, sizeof(len));
		if (this->brand != NULL)
			delete[]this->brand;
		this->brand = new char[len + 1];
		for (int i = 0;i < len;i++)
			f.read((char*)&(this->brand[i]), sizeof(char));
		this->brand[len] = '\0';
	}
	~BaterieExterna() {
		if (this->brand != NULL)
			delete[]this->brand;
	}

	int getCapacitateMah() {
		return capacitateMah;
	}
	char* getBrand() {
		return brand;
	}
	
	void setCapacitateMah(int capacitateMah) {
		if (capacitateMah > 0)
			this->capacitateMah = capacitateMah;
	}
	void setBrand(const char* brand) {
		if (brand != NULL)
			delete[]this->brand;
		this->brand = new char[strlen(brand) + 1];
		strcpy(this->brand, brand);
	}
};
int BaterieExterna::nrBaterii = 0;
class BaterieFastCharge: public BaterieExterna {
	int putereMaxWati;
public:
	BaterieFastCharge() :BaterieExterna() {
		this->putereMaxWati = 70;
	}
	BaterieFastCharge(int putereMaxWati,int capacitateMah,float pret,char* brand) 
		:BaterieExterna(capacitateMah,pret,brand){
		if(this->putereMaxWati>0)
			this->putereMaxWati = putereMaxWati;
		else
			this->putereMaxWati = 70;
	}
	BaterieFastCharge(const BaterieFastCharge& bf) :BaterieExterna(bf){
		this->putereMaxWati = bf.putereMaxWati;
	}
	BaterieFastCharge operator=(const BaterieFastCharge& bf) {
		if (this != &bf) {
			BaterieExterna::operator=(bf);//apelez op= din clasa parinte pt a copia atributele
			this->putereMaxWati = bf.putereMaxWati;
		}
		return *this;
	}
	friend ostream& operator<<(ostream& os, const BaterieFastCharge& bf) {
		os << " PutereMaxWati: " << bf.putereMaxWati<<"; ";
		return os;
	}
};

void main() {
	BaterieExterna b1(3000, 100, "Hama");
	b1.setCapacitateMah(3500);
	b1.setBrand("Iphone");
	cout << b1.getCapacitateMah() << endl;
	cout << b1.getBrand() << endl;
	////constr de copiere
	//BaterieExterna b2(b1);
	////operator=
	//b2 = b1;
	//cout << b2 << endl;

	BaterieExterna b3(2000, 100, "Hama");
	b3 += b1;
	cout << b3.getCapacitateMah() << endl;
	cout << (b1 != b3) << endl;
	BaterieFastCharge bf1;
	BaterieFastCharge bf2(bf1);
	bf2 = bf1;
	cout << bf2 << endl;
	ofstream fout("baterii.txt");
	if (fout.is_open()) {
		fout << b1 <<endl;
		fout.close();
	}

	ifstream fin("baterii.txt");
	if (fin.is_open()) {
		BaterieExterna bCitita;
		fin >> bCitita;
		fin.close();
		cout << bCitita.getBrand() << endl;
	}

	fstream fbout("baterii.bin", ios::out | ios::binary);
	if (fbout.is_open())
	{
		BaterieExterna bScris;
		bScris.scriereInFisBin(fbout);
		fbout.close();
	}
	/*fstream fb("baterii.bin", ios::out | ios::binary);
	if (fb.is_open()) {
		b1.scriereInFisBin(fb);
		fb.close();
	}*/
	fstream fbinIn("baterii.bin", ios::in | ios::binary);
	if (fbinIn.is_open()) {
		BaterieExterna bCitit;
		bCitit.citireDinFisBin(fbinIn);
		fbinIn.close();
	}


	/*fstream fbIn("baterii.bin", ios::in | ios::binary);
	if (fbIn.is_open()) {
		BaterieExterna bBinCitit;
		bBinCitit.citireDinFisBin(fbIn);
		fbIn.close();
		cout << bBinCitit;
	}*/


}