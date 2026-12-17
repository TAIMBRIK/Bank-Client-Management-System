#include<iostream>
#include<string>
#include<fstream>
#include<iomanip>
#include<vector>
using namespace std;
enum mainpermasion {
	eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient
	= 4,
	pUpdateClients = 8, pFindClient = 16, pTranactions = 32,
	pManageUsers = 64
};
struct info
{
	string name, phone, pincode, number;
	bool  mk_correct = false;
	double account_balance;
};
struct user {
	string name_u;
	int password ;
	short pwers;
	bool  mk_correct = false;
};
user currentuser;
vector<string>splite(string s1, string deamter = "#||#") {
	short posstion = 0;
	vector<string>vx;
	string world;
	while ((posstion = s1.find(deamter)) != std::string::npos) {
		world = s1.substr(0, posstion);
		if (world != "") {
			vx.push_back(world)
				;
		}
		s1.erase(0, posstion + deamter.length());
	}
	if (s1 != "") {
		vx.push_back(s1);
	}
	return vx;
}
info load_vector_to_client(string s1) {
	info client;
	vector<string>vx = splite(s1);
	client.number = vx[0];
	client.pincode = vx[1];
	client.name = vx[2];
	client.phone = vx[3];
	client.account_balance = stod(vx[4]);
	return client;
}
user load_vector_to_user(string s1) {
	user us;
	vector<string>vx = splite(s1);
	if (vx.size() >= 3) {
		us.name_u = vx[0];
		us.password = stoi(vx[1]);
		us.pwers = stoi(vx[2]);

		
	}
	return us;
}
string convert_to_line(info C) {
	string s1;
	s1 += C.number + "#||#";
	s1 += C.pincode + "#||#";
	s1 += C.name + "#||#";
	s1 += C.phone + "#||#";
	s1 += to_string(C.account_balance);
	return s1;
}
string convert_to_line_to_user(user us) {
	string s1;
	s1 += us.name_u+"#||#";
	s1 += to_string(us.password)+"#||#";
	s1 += to_string(us.pwers);
	return s1;
}
vector<info> read_file() {
	fstream myfile;
	vector<info>vx;
	string line;
	info client;
	myfile.open("Client.txt", ios::in);
	if (myfile.is_open()) {
		while (getline(myfile, line)) {
			if (line.empty()) continue;
			client = load_vector_to_client(line);
			vx.push_back(client);
		}
		myfile.close();
	}
	return vx;

}
vector<user> read_file_to_user() {
	fstream myfile;
	vector<user>vx;
	string line;
	user client;
	myfile.open("user.txt", ios::in);
	if (myfile.is_open()) {
		while (getline(myfile, line)) {
			if (line.empty()) continue;
			client = load_vector_to_user(line);
			vx.push_back(client);
		}
		myfile.close();
	}
	return vx;
}
bool checkacssespermastion(int requer){
		if (currentuser.pwers == -1) {
			return true;
		}
		if ((requer & currentuser.pwers) == requer) {
			return true;
		}

		return false;
	
}
void showacssesmassge() {
	cout << "---------------------------------------------------------------\n";
	cout << "access denied,you dont have a permession to do this" << endl;
	cout << "_______________________________________________________________\n";
}
void show_client_list() {
	if (!checkacssespermastion(1)) {
		showacssesmassge();
		return;
	}
	vector<info>vx = read_file();
	cout << "\t\t\tCLIENT LIST (" << vx.size() << ") Clients.\n\n";
	cout << "_____________________________________________________________________________________________________\n\n";
	cout << left << setw(10) << "| Account number ";
	cout << left << setw(10) << "| pincod";
	cout << left << setw(20) << "| name ";
	cout << left << setw(15) << "| phone ";
	cout << left << setw(30) << "| Account number ";
	cout << "\n___________________________________________________________________________________________________\n\n";
	for (info& clien : vx) {
		cout << left << "| " << setw(15) << clien.number << "| " << setw(8) << clien.pincode << "| " << setw(18) << clien.name << "| " << setw(13) << clien.phone << "| " << setw(30) << clien.account_balance;
		cout << endl;
	}

}
void show_user_list() {
	vector<user>vx = read_file_to_user();
	cout << "\t\t\tuser list (" << vx.size() << ") users .\n\n";
	cout << "______________________________________________________________________________\n\n";
	cout << left << setw(10) << "| name user ";
	cout << left << setw(10) << "| password";
	cout << left << setw(20) << "| powers ";
	cout << endl;
	cout << "______________________________________________________________________________\n\n";
	for (user& us : vx) {
		cout << left << "| " << setw(10) << us.name_u << "| " << setw(8) << us.password << "| " << setw(12) << us.pwers << endl;
	}
}
bool find_acc(string account_number) {
	vector<info>vx;
	fstream myfile;
	myfile.open("Client.txt", ios::in);
	if (myfile.is_open()) {
		string line;
		info c;
		while (getline(myfile, line)) {
			c = load_vector_to_client(line);
			if (c.number == account_number) {
				myfile.close();
				return 1;
			}
			vx.push_back(c);
		}
		myfile.close();
	}
	return 0;
}
bool find_user(string namr){
	fstream myfile;
	vector<user>vx;
	myfile.open("user.txt", ios::in);
	if (myfile.is_open()) {
		string line;
		user us;
		while (getline(myfile, line)) {
			us = load_vector_to_user(line);
			if (us.name_u == namr) {
				myfile.close();
				return 1;
			}
			vx.push_back(us);
		}
		myfile.close();
	}
	return 0;
}
info Add() {
	cout << "__________________________________________________\n\n";
	cout << "\t\tadd new client \n ";
	cout << "__________________________________________________\n\n";
	info add;
	cout << "enter the Number:\t";
	getline(cin >> ws, add.number);
	while (find_acc(add.number)) {
		cout << "\nClient with [" << add.number << "]";
		cout << "already exists, Enter another Account Number ? ";
		getline(cin >> ws, add.number);
	}
	cout << "enter the Pincode:\t";
	getline(cin, add.pincode);
	cout << "enter the name:\t";
	getline(cin, add.name);
	cout << "enter the phone:\t";
	getline(cin, add.phone);
	cout << "enter the Account balance:\t";
	cin >> add.account_balance;
	return add;
}
user add_user() {
	string ch;

	char number1;
	short sum=0;
	cout << "-----------------------------------------------\n";
	cout << "\t add new user .\n";
	cout << "_______________________________________________\n";
	user us;
	cout << "the name of user : ";
	getline(cin >> ws, us.name_u);
	cout << endl;
	while (find_user(us.name_u) ){
		cout << "the"<< us.name_u<<" is exestite.\n";
		cout << "the name of other user : ";
		getline(cin >> ws, us.name_u);
		cout << endl;
	}
	cout << "the password of user :";
	cin >> us.password;
	cout << "do want to give him full exsist ? y/n ?";
	cin >> number1;
	if (number1=='y' || number1 == 'Y') {
		us.pwers = -1;
		cout << "User Added Successfuly, do you want to add more user ? y/n ?\n";
		cin >> number1;
		while (number1=='y' || number1 == 'Y') {
			system("cls");
			add_user();
			cout << "User Added Successfuly, do you want to add more user ? y/n ?\n";
			cin >> number1;
		}
	}
	else{
		cout << "\n show client list ? y/n ?";
		cin >> number1;
		if (number1 == 'y' || number1 == 'Y') {
			sum += 1;
		}
		cout << "\n add new cleint ?y/n?";
		cin >> number1;
		if (number1 == 'y' || number1 == 'Y') {
			sum += 2;
		}
		cout << "\n delete client ? y/n?";
		cin >> number1;
		if (number1 == 'y' || number1 == 'Y') {

			sum += 4;
		}
		cout << "\n upd clients ? y/n ?";
		cin >> number1;
	
		if (number1 == 'y' || number1 == 'Y') {
			sum += 8;
		}
		cout << "\n find clients ? y/n ?";
		cin >> number1;
		
		if (number1 == 'y' || number1 == 'Y') {
			sum += 16;
		}
		cout << "\n transaction ? y/n? ";
		cin >> number1;

		if (number1 == 'y' || number1 == 'Y') {
			sum += 32;
		}
		cout << " \n mange ? y/n ?";
		cin >> number1;
		if (number1 == 'y' || number1 == 'Y') {
			sum += 64;
		}
	}
	us.pwers = sum;
	cout<< "do you want to add more user ? y / n ? \n";
	cin >> number1;
	if (number1 == 'y' || number1 == 'Y') {
		add_user();
	}
	return us;

}
void add_new_user() {
	fstream myfile;
	string line;
	myfile.open("user.txt", ios::out | ios::app);
	if (myfile.is_open()) {
		user us = add_user();
		line = convert_to_line_to_user(us);
		myfile << line << endl;
	}
	myfile.close();

}
void add_new_client() {
	if (!checkacssespermastion(2)) {
		showacssesmassge();
		return;
	}
	fstream myfile;
	string line;
	vector<info>vx;
	myfile.open("Client.txt", ios::out | ios::app);
	if (myfile.is_open()) {
		info add = Add();
		line = convert_to_line(add);
		myfile << line << endl;
	}
	myfile.close();

}
bool findd(string number, vector<info>& vx, info& c) {
	for (info& Clinet : vx) {
		if (Clinet.number == number) {
			c = Clinet;
			return 1;
		}
	}
	return 0;

}
bool find_user(string name, vector<user>& vx, user& c) {
	for (user& us : vx) {
		if (us.name_u == name) {
			c = us;
			return 1;
		}
	}
	return 0;
}
bool correct_pa(short name, vector<user>& vx, user& c) {
	for (user& us : vx) {
		if (us.password == name) {
			c = us;
			return 1;
		}
	}
	return 0;
}
bool chang_mk(string number, vector<info>& vx) {
	for (info& Clinet : vx) {
		if (Clinet.number == number) {
			Clinet.mk_correct = true;
			return 1;
		}
	}
	return 0;
}
bool chang_mk_user(string name, vector<user>& vx) {
	for (user& us : vx) {
		if (us.name_u == name) {
			us.mk_correct = true;
			return 1;
		}
	}
	return 0;
}
bool print_info(string s1, info clint) {


	if (clint.number == s1) {
		cout << "Account number :" << clint.number << endl;
		cout << "Pincode :" << clint.pincode << endl;
		cout << "Name :" << clint.name << endl;
		cout << "Phone :" << clint.phone << endl;
		cout << "Account balanc :" << clint.account_balance << endl;
		return 1;
	}

}
bool print_info_user(string s1, user us) {
	if (us.name_u == s1) {
		cout << " name of user : " << us.name_u << endl;
		cout << " password of user :" << us.password << endl;
		cout << " power of user : " << us.pwers << endl;
		return 1;
	}
	return 0;

}

