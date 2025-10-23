#include<fstream>
#include<stdio.h>
#include<iomanip>
#include<stdlib.h>
#include<string.h>
#include<iostream>
#include<conio.h>
#include<windows.h>
#include<time.h>
#define num_of_vaccine 200
#define datafile "covid19.txt"
#define indexfile "covid19index.txt"
#define sindexfile "covid19sindex.txt"
#define datafile1 "vaccine.txt"
#define indexfile1 "vaccineindex.txt"
#define sindexfile1 "vaccinesindex.txt"

using namespace std;
fstream dfile,ifile,sifile;
int i,indsize,sindsize;
char buffer[100],skey[20];
void menu();
void show();
fstream dfile1,ifile1,sifile1;
int j,indsize1,sindsize1;
int slots();int nodes;
void number();
int count = 0;

//function to open 
void fopen(fstream &file, char *fn,std::_Ios_Openmode mode)
{
	file.open(fn,mode);
	if(!file)
	{
		cout<<"\n\t\t\t Unable to open a file";
		exit(1);
	}
}

//covid class
class covid
{
	char dbuno[15],name[20],age[5],phone[11],hospital[20];
	public:
		void patient_details();
		void pack();
	    int search(char *);
		void remove_patients();
		void display();
		void unpack();
}s;

//index class for covid
class index
{
	public:
		char ibuno[15],addr[5];
		void initial();
		void write();
}id[50],in;

//sindex class for covid
class sindex
{
	public :
		  char sname[20],sbuno[15];
		  void sinitial();
		  void swrite();
}sid[50],sin;


// function to copy index file to array structure
void index::initial()
{
	ifile.open(indexfile,ios::in);
	if(!ifile)
	{
		   indsize=0;
		   return;
	}
   for(indsize=0;;indsize++)
   {
		ifile.getline(id[indsize].ibuno,15,'|');
		ifile.getline(id[indsize].addr,5,'\n');
		if(ifile.eof())
			break;
   }
   ifile.close();
}

//function to copy sindex file to array structure
 void sindex::sinitial()
{
	sifile.open(sindexfile,ios::in);
	if(!sifile)
	{
		   sindsize=0;
		   return;
	}
   for(sindsize=0;;sindsize++)
   {
		sifile.getline(sid[sindsize].sname,20,'|');
		sifile.getline(sid[sindsize].sbuno,15,'\n');
		if(sifile.eof())
			break;
   }
   sifile.close();
}

// function to update the index file
void index::write()
{
	fopen(ifile,indexfile,ios::out);
	for(i=0;i<indsize;i++)
		ifile<<id[i].ibuno<<"|"<<id[i].addr<<"\n";
}

//function to upadate the secondary file
void sindex::swrite()
{
	fopen(sifile,sindexfile,ios::out);
	for(i=0;i<sindsize;i++)
		sifile<<sid[i].sname<<"|"<<sid[i].sbuno<<"\n";
}


// function to read the patient record
void covid::patient_details()
{	

		int k;
		cout<<"\n**************************************************************************************************************************\n";
		cout<<"\n\t\t\t\t ENTERING PATIENT DETAILS \t\t\t"<<endl;
		cout<<"\n**************************************************************************************************************************\n";
		cout<<" \n\t\t\t Enter the buno number=";  
		cin>>dbuno;
		if(search(dbuno)>=0)
		{
		  cout<<"\n\t\t\t BU Number is already present we can't add \n";
		  return;
		}
		for(i=indsize;i>0;i--)
		{
	   		if(strcmp(dbuno,id[i-1].ibuno)<0)
				id[i]=id[i-1];
	   		else
				break;
		}
		fopen(dfile,datafile,ios::app);
		cout<<"\n\t\t\t Enter the name=";    	cin>>name;
		cout<<"\n\t\t\t Enter the age=";     	cin>>age;
		cout<<"\n\t\t\t Enter the phone num=";  	cin>>phone;
		cout<<"\n\t\t\t Enter the hospital=";   	cin>>hospital;
		pack();
		dfile.seekg(0,ios::end);
		k=dfile.tellg();
		dfile<<buffer<<"\n";
		strcpy(id[i].ibuno,dbuno);
		sprintf(id[i].addr, "%d",k);
		indsize++;
		for(i=sindsize;i>0;i--)
		{
			if(strcmp(name,sid[i-1].sname)<0)
				sid[i]=sid[i-1];
			else if((strcmp(name,sid[i-1].sname)==0) && (strcmp(dbuno,sid[i-1].sbuno)<0))
				sid[i]=sid[i-1];
			else
				break;
		}
		strcpy(sid[i].sname,name);
		strcpy(sid[i].sbuno,dbuno);
		sindsize++; 
	
}
	

