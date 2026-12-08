#define _CRT_SECURE_NO_WARNINGS
#include <fstream>
#include <iostream>
#include <string>

using namespace std;

class Burger {
	char* denumire;
	int nrCalorii;
	int pret;
	bool dePost;
	int nrIngrediente;
	string* ingrediente;
	const int id;
	static int contor;
public:
#pragma region Constructori

	Burger():id(contor++) {
		this->denumire = new char[strlen("Cheeseburger") + 1];
		strcpy(this->denumire, "Cheeseburger");
		this->dePost = true;
		this->nrCalorii = 300;
		this->nrIngrediente = 3;
		this->pret = 20;
		this->ingrediente = new string[this->nrIngrediente];
		this->ingrediente[0] = "chifle";
		this->ingrediente[1] = "vita";
		this->ingrediente[2] = "cheddar";
	}
	Burger(const char* denumire,int pret) :id(contor++) {
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
		this->dePost = true;
		this->nrCalorii = 300;
		this->nrIngrediente = 3;
		this->pret = pret;
		this->ingrediente = new string[this->nrIngrediente];
		this->ingrediente[0] = "chifle";
		this->ingrediente[1] = "vita";
		this->ingrediente[2] = "cheddar";
	}
	Burger(const Burger& b) :id(contor++) {
		this->denumire = new char[strlen(b.denumire) + 1];
		strcpy(this->denumire, b.denumire);
		this->dePost = b.dePost;
		this->nrCalorii = b.nrCalorii;
		this->nrIngrediente = b.nrIngrediente;
		this->pret = b.pret;
		this->ingrediente = new string[this->nrIngrediente];
		for (int i = 0;i < nrIngrediente;i++) {
			this->ingrediente[i] = b.ingrediente[i];
		}
	}
	Burger(const char* denumire, bool dePost,int nrCalorii,int nrIngrediente,int pret,const string* ingrediente) :id(contor++) {
		this->denumire = new char[strlen(denumire) + 1];
		strcpy(this->denumire, denumire);
		this->dePost = dePost;
		this->nrCalorii = nrCalorii;
		this->nrIngrediente = nrIngrediente;
		this->pret = pret;
		this->ingrediente = new string[this->nrIngrediente];
		for (int i = 0;i < nrIngrediente;i++) {
			this->ingrediente[i] = ingrediente[i];
		}
	}
	Burger& operator=(const Burger& B) {
		if (this != &B) {
			if (this->denumire != NULL)
				delete[]this->denumire;
			this->denumire = new char[strlen(B.denumire) + 1];
			strcpy(this->denumire, B.denumire);
			this->dePost = B.dePost;
			this->nrCalorii = B.nrCalorii;
			this->nrIngrediente = B.nrIngrediente;
			this->pret = B.pret;
			if (this->ingrediente != NULL)
				delete[]this->ingrediente;
			this->ingrediente = new string[this->nrIngrediente];
			for (int i = 0;i < nrIngrediente;i++) {
				this->ingrediente[i] = B.ingrediente[i];
			}
		}
		return *this;
	}