vector<info>save_info(vector<info>& vx) {
	fstream myfile;
	myfile.open("Client.txt", ios::out);
	if (myfile.is_open()) {
		for (info c : vx) {
			if (c.mk_correct == false) {
				myfile << c.number << "#||#" << c.pincode << "#||#" << c.name << "#||#" << c.phone << "#||#" << c.account_balance << endl;
			}
		}
		myfile.close();
	}
	return vx;

}
vector<user>save_info_user(vector<user>&vx){
	fstream myfile;
	myfile.open("user.txt", ios::out);
	if (myfile.is_open()) {
		for (user& us : vx) {
			if (us.mk_correct == false) {
				myfile << us.name_u << "#||#" << us.password << "#||#" << us.pwers << endl;
			}
		}
	}
	myfile.close();
	return vx;
}
void fun_od_delete_user(string name, vector<user>& vx) {
	string s1;
	user us;
	if (find_user(name, vx, us)) {
		print_info_user(name, us);
		cout << "do you want to delet this user :";
		cin >> s1;
		if (s1 == "y" || s1 == "Y") {
			chang_mk_user(name, vx);
			vx=save_info_user(vx);
			cout << "Done :-)";
		}

	}
	else
	{
		cout << "the number of user <<" << name << ">> not found ";

	}
}
void fun_of_delet(string name, vector<info>& vx) {
	
	string s1;
	info client;
	if (findd(name, vx, client)) {
		print_info(name, client);
		cout << "do you want to delet this client :";
		cin >> s1;
		if (s1 == "y" || s1 == "Y") {
			chang_mk(name, vx);
			vx = save_info(vx);
			cout << "Done :-)";
		}
	}
	else
	{
		cout << "the number of client <<" << s1 << ">> not found ";

	}
}
string reserach() {
	string name;
	cout << "please enter the client of number do you want  :\n";
	cin >> name;
	return name;
}
string reserach_user() {
	string name;
	cout << "please enter the user of name do you want  :\n";
	cin >> name;
	return name;
}
vector<info> UPD(vector<info>& vx) {
	info c;
	string name = reserach();
	for (info& client : vx) {
		if (client.number == name) {
			cout << "enter the Pincode:\t";
			getline(cin >> ws, client.pincode);
			cout << "enter the name:\t";
			getline(cin, client.name);
			cout << "enter the phone:\t";
			getline(cin, client.phone);
			cout << "enter the Account balance:\t";
			cin >> client.account_balance;
		}

	}
	return vx;

}
void print_upd() {
	if (!checkacssespermastion(8)) {
		showacssesmassge();
		return;
	}
	vector<info>vx = read_file();
	vector<info>vxx = UPD(vx);
	vector<info>vxxx = save_info(vxx);

}
vector<user> upd_u(vector<user>& vx) {
	string ch;
	char number1;
	short sum = 0;
	string name = reserach_user();
	for (user& us : vx) {
		if (us.name_u == name) {
			print_info_user(name, us);
			cout << "do you want to upd this user : ";
			cin >> ch;
			if (ch == "Y" || ch == "y") {
				cout << "please enter the password ?";
				cin >> us.password;
			
				cout << endl;
				cout << "do want to give him full exsist ? y/n ?";
				cin >> ch;
				if (ch == "y" || ch == "Y") {
					us.pwers = -1;
				}
				else {
					cout << "\n show client list ? y/n ?";
					cin >> number1;
					if (number1 == 'y' || number1 == 'Y') {
						sum += 1;
					}
					cout << "\n add new cleint ?y/n?";
					cin >> number1;
					if (number1 == 'y' || number1 == 'Y') {
						sum += 2;
					}
					cout << "\n delete client ? y/n?";
					cin >> number1;
					if (number1 == 'y' || number1 == 'Y') {

						sum += 4;
					}
					cout << "\n upd clients ? y/n ?";
					cin >> number1;

					if (number1 == 'y' || number1 == 'Y') {
						sum += 8;
					}
					cout << "\n find clients ? y/n ?";
					cin >> number1;

					if (number1 == 'y' || number1 == 'Y') {
						sum += 16;
					}
					cout << "\n transaction ? y/n? ";
					cin >> number1;

					if (number1 == 'y' || number1 == 'Y') {
						sum += 32;
					}
					cout << " \n mange ? y/n ?";
					cin >> number1;
					if (number1 == 'y' || number1 == 'Y') {
						sum += 64;
					}
					us.pwers = sum;
				}
			}
			
		}
	}
	return vx;
}
void print_upd_user() {
	vector<user>vx = read_file_to_user();
	vector<user>vxx = upd_u(vx);
	vector<user>vxxx = save_info_user(vxx);
}
void print_find(vector<info>& vx) {
	if (!checkacssespermastion(16)) {
		showacssesmassge();
		return;
	}
	string s1 = reserach();
	for (info c : vx) {
		if (c.number == s1) {

			cout << "Account number :" << c.number << endl;
			cout << "Pincode :" << c.pincode << endl;
			cout << "Name :" << c.name << endl;
			cout << "Phone :" << c.phone << endl;
			cout << "Account balanc :" << c.account_balance;

			
		}
	}
}
void print_find_user() {
	vector<user>vx = read_file_to_user();
	string name = reserach_user();
	bool found = false;
	for (user us : vx) {
		if (print_info_user(name,us)) {
			found = true;
			break;
		}
	}
	if (!found) {
		cout << "the user " << name << "not found";
	}
}
vector<info>Desposit() {
	vector<info>vx = read_file();
	string s1 = reserach();
	short s2;
	char s3;
	for (info& c : vx) {
		if (print_info(s1, c) == 1) {
			cout << "Please enter the deposit amount :";
			cin >> s2;
			cout << "Are you Sure y/n:";
			cin >> s3;
			if (s3 == 'Y' || s3 == 'y') {
				c.account_balance = c.account_balance + s2;
				cout << "the new balance is :" << c.account_balance << endl;
				break;
			}
		}
	}
	return vx;
}
vector<info>Withdrow() {
	vector<info>vx = read_file();
	string s1 = reserach();
	int s2;
	char s3;
	for (info& c : vx) {
		if (print_info(s1, c) == 1) {
			cout << "Please enter the Withdrow amount :";
			cin >> s2;

			while (s2 > c.account_balance) {
				cout << "Amount Exceeds the balance,you can withdrow up to:" << c.account_balance << endl;
				cout << "Please enter anathor amount : ";
				cin >> s2;
			}
			cout << "Are you Sure y/n:";
			cin >> s3;
			if (s3 == 'Y' || s3 == 'y') {
				c.account_balance = c.account_balance - s2;
				cout << "the new balance is :" << c.account_balance << endl;
				break;
			}

		}
	}
	return vx;
}
void total_balance() {
	vector<info>vx = read_file();
	short sum = 0;
	cout << "\t\t\tBalnces list (" << vx.size() << ") Client(s).\n";
	cout << "==========================================================================================\n";
	cout << left << setw(10) << "| Account number ";
	cout << left << setw(20) << "| name ";
	cout << left << setw(30) << "| Account number ";
	cout << "\n==========================================================================================\n";
	for (info& c : vx) {
		cout << left << "| " << setw(15) << c.number << "| " << setw(18) << c.name << "| " << setw(30) << c.account_balance << endl;
		sum += c.account_balance;
	}
	cout << "\n===========================================================================================\n";
	cout << endl;
	cout << "\t\tTotal balance " << sum;
}
void print_the_info();
void screen_mange_user() {
	short num = 0;
	do {
		system("cls");
		cout << "==================================================\n";
		cout << "\t[1] list user.\n";
		cout << "\t[2] Add New User.\n";
		cout << "\t[3] Delete user.\n";
		cout << "\t[4] Upd user.\n";
		cout << "\t[5] Find user.\n";
		cout << "\t[6] main minue.\n";
		cout << "===================================================\n";
		cout << "choose what to you want to do :[1 to 6]\n";
		cin >> (num);
		switch (num) {

		case 1: {
			system("cls");
			show_user_list();
			cout << "\npress any key to go back to the main menue...";
			system("pause>1");
			break;
		}
		case 2:
		{
			system("cls");
			add_new_user();
			cout << "\npress any key to go back to the main menue...";
			system("pause>1");
			break;
		}
		case 3:
		{
			system("cls");
			string name;
			vector<user>vx = read_file_to_user();
			cout << "please enter the name of user :";
			cin >> name;
			fun_od_delete_user(name, vx);
			cout << "\npress any key to go back to the main menue...";
			system("pause>1");
			break;
		}
		case 4:
		{
			system("cls");
			print_upd_user();
			cout << "\npress any key to go back to the main menue...";
			system("pause>1");
			break;
		}
		case 5: {
			system("cls");
			print_find_user();
			cout << "\npress any key to go back to the main menue...";
			system("pause>1");
			break;
		}
		case 6: {
			system("cls");
	
			
			break;
		}
		}

	} while (num != 6);


}
void print_the_info() {
	short s1 = 0;

	do {
		system("cls");
		cout << "----------------------------------------------------------------------------\n";
		cout << "____________________________________________________________________________\n";
		cout << "\t\t\tMain Menue List \n";
		cout << "----------------------------------------------------------------------------\n";
		cout << "____________________________________________________________________________\n";
		cout << "[1] Show Client List. \n";
		cout << "[2] Add New Client. \n";
		cout << "[3]  Delete Client. \n";
		cout << "[4] Update Client Info.\n";
		cout << "[5] Find Client Info.\n";
		cout << "[6] transaction\n";
		cout << "[7] mange user \n";
		cout << "[8] Exit.\n";
		cout << "_____________________________________________________________________________\n";
		cout << "Please enter from 1 to 7 :";
		cin >> s1;
		switch (s1)
		{

		case 1: {
			system("cls");
			show_client_list();
			cout << "press any key to go back to the main menue..."; system("pause> 0");
			break;
		}

		case 2: {
			system("cls");
			add_new_client();
			cout << "press any key to go back to the main menue..."; system("pause> 0");
			break;
		}

		case 3: {
			system("cls");
			if (!checkacssespermastion(4)) {
				system("cls");
				showacssesmassge();
				system("pause>0");
				break;
			}
			vector < info>vx = read_file();
			string s2;
			cout << "\nlease enter the account number:\t";
			cin >> s2;
			fun_of_delet(s2, vx);
			cout << "\npress any key to go back to the main menue...";
			system("pause>0");
			break;
		}

		case  4: {
			system("cls");
			print_upd();
			cout << "\npress any key to go back to the main menue...";
			system("pause>0");
			break;
		}

		case 5: {
			system("cls");
			vector < info>vx = read_file();
			print_find(vx);
			cout << "\npress any key to go back to the main menue...";
			system("pause>0");
			break;
		}
		case 6: {
			if (!checkacssespermastion(32)) {

				system("cls");
				showacssesmassge();
				system("pause>0");
				break;
			}
			short s2;
			do {
				
				system("cls");
				cout << "\n_________________________________________________\n";
				cout << "\tTransaction Main Screen.";
				cout << "\n_________________________________________________\n";
				cout << "\t[1] Deposit\n";
				cout << "\t[2] Withdrow\n";
				cout << "\t[3]Total balance\n";
				cout << "\t[4]Main Menue\n";
				cout << "Please enter from 1 to 4 :";

				cin >> s2;
				if (s2 == 1) {
					system("cls");
					vector<info>vx = Desposit();
					vector<info>vxx = save_info(vx);
					cout << "\n_________________________________________________\n";
					
					cout << "\npress any key to go back to the main menue...";
					system("pause>1");
				}
				if (s2 == 2) {
					system("cls");
					vector<info>vx = Withdrow();
					vector<info>vxx = save_info(vx);
					cout << "\n_________________________________________________\n";
					
					cout << "\npress any key to go back to the main menue...";
					system("pause>1");
				}
				if (s2 == 3) {
					system("cls");
					total_balance();
					
					cout << "\npress any key to go back to the main menue...";
					system("pause>1");
				}
			} while (s2 != 4);

			if (s2 == 4) {
				system("cls");
				show_client_list();
				
				cout << "press any key to go back to the main menue..."; system("pause> 1");
			}

		}
		case 7: {
			if (!checkacssespermastion(64)) {
				system("cls");
				showacssesmassge();
				system("pause> 1");
				break;
			}
			system("cls");
			screen_mange_user();
			break;
			cout << "press any key to go back to the main menue..."; system("pause> 1");
			
		}

		case 8: {
			system("cls");
			cout << "\n-------------------------------------\n";
			cout << "_____________________________________\n";
			cout << "\tPrograme Ends.";
			cout << "\n-------------------------------------\n";
			cout << "_____________________________________\n";
			break;
		 
		}
}

	} while (s1 != 8);
}

void login_secreen() {
	string name;
	short number;
	user us;
	cout << "-----------------------------------------------------------------\n\n";
	cout << "\t login secreen\n";
	cout << "_________________________________________________________________\n\n";
	cout << "please enter user name : ";
	cin >> name;
	cout << "please enter user password : ";
	cin >> number;
	vector<user> vx = read_file_to_user();
	while (find_user(name, vx, us) != 1||correct_pa(number,vx,us)!=1) {
		system("cls");
		cout << "invalide username/password !\n";
		cout << "please enter the user name : ";
		cin >> name;
		cout << "please enter the password : ";
		cin >> number;
	}
	currentuser = us;
	print_the_info();
	

}
int main() {
	login_secreen();
	return 0;
}