//function to pack 
void covid::pack()
{
		strcpy(buffer,dbuno);	strcat(buffer,"|");
		strcat(buffer,name);	strcat(buffer,"|");
		strcat(buffer,age);	strcat(buffer,"|");
		strcat(buffer,phone);	strcat(buffer,"|");
		strcat(buffer,hospital);	strcat(buffer,"|");
}



//function to search based on name (secondary key)
int covid::search(char * fbuno)
{
	int low=0,high=indsize-1,mid;
	while(low <=high)
	{
		mid = (low+high)/2;
		if(strcmp(fbuno,id[mid].ibuno)==0)
			return mid;
		if(strcmp(fbuno,id[mid].ibuno)>0)
			low=mid+1;
		else
			high=mid-1;
	}
	return -1;
}

//function to search based on secondary key
int sec_search()
{	
	int pos,j,flag=-1;
	cout<<"\n*******************************************************************************************************************************\n";
	cout<<"\n\t\t\t\t SEARCHING PATIENT DETAILS \t\t\t"<<endl;
	cout<<"\n********************************************************************************************************************************\n";
	cout<<"\n\t\t\t Enter the name to search(sec key):";
	cin>>skey;
	cout<<"\n\t\t\t The searched record details are :"<<endl;
	cout<<setiosflags(ios::left);
	cout<<"\t\t\t BU NO:"<<"\t\t\t Name:"<<endl;
	fopen(dfile,datafile,ios::in|ios::out);
	for(j=0;j<sindsize;j++)
			 if(strcmp(skey,sid[j].sname)==0)
		  {
			cout<<"\t\t\t"<<sid[j].sbuno<<"\t\t\t"<<sid[j].sname<<endl;
			flag=j;
		  }
	return flag;
	system("cls");
}

// function to remove the patient record
void covid::remove_patients()
{	
	char rbuno[10];
	int pos,spos;
	cout<<"\n****************************************************************************************************************************\n";
	cout<<"\n\t\t\t\t REMOVING PATIENT DETAILS \t\t\t"<<endl;
	cout<<"\n****************************************************************************************************************************\n";
	cout<<"\n\t\t\t Enter the BU number above listed to delete:";
	cin>>rbuno;
	for(i=0;i<sindsize;i++)
	{
		  if(strcmp(sid[i].sbuno,rbuno)==0)
		   {
			  spos=i;
			  break;
		   }
	}

	if(strcmp(sid[spos].sname,skey)==0)
	{
		pos=search(rbuno);
		dfile.seekp(atoi(id[pos].addr),ios::beg);
		dfile.put('$');
		for(i=pos;i<indsize;i++)
			id[i]=id[i+1];
		indsize--;
		for(i=spos;i<sindsize;i++)
			sid[i]=sid[i+1];
		sindsize--;
		cout<<"\n\t\t\t The patient record with BU number "<<rbuno<<"is deleted"<<endl;
	}
	else
		cout<<"\n\t\t\t BU number and name doesnot match";
}

//function to display the datafile
void covid::display()
{	
	cout<<"*****************************************************************************************************************************\n";
	cout<<"\n\t\t\t\t DISPLAYING DETAILS \t\t\t"<<endl;
	cout<<"\n***************************************************************************************************************************\n";
	cout<<setiosflags(ios::left);
	cout<<setw(20)<<"buno"<<setw(20)<<"name"<<setw(16)<<"age"<<setw(20)<<"phone"<<setw(20)<<"hospital\n";
	cout<<"\n";
	while(1)
	{
		unpack();
		if(dfile.eof()) 	
  		break;
	}
	cout<<endl<<"The index file details are :- "<<endl;
	cout<<setw(10)<<"Buno"<<setw(10)<<"address";
	for(i=0;i<indsize;i++)
		 cout<<endl<<setw(10)<<id[i].ibuno<<setw(10)<<id[i].addr;
	cout<<endl<<"\n The secondary file details are :- " <<endl;
	cout<<setw(20)<<"Name"<<setw(15)<<"primary reference";
	for(i=0;i<sindsize;i++)
		  cout<<endl<<setw(20)<<sid[i].sname<<setw(15)<<sid[i].sbuno;
}

