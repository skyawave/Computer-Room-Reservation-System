#include<iostream>
#include<fstream>
#include"globalfile.h"
#include"student.h"
#include"teacher.h"
#include"manager.h"
using namespace std;
void loginin(string filename, int type) {
	identity* person = NULL;
	ifstream ifs;
	ifs.open(filename, ios::in);
	if (!ifs.is_open()) {
		cout << "文件不存在" << endl;
		ifs.close();
		return;
	}
	int id = 0;
	string name;
	string pwd;
	if (type == 1) {
		cout << "请输入学号" << endl;
		cin >> id;
	}
	else if (type == 2) {
		cout << "请输入职工号" << endl;
		cin >> id;
	}
	cout << "请输入姓名" << endl;
	cin >> name;
	cout << "请输入密码" << endl;
	cin >> pwd;
	if (type == 1) {
		int fid;
		string fname;
		string fpwd;
		while (ifs >> fid && ifs >> fname && ifs >> fpwd) {
			if (fid == id && fname == name && fpwd == pwd) {
				cout << "学生验证登录成功" << endl;
				system("pause");
				system("cls");
				person = new student(id, name, pwd);
				studentmenu(person);
				return;
			}
		}
	}
	else if (type == 2) {
		int fid;
		string fname;
		string fpwd;
		while (ifs >> fid && ifs >> fname && ifs >> fpwd) {
			if (fid == id && fname == name && fpwd == pwd) {
				cout << "教师验证登录成功" << endl;
				system("pause");
				system("cls");
				person = new teacher(id, name, pwd);
				teachermenu(person);
				return;
			}
		}

	}
	else if (type == 3) {
		string fname;
		string fpwd;
		while (ifs >> fname && ifs >> fpwd) {
			if (fname == name && fpwd == pwd) {
				cout << "验证登录成功" << endl;
				system("pause");
				system("cls");
				person = new manager(name, pwd);
				managermenu(person);
				return;
			}
		}
	}
	cout << "验证登陆失败" << endl;
	system("pause");
	system("cls");
	return;
}

int main(){
	int select = 0;
	while (true) {
		cout<< "======================  欢迎来到传智播客机房预约系统  =====================" <<endl;
		cout<<endl<< "请输入您的身份" << endl;
		cout<< "\t\t -------------------------------\n";
		cout<< "\t\t|                               |\n";
		cout<< "\t\t|          1.学生代表           |\n";
		cout<< "\t\t|                               |\n";
		cout<< "\t\t|          2.老    师           |\n";
		cout<< "\t\t|                               |\n";
		cout<< "\t\t|          3.管 理 员           |\n";
		cout<< "\t\t|                               |\n";
		cout<< "\t\t|          0.退    出           |\n";
		cout<< "\t\t|                               |\n";
		cout<< "\t\t -------------------------------\n";
		cout<< "输入您的选择: ";
		cin >> select;
		switch (select) {
		case 1:
			loginin(STUDENT_FILE, 1);
			break;
		case 2:
			loginin(TEACHER_FILE, 2);
			break;
		case 3:
			loginin(ADMIN_FILE, 3);
			break;
		case 0:
		{
			cout << "欢迎下次使用" << endl;
			system("pause");
			system("cls");
			return 0;
		}
			
		default:
		{
			cout << "输入有误，请重新输入" << endl;
			system("pause");
			system("cls");
			break;
		}
		}
	}

	system("pause");
	return 0;
}