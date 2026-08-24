#include<iostream>
#include<fstream>
#include<sstream>
#include<iomanip>
#include<string>
#include<cstdlib>
#include<cctype>
#include<vector>
#include<cstdio>
using namespace std;

int name = 50;
int money = 7;
int anum=12;
int atype=4;
string FILENAME = "accounts.csv";

void title(const string& title){
	cout<<setw(25)<<right<<title<<endl;
	}

void login(){
	title("Login Hai Bhai");
	cout<<"Press '1' for Manager login"<<endl;
	cout<<"Press '2' for Customer login"<<endl;
	cout<<"Press '3' to Exitt!!"<<endl;
	cout<<"Please choose according to your need: ";
}

void managermenu(){
	title("Manager MEnuu");
	cout<<"Press '1' to create an account"<<endl;
	cout<<"Press '2' to modify an account"<<endl;
	cout<<"Press '3' to view an account"<<endl;
	cout<<"Press '4' to delete an account"<<endl;
	cout<<"Press '5' to EXit"<<endl;
	cout<<"Please choose according to your need: ";
}

void customer(){
	title("Customer Menu");
	cout<<"Press '1' to view an account"<<endl;
	cout<<"Press '2' to deposit money"<<endl;
	cout<<"Press '3' to withdraw money"<<endl;
	cout<<"Press '4' to Exit"<<endl;
	cout<<"Please choose according to your need: ";
}

int digits(unsigned long long n){
	return to_string(n).length();
}


class Bank{
	public:
		unsigned long long accnum;
		string holdname;
		int deposit;
		char type;
		Bank(): accnum(0),deposit(0),type('S'){}
		void Get_Data();
		void Show_account()const;
		void report()const;
		void dep(int x){ deposit += x;}
		void draw(int x){ deposit -=x;}
		void modifydata();
		string toCSV()const{
		stringstream ss;
		ss<<accnum<<','<<holdname<<','<<type<<','<<deposit;
		return ss.str();
		}
		
