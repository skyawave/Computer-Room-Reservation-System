#pragma once
#include<iostream>
using namespace std;
#include"identity.h"
#include<vector>
#include"student.h"
#include"teacher.h"
#include"computerroom.h"
class manager :public identity {
public:
	manager();
	manager(string name, string pwd);
	virtual void openmenu();
	void addperson();
	void showperson();
	void showcomputer();
	void cleanfile();
	void initvector();
	bool checkrepeat(int id,int type);
	string m_name;
	string m_pwd;
	vector<student> vstu;
	vector<teacher> vtea;
	vector<computerroom> vcom;
};
void managermenu(identity*& manager);
void printstudent(student& s);
void printteacher(teacher& t);