	~Burger() {
		if (this->denumire != NULL)
			delete[]this->denumire;
		if (this->ingrediente != NULL)
			delete[]this->ingrediente;
	}
#pragma endregion
	char* getDenumire() {
		return this->denumire;
	}
	int getNrCalorii() {
		return this->nrCalorii;
	}
	int getPret(){
		return this->pret;
	}
	bool getDePost() {
		return this->dePost;
	}
	int getNrIngrediente() {
		return this->nrIngrediente;
	}
	string* getIngrediente() {
		return this->ingrediente;
	}
	//seterii
	void setDenumire(char* nouaDenumire) {
		delete[]denumire;
		denumire = nullptr;
		if (nouaDenumire != nullptr) {
			denumire = new char[strlen(nouaDenumire) + 1];
				strcpy(denumire, nouaDenumire);
		}
	}
	void setNrCalorii(int nouNrCalorii) {
		if (nrCalorii >= 0)
			nrCalorii = nouNrCalorii;
	}
	void setDePost(bool post) {
		dePost = post;
	}
#pragma region operatori
	friend ostream& operator<<(ostream& o, const Burger& b) {
		o << "Denumire: " << b.denumire << endl;
		o << "De Post: " << b.dePost ? "Da" : "Nu";
		o << endl;
		o << "Nr Calorii: " << b.nrCalorii << endl;
			return o;
	}
	friend istream& operator>>(istream& i, Burger& b) {
		cout << "Pret: ";
		i >> b.pret;
		cout << "Denumire: ";
		char* buffer = new char[100];
		i.ignore();
		i.getline(buffer, 100);
		//i >> buffer;
		if (b.denumire != NULL)
			delete[]b.denumire;
		b.denumire = new char[strlen(buffer)+1];
		strcpy(b.denumire, buffer);
		delete[]buffer;
		return i;
	}
	friend ifstream& operator>>(ifstream& ifs, Burger& b) {
		int a;
		ifs >> a;
		char v[20];//se citeste texul din fisier
		ifs >> v;//intr un buffer temporar
		if (b.denumire != NULL)
			delete[]b.denumire;
		b.denumire = new char[strlen(v) + 1];
		strcpy(b.denumire, v);
		ifs >> b.nrCalorii;
		ifs >> b.dePost;
		ifs >> b.nrIngrediente;
		ifs >> b.pret;
		if (b.ingrediente != NULL)
			delete[]b.ingrediente;
		b.ingrediente = new string[b.nrIngrediente];
		for (int i = 0;i < b.nrIngrediente;i++) {
			char a[20];//buffer temporar , un vector static de caractere care retine 19 litere plus /0 de la final
			ifs >> a;//citeste uramtorul ingredient si il stocheaza temporar in a
			b.ingrediente[i] = a;//copiaza continutul din a in fiecare elem din string
		}
		return ifs;
	}
	friend ofstream& operator<<(ofstream& ofs, const Burger& b) {
		ofs << "Denumire: " << b.denumire << endl;
		ofs << "Nr Calorii: " << b.nrCalorii << endl;
		ofs << "De Post: " << b.dePost ? "Da" : "Nu" ;
		ofs << endl;
			ofs << "Pret: " << b.pret << endl;
			ofs << "Ingrediente: ";
			for (int i = 0;i < b.nrIngrediente;i++)
				ofs << b.ingrediente[i] << " ";
			ofs << endl;
			return ofs;
	}
	void scriereInFisierBinar(fstream& f) {
		int a = strlen(this->denumire);
		f.write((char*)&a, sizeof(a));//de ce (char*)&a spune 
		//'trateaza aceasta adresa ca pe un sir de octeti (char*) , nu ca pe un pointer la int'
		for (int i = 0;i < a;i++) {//parcurge denumire de la indexul 0 pana la a-1 , fara '\0'
			f.write((char*)&(this->denumire[i]), sizeof(char));
			//Ia caracterul din denumire de pe pozitia i (this->denumire[i])
			//ii ia adresa (&) il converteste la pointer la octet (char*) 
			// si scrie exact 1 octet (sizeof(char)),in fisier
		}
		f.write((char*)&(this->pret), sizeof(this->pret));
		f.write((char*)&(this->nrCalorii), sizeof(this->nrCalorii));
		f.write((char*)&(this->dePost), sizeof(this->dePost));
		f.write((char*)&(this->nrIngrediente), sizeof(this->nrIngrediente));
		for (int i = 0;i < this->nrIngrediente;i++) {
			const char* aux = this->ingrediente[i].c_str();//transforma obiectul string
			//ingrediente de pe pozitia i intr un sir de caracter clasic char * ca sa ii poti afla
			//lungimea si caracterele
			int b = strlen(aux);//calc cate caractere are ingredientul curent
			f.write((char*)&b, sizeof(b));//scrie in fisier lungimea b a ingredientului , ca la citire 
			//sa se stie cate caractere urmeaza 
			for (int j = 0;j < b;j++)
				f.write((char*)&aux[j], sizeof(char));//scrie in fisier unul cate unul (sizeof(char))
			//cele b caractere ale ingredientului curent

		}
	}
	void citireInFisierBinar(fstream& file) {
		int a = 0;
		file.read((char*)&a, sizeof(a));
		if(this->denumire!= NULL) 
		{
			delete[]this->denumire;
		}
		this->denumire = new char[a + 1];//aloca a + 1 caractere , + 1 pt '\0'
		for (int i = 0;i < a;i++)
		{
			file.read((char*)&this->denumire[i], sizeof(char));
			//citeste octect cu octet cele a caractere in this->denumire[i]
		}
		this->denumire[a] = '\0';
		//adauga manual terminatorul

		//citesc atributele de dimensiune fixa
		file.read((char*)&this->pret, sizeof(this->pret));
		file.read((char*)&this->nrCalorii, sizeof(this->nrCalorii));
		file.read((char*)&this->dePost, sizeof(this->dePost));
		file.read((char*)&this->nrIngrediente, sizeof(this->nrIngrediente));
		//curata vectorul de ingrediente
		if (this->ingrediente != NULL) {
			delete[]this->ingrediente;
		}

		this->ingrediente = new string[this->nrIngrediente];//aloc dinamic stringul ingrediente 
		for (int i = 0;i < this->nrIngrediente;i++) {
			int b = 0;//reseteaza b la 0 dupa fiecare ingredient
			file.read((char*)&b, sizeof(b));//citeste lungimea b a ingredientului curent
			char* aux = new char[b + 1];
			for (int j = 0;j < b;j++) {
				file.read((char*)&aux[j], sizeof(aux[j]));
			}
			aux[b] = '\0';
			this->ingrediente[i] = aux;
		}

	}
#pragma endregion
};
int Burger::contor = 1;

