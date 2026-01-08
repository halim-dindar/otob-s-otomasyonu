#include <iomanip> 
#include <cstring> 
#include <stdlib.h>
#include <conio.h>
#include <stdio.h> 
#include <fstream>                  
#include <iostream>

using namespace std;

struct Yolcu
{
	char ad[80];
	char soyad[80];
	char kimlik_no[11];
	char cinsiyet;
	char nereden[80];
	char nereye[80];
};
void YolcuEkle();
void YolcuListeleme();
void YolcuArama();
void YolcuSil();
void YolcuDuzenle();
int main(){
	
	char anamenu;
	do{
	system("cls");
	
	cout << "|-------Hosgeldiniz------|" << endl ;
	cout << "|      Secim Yapiniz     |" << endl ;
	cout << "|     1- Yolcu Ekleme    |" << endl ;
	cout << "|   2- Yolcu Listeleme   |" << endl ;
	cout << "|     3- Yolcu Arama     |"<< endl;
	cout << "|      4- Yolcu Sil      |"<< endl;
	cout << "|     5- Yolcu Duzenle   |"<< endl;
	cout << "|------------------------|" << endl ;
    char secim;
	cin>> secim;
	
	switch(secim) 
	{
		case '1' : 
		{
		YolcuEkle();
		break;	
		}
		case '2' : 
		{
		 YolcuListeleme()	;
		 break;
		}
		case '3' : 
		{
		 YolcuArama()	;
		 break;
		}
		case '4' : 
		{
		 YolcuSil()	;
		 break;
		}
		case '5' : 
		{
		 YolcuDuzenle();
		 break;
		}
	}
	
	cout << "Anamenuye Donmek icin: a basin cikmak icin: c" <<endl ; 
	anamenu=getche();
	
    }while(anamenu=='a');
     

return 0;
}

Yolcu ylc;

void YolcuEkle()
{
	ofstream yaz("yolcu.dat",ios::binary |ios::app);
	char secim;
	int adet=0;
	
	do{
	cout << "Yolcu Ad Giriniz" << endl;
	cin>> ylc.ad;
	cout << "Yolcu Soyad Giriniz" << endl;
	cin>> ylc.soyad;
	cout << "Yolcu Kimlik no Giriniz" << endl;
	cin>> ylc.kimlik_no;
	cout << "Kalkis Noktasi " << endl;
	cin>> ylc.nereden;
	cout << "Nereye Gitmek Istediginizi Giriniz" << endl;
	cin>> ylc.nereye;
	cout << "Yolcu Cinsiyet Giriniz (E/K)" << endl;
	ylc.cinsiyet=getche();
	cout << endl;
	yaz.write((char*)&ylc, sizeof(ylc));	
	adet++;	
	cout << "Baska Kayit Eklemek Istermisin (E/H)" << endl;
	secim=getche();
	cout << endl;
	}while(secim=='e' || secim=='E');
	
	cout << adet << " adet Yolcu Ekledi.." << endl;
	
	yaz.close();
	
	
}