		static Bank fromCSV(const string & line){
			Bank b;
			stringstream ss(line);
			string token;
			getline(ss, token, ',');
			b.accnum = strtoull(token.c_str(), NULL,10);
			getline(ss,b.holdname,',');
			getline(ss,token,',');
			b.type = token[0];
			getline(ss,token, ',');
			b.deposit=atoi(token.c_str());
			return b;
			}
		};
			
			void Bank::Get_Data(){
				cout<<endl<<"Create new Bank Account"<<endl;
				cout<<"Enter Account Number (only 12 Digits)";
				cin>>accnum;
				while(digits(accnum)!=12){
					cout<<"worng input Enter only 12 digits ";
					cin>>accnum;
				}
			
			cout<<"Enter Holders Name: ";
			cin.ignore();
			getline(cin, holdname);
			cout<<"Enter Type(S/C) ['S' for Saving & 'C' for current]: ";
			cin>> type;
			type = toupper(type);
			while(type != 'S'&& type!='C'){
				cout<<"Wring input,Enter only S or C ";
				cin>> type;
				type =toupper(type);
			}
			
			cout<<"Enter First Deposit ";
			cout<<(type=='S'?"[Min 500]:" :"[Min 1000]:");
			cin>>deposit;
			while (deposit>=1000000){//deposit is limited to ten lakh
			cout<<"Maximum limit is 1000000, deposit a smaller amount";
			cin>>deposit;
			}
			cout<<endl<<"Account Created."<<endl;
		}
		
		void Bank::Show_account()const{
		cout<<"\nAccount Num: "<<accnum;
		cout<<"\nName: "<<holdname;
		cout<<"\nType: "<<(type=='S'? "Saving": "Current");
		cout<<"\nBalance: "<<deposit<<endl;
		}
		
		void Bank ::report()const{
		cout<<"Account No = " << accnum<<endl;
		cout<<"name = "<<holdname<<endl;
		cout<<"Type = "<<(type =='S'? "Saving" : "Current")<<endl;
		cout<<"Balance = "<<deposit<<endl;
		cout<<"_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_-_"<<endl;
		}
			
			void Bank::modifydata() {
				cout<<"Enter New Name: ";
				cin.ignore();
				getline(cin, holdname);
				cout<<"Enter Type(S/C) ['S' for Saving & 'C' for current]: ";
				cin>>type;
				type=toupper(type);
				cout<<"Enter updated Balance: ";
				cin>>deposit;
			}
			
			vector<Bank>loadAccounts(){
				ifstream file(FILENAME);
				vector<Bank> accounts;
				string line;
				while(getline(file, line)){
					if(!line.empty())accounts.push_back(Bank::fromCSV(line));
				}
				return accounts;
			}
			
			void saveAccounts(const vector<Bank>& accounts){
				ofstream file(FILENAME);
				for(auto& account:accounts)
				file<<account.toCSV()<<'\n';
			}
			void Add_Account(){
				Bank acc;
				acc.Get_Data();
				ofstream file(FILENAME, ios::app);
				file<<acc.toCSV()<< '\n';
			}
			
			void Display_All(){
				vector<Bank> accounts = loadAccounts();
				cout<<"\n\t\tAccounts\n_-_-_-_-_-_-_-_-_-_-_-_-_-_\n";
				for(auto& account : accounts)
				account.report();
			}
			
			void Display_Account(unsigned long long n){
				vector<Bank> accounts =  loadAccounts();
				for(auto& account : accounts){
					if(account.accnum==n){
						account.Show_account();
						return;
					}
				}
					cout<<"ACCOUNT WAS NOT FOUNF\n";
				}
				void Modify_Account(unsigned long long n){
				vector<Bank> accounts =  loadAccounts();
				bool found = false;
				for(auto& account : accounts){
					if(account.accnum==n){
						account.Show_account();
						account.modifydata();
						found = true;
						break;
					}
				}
				if(found){
					saveAccounts(accounts);
					cout<<"\nRecord Updated Successfully\n";
				}
				else{
					cout<<"ACCOUNT WAS NOT FOUNF\n";
					
				}
			}
			
			void Delete_Account(unsigned long long n){
				vector<Bank> accounts = loadAccounts();
				vector<Bank> updated;
				for(auto& account: accounts)
				if(account.accnum !=n)updated.push_back(account);
				saveAccounts(updated);
				cout<< "\nAccount deleted\n";
			}
			
				void Deposit_Withdraw(unsigned long long n ,int option){
					int amt;
				vector<Bank> accounts = loadAccounts();
				bool found = false;
					for(auto& account : accounts){
					if(account.accnum==n){
						account.Show_account();
						if(option==1){
							cout<<"Enter Deposit Anount ";
							cin>>amt;
							if (account.deposit +amt > 1000000){
								cout<<"Total amount greater than limit \n";
								return;
							}
							account.dep(amt);
						}
						else{
							cout<<"Enter amount to withdraw ";
							cin>>amt;
							int newBal = account.deposit-amt;
							if((account.type=='S'&&newBal<500)||(account.type=='C'&& newBal< 1000)){
								cout<<"Insufficient funds.\n";
								return;
							}
							account.draw(amt);
						}
						found = true;
						break;
						}
					}
					if(found){
						saveAccounts(accounts);
						cout<<"Transaction successfull\n";
					}
					else{
							cout<<"Account not fount\n";
						}
			}
			
			bool managerLogin(){
				string user, pass;
				cout<<"\nManager Login\nUsername: ";
				cin>>user;
				cout<<"Password: ";
				cin>>pass;
				
				ifstream file("managers.csv");
				string line, username, password;
				while(getline(file, line)){
					stringstream ss(line);
					getline(ss,username, ',');
					getline(ss,password, ',');
					if(username ==user && password == pass){
						return true;
					}
				}
					return false;
			}
			
			bool customerLogin(unsigned long long& accNum){
				string name;
				cout<<"\nCustomer Login\nEnter account Number: ";
				cin>> accNum;
				cin.ignore();
				cout<<"enter Name; ";
				getline(cin, name);
				vector<Bank> accounts = loadAccounts();
				for (auto& account : accounts) {
					if(account.accnum ==accNum && account.holdname==name)
						return true;
					}
					return false;
			}
			
			int main(){
				system("color 1E");
				char choice;
				unsigned long long accNum;
				bool isManager = false, isCustomer = false;
				login();
				cin>>choice;
				if(choice == '1'){
					isManager = managerLogin();
					if(!isManager){
						cout<<"Login attempt failed\n";
						return 0 ;
					}
				}
				else if (choice =='2'){
					isCustomer = customerLogin(accNum);
					if(!isCustomer){
						cout<<"login attempt failed\n";
						return 0;
					}
				}
				else{
					cout<<"BYEEEEE\n";
					return 0;
				}
				while(true){
					if(isManager){
						managermenu();
						cin>>choice;
						switch(choice){
							case '1': Add_Account();
							break;
							
							case '2':cout<<"enter ACC num ";
							cin>>accNum;
							Modify_Account(accNum);
							break;
							
							case '3': Display_All();
							break;
							
							case'4': cout<<"Enter acc num ";
							cin>>accNum;
							Delete_Account(accNum);
							break;
							
							case '5': cout<<"Logged Out\n";
							cout<< "Thank you!\n";
							cout<<"Made By Muhammad Ayyan!!";
							return 0;
							
							default: cout<< "invalid Choice, Please input valid number from above ";
						}
					}
					else if(isCustomer){
						customer();
						cin>>choice;
						switch(choice){
						case '1' : Display_Account(accNum);
						break;
						
						case'2': Deposit_Withdraw(accNum, 1);
						break;
						
						case'3': Deposit_Withdraw(accNum, 2);
						break;
						
						case'4':cout<<"Logged out\n";
						return 0;
						break;
						
						default: cout<< "invalid Choice, Please input valid number from above";
					}
				}
				
			}
			return 0;
		}
