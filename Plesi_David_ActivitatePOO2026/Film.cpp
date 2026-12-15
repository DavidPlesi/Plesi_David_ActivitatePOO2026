#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>

using namespace std;

class Film {
	int durataMinute;
	float rating;
	string* titlu;
	int nrTitluri;
	static int nrFilme;
public:
	Film() {
		this->nrFilme=1;
		this->durataMinute = 100;
		this->rating = 7.5;
		this->nrTitluri = 2;
		this->titlu = new string[2];
		this->titlu[0] = "Titlu";
		this->titlu[1] = "Generic";
	}
	Film(int nrFilme,int durataMinute,float rating,int nrTitluri,string* titlu) {
		this->nrFilme = nrFilme;
		this->durataMinute = durataMinute;
			this->rating = rating;
			this->nrTitluri = nrTitluri;
		this->titlu = new string[nrTitluri];
		for (int i = 0;i < nrTitluri;i++)
			this->titlu[i] = titlu[i];
	}
	Film(const Film& f) {
		this->nrFilme = f.nrFilme;
		this->durataMinute = f.durataMinute;
		this->rating = f.rating;
		this->nrTitluri = f.nrTitluri;
		this->titlu = new string[nrTitluri];
		for (int i = 0;i < nrTitluri;i++)
			this->titlu[i] = f.titlu[i];
	}
	Film& operator=(const Film& f) {
		if (this != &f) {
			this->nrFilme = f.nrFilme;
			this->durataMinute = f.durataMinute;
			this->rating = f.rating;
			this->nrTitluri = f.nrTitluri;
			if (this->titlu != NULL)
				delete[]this->titlu;
			this->titlu = new string[nrTitluri];
			for (int i = 0;i < nrTitluri;i++)
				this->titlu[i] = f.titlu[i];
		}
		return *this;
	}

	~Film() {
		if (this->titlu != NULL)
			delete[]this->titlu;
	}
	Film operator-(int minScazute) {
		Film rez = *this;
		rez.durataMinute -= minScazute;
		return rez;
	}
	bool operator!=(const Film& f) {
		if (durataMinute != f.durataMinute || rating != f.rating || nrTitluri != f.nrTitluri)
			return true;
		for (int i = 0;i < nrTitluri;i++)
			if (titlu[i] != f.titlu[i])
				return true;
		return false;
	}
	string& operator[](int index) {
		if (index >= 0 && index < nrTitluri)
			return this->titlu[index];
	}
	friend ostream& operator<<(ostream& os, const Film& f) {
		os << f.durataMinute << " "  << f.rating << " ";
		os << f.nrTitluri<<endl;
		for (int i = 0;i < f.nrTitluri;i++)
			os << f.titlu[i] << " ";
		return os;
	}
	friend ofstream& operator<<(ofstream& os, const Film& f) {
		os << f.durataMinute<<" " << f.rating<< " ";
		os << f.nrTitluri<<endl;
		for (int i = 0;i < f.nrTitluri;i++)
			os << f.titlu[i] << " ";
		return os;
	}
	friend ifstream& operator>>(ifstream& ifs, Film& f) {
		ifs >> f.durataMinute >> f.rating >> f.nrTitluri;
		if (f.titlu != NULL)
			delete[]f.titlu;
		f.titlu = new string[f.nrTitluri];
		for (int i = 0;i < f.nrTitluri;i++)
		{
			char a[20];
			ifs >> a;
			f.titlu[i] = a;

		}
		return ifs;
	}
	void scriereInFisBin(fstream& f) {
		f.write((char*)&(this->durataMinute), sizeof(this->durataMinute));
		f.write((char*)&(this->rating), sizeof(this->rating));
		f.write((char*)&(this->nrTitluri), sizeof(this->nrTitluri));
		for (int i = 0;i < nrTitluri;i++) {
			int len = titlu[i].size();
			f.write((char*)&len, sizeof(len));
			//f.write((char*)&)
		}
	}
};
int Film::nrFilme = 0;
class FilmStreaming :public Film {
	string platforma;
public:
	FilmStreaming() : Film() {
		this->platforma = "Necunoscuta";
	}
	FilmStreaming(string platforma, int nrFilme, int durataMinute, float rating, int nrTitluri, string* titlu) :Film(nrFilme, durataMinute, rating, nrTitluri, titlu)
	{
		this->platforma = platforma;
	}
	FilmStreaming(const FilmStreaming& fs):Film(fs) {
		this->platforma = fs.platforma;
	}
	FilmStreaming& operator=(const FilmStreaming& fs) {
		if (this != &fs) {
			Film::operator=(fs);
			this->platforma = fs.platforma;
		}
		return *this;
	}
	friend ostream& operator<<(ostream& os, const FilmStreaming& fs) {
		os << (const Film&)(fs);
		os << "Platforma: "<<fs.platforma << endl;
		return os;
	}
};
void main() {
	Film f1;
	Film f2;
	cout << (f1 != f2) << endl;
	cout << f1 << endl;
	cout << f1 - 20 << endl;
	cout << f1[0] << endl;
	f1[0] = "Titlu nou";
	cout << f1[0] << endl;
	string titluri[] = { "Dont't look up" ,"Inception","Wolf of Wallstreet" };
	FilmStreaming fs1("Netflix", 2, 100, 7.5, 3, titluri);
	FilmStreaming fs2;
	cout << fs1 << endl;
	ifstream fin("film.txt");
	if (fin.is_open()) {
		Film fCitit;
		fin >> fCitit;
		fin.close();
		cout << fCitit << endl;
	}

	ofstream fout("film.txt");
	if (fout.is_open()) {
		Film f4;
		fout << f4;
		fout.close();
	}

}