void YolcuListeleme()
{
	
	ifstream oku("yolcu.dat",ios::binary |ios::app);
	
	oku.seekg(0,ios::end);
	int kayits=oku.tellg()/sizeof(ylc);
	cout << "Toplam Yolcu Kayit Sayisi:"<< kayits << endl;
	
	if(kayits>0)
	{
		for(int i=0; i<kayits;i++)
		{
			oku.seekg(i*sizeof(ylc));
			oku.read((char*)&ylc, sizeof(ylc));	
		
			cout << i+1 << ". Yolcunun Bilgileri"<< endl;
			cout << "Yolcunun Adi: "<< ylc.ad <<endl ;
			cout << "Yolcunun Soyadi: "<< ylc.soyad <<endl ;
			cout << "Yolcunun Kimlik No: "<< ylc.kimlik_no <<endl ;
			cout << "Yolcunun Binecegi Yer: "<< ylc.nereden <<endl ;
			cout << "Yolcunun Gidecegi Yer: "<< ylc.nereye <<endl ;
			if(ylc.cinsiyet=='e' || ylc.cinsiyet=='E')
			cout << "Yolcunun Cinsiyeti: ERKEK " <<endl ;
			else if(ylc.cinsiyet=='k' || ylc.cinsiyet=='K')
			cout << "Yolcunun Cinsiyeti: KADIN " <<endl ;
			
		}
		
		
	}
	else
	cout << "Kayit Bulunamadi..." << endl;

	oku.close();
}
void YolcuArama()
{
	
	ifstream oku("yolcu.dat",ios::binary |ios::app);
	
	oku.seekg(0,ios::end);
	int kayits=oku.tellg()/sizeof(ylc);

cout <<"Aranan Yolcu Kimlik Numarasini Giriniz"<< endl;
char  kimlik_no[11];
cin>> kimlik_no;
 		
	if(kayits>0)
	{
		for(int i=0; i<kayits;i++)
		{
			
			oku.seekg(i*sizeof(ylc));
			oku.read((char*)&ylc, sizeof(ylc));
			
			if(strcmp(ylc.kimlik_no,kimlik_no)==0)
			{
			cout <<  "Bulunan Yolcunun Bilgileri"<< endl;
			cout << "Yolcu Adi: "<< ylc.ad <<endl ;
			cout << "Yolcu Soyadi: "<< ylc.soyad <<endl ;
			cout << "Yolcu Kimlik No: "<< ylc.kimlik_no <<endl ;
			cout << "Yolcunun Kalkacagý Yer: "<< ylc.nereden <<endl ;
			cout << "Yolcunun Gidecegi Yer : "<< ylc.nereye <<endl ;
			if(ylc.cinsiyet=='e' || ylc.cinsiyet=='E')
			cout << "Yolcunun Cinsiyeti: ERKEK " <<endl ;
			else if(ylc.cinsiyet=='k' || ylc.cinsiyet=='K')
			cout << "Yolcunun Cinsiyeti: KADIN " <<endl ;
		    }
		}
		
		
	}
	else
	cout << "Kayit Bulunamadi..." << endl;

	oku.close();
}

void YolcuSil()
{
	 char kimlik_no[11];
     char secim= ' ';
     bool var=false;
     
    ifstream oku("yolcu.dat",ios::binary |ios::app);
	
	oku.seekg(0,ios::end);

	int kayitsayisi=oku.tellg()/sizeof(ylc);
	
     cout<<"Kaydini Sileceginiz Yolcunun Kimlik Nosunu Giriniz : ";
     cin>>kimlik_no;

     for(int i=0;i<kayitsayisi;i++)
     {
            oku.seekg(i*sizeof(ylc));
			oku.read((char*)&ylc, sizeof(ylc));
			
     if(strcmp(ylc.kimlik_no,kimlik_no)==0)
       {
                 cout<<endl;
                 cout<<"Yolcunun";
                 cout<<"\nAdi : "<<ylc.ad;
                  cout<<"\nSoyadý : "<<ylc.soyad<<endl;
                   cout<<"\nKimlik No : "<<ylc.kimlik_no<<endl;
                   cout<<"\nKalikis Yapacagi Yer : "<<ylc.nereden<<endl;
                   cout<<"\nGidecegi Yer : "<<ylc.nereye<<endl;
                 cout<<"\nCinsiyet [E/K]: ";
                 if(ylc.cinsiyet=='e'||ylc.cinsiyet=='E')
                 cout<<"Erkek";
                 if(ylc.cinsiyet=='k'||ylc.cinsiyet=='K')
                 cout<<"Bayan";
                
         	 				  
                cout<<"\n\nSilmek Istediginiz Kayit Bu Mu? [E/H] : ";
                 secim=getche();
            if(secim == 'H' || secim == 'h')
              {      
			    Yolcu y_ylc;
                ofstream y_dosya("Yedek.dat",ios::app|ios::binary);
                
                strcpy(y_ylc.ad,ylc.ad);
                strcpy(y_ylc.soyad,ylc.soyad);
                strcpy(y_ylc.kimlik_no,ylc.kimlik_no);
                strcpy(y_ylc.nereden,ylc.nereden);
                strcpy(y_ylc.nereye,ylc.nereye);
                ylc.cinsiyet=y_ylc.cinsiyet;
                        
                y_dosya.write((char*)&ylc, sizeof(ylc));
                y_dosya.close();
              }
            if(secim=='e'||secim=='E')
              {
   			   	var=true;
  		 	  }
        }
             else
             {
              Yolcu y_ylc;
              ofstream y_dosya("Yedek.dat",ios::app|ios::binary);
              
              	strcpy(y_ylc.ad,ylc.ad);
                strcpy(y_ylc.soyad,ylc.soyad);
                strcpy(y_ylc.kimlik_no,ylc.kimlik_no);
                strcpy(y_ylc.nereden,ylc.nereden);
                strcpy(y_ylc.nereye,ylc.nereye);
                ylc.cinsiyet=y_ylc.cinsiyet;
                
              y_dosya.write((char*)&ylc, sizeof(ylc));
              y_dosya.close();
             }
     }
    oku.close();
    if(var)
    {
               remove("yolcu.dat");
               rename("Yedek.dat","yolcu.dat");
               cout<<"\n Kayit Silindi"<<endl;
    }
    else
    {
               remove("Yedek.dat");
               cout<<"\n Kayit Bulunamadi"<<endl;                  
    }
	
	
}

