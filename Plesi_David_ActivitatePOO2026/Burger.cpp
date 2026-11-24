#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
using namespace std;

class Burger {
	char* denumire;
	int nrCalorii;
	int pret;
	bool dePost;
	int nrIngrediente;
	string* ingrediente;
public:
	Burger() {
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
	Burger(const char* denumire,int pret) {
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
	Burger(const Burger& b) {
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
	Burger(const char* denumire, bool dePost,int nrCalorii,int nrIngrediente,int pret,const string* ingrediente) {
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
	~Burger();
	friend ostream& operator<<(ostream& o, const Burger& b) {
		o << b.denumire
			<< b.dePost
			<< b.nrCalorii;
			return o;
	}
	friend istream& operator>>(istream& i, Burger& b) {
		cout << "Pret Burger: ";
		i >> b.pret;
		return i;
	}
};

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
	BurgerVegan(const BurgerVegan& b)
		:Burger(b) {
		this->vegan = b.vegan;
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
	}
	~BurgerVegan() {}
};
void main() {

}