class BurgerVegan : public Burger {
	bool vegan;
public:
	BurgerVegan() : Burger("Burger Vegan",25) {
		this->vegan = true;
	}
	BurgerVegan(bool vegan,const char* denumire, bool dePost, int nrCalorii, int nrIngrediente, int pret, const string* ingrediente) 
		: Burger(denumire,dePost,nrCalorii,nrIngrediente,pret,ingrediente) {
		this->vegan = vegan;
	}
	BurgerVegan(const BurgerVegan& bv)
		:Burger(bv) {
		this->vegan = bv.vegan;
	}
	//operator= de la vegan la vegan
	BurgerVegan& operator=(const BurgerVegan& bv) {
		if (this != &bv) {
			Burger::operator=(bv);//apelez direct operatorul din clasa parinte
			//pt a copia atributele mostenite
			this->vegan = bv.vegan;
		}
		return *this;
	}
	//operator= de la vegan la burger
	BurgerVegan& operator=(const Burger& b) {
		if (this != &b) {
			Burger::operator=(b);
			this->vegan = false;//obiectul b din clasa parinte NU contine atributul vegan
		}//asa ca nu are de unde sa copieze pt atributul vegan , asa ca o initializez eu cu o valoare 
		return *this;
	}
	friend ostream& operator<<(ostream& o, const BurgerVegan& bv) {
		o << (const Burger&)bv
			<< "E Vegan:" << (bv.vegan ? "Da" : "Nu")<<endl;
		return o;
	}
	friend istream& operator>>(istream& i, BurgerVegan& bv) {
		i >> (Burger&)bv;
		cout << "E vegan? (1=Da/0=Nu): ";
		i >> bv.vegan;
		return i;
	}
	~BurgerVegan() {}
};
void scrieBurgerInFisierBinar(const char* fileName, Burger b) {
	fstream file(fileName, ios::binary | ios::out);
	b.scriereInFisierBinar(file);
	file.close();
}


void main() {
	Burger b;
	Burger b1("CheeseBurger", 45);
	fstream file("fisier.txt", ios::binary | ios::out);
	b1.scriereInFisierBinar(file);
	scrieBurgerInFisierBinar("fisier.txt",b1);
	file.close();
	fstream file1("fisier.txt", ios::binary | ios::in);
	b.citireInFisierBinar(file);
	cout << b;
}