void YolcuDuzenle()
{
	 char kimlikno[11];
     char secim= ' ';
     bool var=false;
     
    ifstream oku("yolcu.dat",ios::binary |ios::app);
	
	oku.seekg(0,ios::end);

	int kayitsayisi=oku.tellg()/sizeof(ylc);
		
     cout<<"Kaydini Duzelteceginiz Kimlik No Giriniz : ";
     cin>>kimlikno;

     for(int i=0;i<kayitsayisi;i++)
     {
            oku.seekg(i*sizeof(ylc));
			oku.read((char*)&ylc, sizeof(ylc));
			
     		if(strcmp(ylc.kimlik_no,kimlikno)==0)
     		  {
     		  	
                cout<<endl;
                 cout<<"Yolcunun";
                 cout<<"\nAdi : "<<ylc.ad;
                  cout<<"\nSoyadi : "<<ylc.soyad<<endl;
                   cout<<"\nKimlik No : "<<ylc.kimlik_no<<endl;
                   cout<<"\nKalkis Yapacagi Yer : "<<ylc.nereden<<endl;
                   cout<<"\nGidecegi Yer : "<<ylc.nereye<<endl;
                 cout<<"\nCinsiyet [E/K]: ";
                 if(ylc.cinsiyet=='e'||ylc.cinsiyet=='E')
                 cout<<"Erkek";
                 if(ylc.cinsiyet=='k'||ylc.cinsiyet=='K')
                 cout<<"Bayan";
                
                 
                  cout<<"\n\nDuzeltmek Istediginiz Kayit Bu Mu? [E/H] : ";
                  secim=getche();
                  if(secim == 'E' || secim == 'e')
                  {
                     	var=true;
                        ofstream dosya("Yedek.dat",ios::app|ios::binary);
                        	cout << endl;
                        	cout << "Yolcu Adi Giriniz" << endl;
							cin>> ylc.ad;
							cout << "Yolcu Soyadi Giriniz" << endl;
							cin>> ylc.soyad;
							cout << "Yolcu Kimlik no Giriniz" << endl;
							cin>> ylc.kimlik_no;
							cout << "Kalkis Noktasi " << endl;
							cin>> ylc.nereden;
							cout << "Nereye Gitmek Istediginizi Giriniz" << endl;
							cin>> ylc.nereye;
							cout << "Yolcu Cinsiyeti Giriniz (E/K)" << endl;
							ylc.cinsiyet=getche();
							cout << endl;
			  
                        dosya.write((char*)&ylc, sizeof(ylc));
                        dosya.close();
            	  }
            	 else
                 	{
                         Yolcu y_ylc;
                         ofstream y_dosya;
                         y_dosya.open("Yedek.dat",ios::app|ios::binary);
                         
                    	strcpy(y_ylc.ad,ylc.ad);
          			    strcpy(y_ylc.soyad,ylc.soyad);
    		            strcpy(y_ylc.kimlik_no,ylc.kimlik_no);
    		            strcpy(y_ylc.nereden,ylc.nereden);
    		            strcpy(y_ylc.nereye,ylc.nereye);
    		            ylc.cinsiyet=y_ylc.cinsiyet;
                         
             			 y_dosya.write((char*)&y_ylc, sizeof(y_ylc));
                         y_dosya.close();
                   }
     }
 }
    oku.close();
    if(var)
    {
               remove("yolcu.dat");
               rename("Yedek.dat","yolcu.dat");
               cout<<"\nKayit Duzeltildi."<<endl;
    }
    else
    {
               remove("Yedek.dat");
               cout<<"\nKayit Bulunamadi"<<endl;                  
    }

}