//function to unpack the data file
void covid::unpack()
{
	dfile.getline(buffer,100,'\n');
	i=0;
	if(buffer[i]!='$')
		 while(buffer[i]!='\0')
		{
			if(buffer[i]=='|')
				cout<<"\t\t";
			else
				cout<<buffer[i];
			i++;
		}
		cout<<"\n";
}

//main program of covid menu
int covid_menu()
{
	int ch,flag;
	sin.sinitial();
	B:
	for(;;)
	{
				cout<<"\n********************************************************************************************************************\n";
				cout<<"\t\t\t\t Welcome to Covid-19 Menu\t\t"<<endl;
				cout<<"\n********************************************************************************************************************\n";
				int ch;
				cout<<"\n\t\t\t 1.Patient Entry Details"<<endl;
				cout<<"\n\t\t\t 2.Display Patients"<<endl;
				cout<<"\n\t\t\t 3.Search Patients"<<endl;
				cout<<"\n\t\t\t 4.Delete Patient details"<<endl;
				cout<<"\n\t\t\t 5.Exit to main menu"<<endl;
				cout<<"\n\t\t\t Enter the choice : ";
				cin>>ch;
				switch(ch)
            	{
					case 1: 
							char symptoms,Y,N;
							cout<<"\n\t\t\t Enter the health status"<<endl; 
							cout<<"\n\t\t\t ******symptoms like FEVER,COLD,ACHES,COUGH,LOW OXYGEN LEVEL,SORE THROAT****** \n\t if all present choose Y(yes)|N(no) :\t ";
							cin>>symptoms;
							switch(symptoms)
							{
								case 'Y':
										s.patient_details();
										in.write();
										sin.swrite();
										break;
								case 'N':cout<<"\n\t\t\t No Symptoms of covid consult the doctor"<<endl;
										break;
										
							}
					break;
						
					case 2: 
							fopen(dfile,datafile,ios::in);
			   				
			   				s.display();
			   				break;
					case 3:
						
							flag=sec_search();
							if(flag==-1)
							cout<<"\n\t\t\t No data record ";	
							break;
					case 4: 
							flag=sec_search();
							if(flag==-1)
							cout<<"\n\t\t\t No data record found";
							else
							{
					   			s.remove_patients();
					   			in.write();
					   			sin.swrite();
				 			}
							break;
					case 5: system("cls");
							return 0;
					default :  exit(0);
	   			}
	   			dfile.close();
	   			ifile.close();	
	   			sifile.close();
	}
}

//function to open
void fopen1(fstream &file, char *fn,std::_Ios_Openmode mode)
{
	file.open(fn,mode);
	if(!file)
	{
		cout<<"\n\t\t\t Unable to open a file";
		exit(1);
	}
}

//vaccine class
class vaccine
{
	char name[15],daadaar[20],age[5],phone[11],gender[2],address[25];
	public:
		void read();
		void pack();
	    int search(char *);
		void datadisp();
		void unpack();
		void view_vaccine();
		int book_menu();
}v;


int main()
{
	int choice,c;
	for(;;)
	{
		cout<<"\n\t\t\t***************************************************************************"<<endl;
		cout<<"\n\t\t\t\t\t\t MAIN MENU"<<endl;
		cout<<"\n\t\t\t\t\t\t 1.COVID MENU"<<endl;
		cout<<"\n\t\t\t\t\t\t 2.EXIT"<<endl;	
		cout<<"\n\t\t\t*****************************************************************************"<<endl;
		cout<<"\n\t\t\t Enter the Choice 1,2 :";
		cin>>choice;
		switch(choice)
		{	
			case 1: cout<<"\n\t\t\t Covid"<<endl;
					covid_menu();
					break;
			default:exit(0);
		}
	}
}
