#include<iostream>
using namespace std;
#include"manager.h"
#include<fstream>
#include"globalfile.h"
#include<algorithm>
#include"computerroom.h"
manager::manager() {

}
manager::manager(string name, string pwd) {
	m_name = name;
	m_pwd = pwd;
	initvector();
	ifstream ifs;
	ifs.open(COMPUTER_FILE, ios::in);
	computerroom c;
	while (ifs >> c.m_comid && ifs >> c.m_maxnum) {
		vcom.push_back(c);
	}
	cout << "当前机房数量为: " << vcom.size() << endl;
	ifs.close();
}
void managermenu(identity * &m) {
	while (true) {
		m->openmenu();
		manager* man = (manager*)m;
		int select = 0;
		cin >> select;
		if (select == 1) {
			//cout << "添加账号" << endl;
			man->addperson();
		}
		else if (select == 2) {
			//cout << "查看账号" << endl;
			man->showperson();
		}
		else if (select == 3) {
			//cout << "查看机房" << endl;
			man->showcomputer();
		}
		else if (select == 4) {
			//cout << "清空预约" << endl;
			man->cleanfile();
		}
		else {
			delete m;
			cout << "注销成功" << endl;
			system("pause");
			system("cls");
			return;
		}
	}
}
void manager::addperson() {
	cout << "请输入要添加的类型" << endl;
	cout << "1.添加学生" << endl;
	cout << "2.添加老师" << endl;
	ofstream ofs;
	string filename;
	string tip;
	string errortip;
	int select = 0;
	cin >> select;
	if (select == 1) {
		filename = STUDENT_FILE;
		tip = "请输入学号： ";
		errortip = "学号有误，请重新输入";
	}
	else if (select == 2) {
		filename = TEACHER_FILE;
		tip = "请输入职工号： ";
		errortip = "职工号有误，请重新输入";
	}
	ofs.open(filename, ios::out | ios::app);
	int id;
	string name;
	string pwd;
	while (true) {
		cout << tip << endl;
		cin >> id;
		if (checkrepeat(id, select)) {
			cout << errortip << endl;
		}
		else {
			break;
		}
	}
	cout << "请输入姓名" << endl;
	cin >> name;
	cout << "请输入密码" << endl;
	cin >> pwd;
	ofs << id << " " << name << " " << pwd<<" ";
	cout << "添加成功" << endl;
	system("pause");
	system("cls");
	ofs.close();
	initvector();
}
void manager::openmenu() {
	cout<< "欢迎管理员：" <<m_name<< "登录！" << endl;
	cout<< "\t\t ---------------------------------\n";
	cout<< "\t\t|                                |\n";
	cout<< "\t\t|          1.添加账号            |\n";
	cout<< "\t\t|                                |\n";
	cout<< "\t\t|          2.查看账号            |\n";
	cout<< "\t\t|                                |\n";
	cout<< "\t\t|          3.查看机房            |\n";
	cout<< "\t\t|                                |\n";
	cout<< "\t\t|          4.清空预约            |\n";
	cout<< "\t\t|                                |\n";
	cout<< "\t\t|          0.注销登录            |\n";
	cout<< "\t\t|                                |\n";
	cout<< "\t\t ---------------------------------\n";
	cout<< "请选择您的操作： "<< endl;
}
void printstudent(student& s) {
	cout << "学号：" << s.m_id << " " << "姓名：" << s.m_name << " " << "密码：" << s.m_pwd << endl;

}
void printteacher(teacher& t) {
	cout << "学号：" << t.m_empid << " " << "姓名：" << t.m_name << " " << "密码：" << t.m_pwd << endl;
}
void manager::showperson() {
	cout << "请选择查看内容" << endl;
	cout << "1.查看所有学生" << endl;
	cout << "2.查看所有老师" << endl;
	int select = 0;
	cin >> select;
	if (select == 1) {
		cout << "所有学生信息如下" << endl;
		for_each(vstu.begin(), vstu.end(), printstudent);
	}
	else {
		cout << "所有老师信息如下" << endl;
		for_each(vtea.begin(), vtea.end(), printteacher);
	}
	system("pause");
	system("cls");
}
void manager::showcomputer() {
	cout << "机房信息显示如下" << endl;
	for (vector<computerroom>::iterator it =vcom.begin(); it != vcom.end(); it++)
	{
		cout << "机房编号：" << it->m_comid <<"  "<<"机房人数：" << it->m_maxnum << endl;
	}
	system("pause");
	system("cls");
}
void manager::cleanfile() {
	ofstream ofs;
	ofs.open(ORDER_FILE, ios::trunc);
	ofs.close();
	cout << "清空成功!" << endl;
	system("pause");
	system("cls");
}
void manager::initvector() {
	ifstream ifs;
	ifs.open(STUDENT_FILE, ios::in);
	if (!ifs.is_open()) {
		cout << "文件不存在" << endl;
		return;
	}
	vstu.clear();
	vtea.clear();
	student s;
	teacher t;
	while (ifs >> s.m_id &&ifs>> s.m_name &&ifs>> s.m_pwd) {
		vstu.push_back(s);
	}
	cout << "当前学生人数为：" << vstu.size() << endl;
	ifs.close();
	ifs.open(TEACHER_FILE, ios::in);
	if (!ifs.is_open()) {
		cout << "文件不存在" << endl;
		return;
	}
	while (ifs >> t.m_empid &&ifs>> t.m_name &&ifs>> t.m_pwd) {
		vtea.push_back(t);
	}
	cout << "当前教师数量为：" << vtea.size() << endl;
	ifs.close();
}
bool manager::checkrepeat(int id, int type) {
	if (type == 1) {
		for (vector<student>::iterator it = vstu.begin(); it != vstu.end(); it++) {
			if (it->m_id == id) {
				return true;
			}
		}
	}
	else if (type == 2) {
		for (vector<teacher>::iterator it = vtea.begin(); it != vtea.end(); it++) {
			if (it->m_empid == id) {
				return true;
			}
		}
	}
	return false;
}