#pragma once
#include<iostream>
#include"identity.h"
#include"computerroom.h"
#include<fstream>
#include<vector>
#include"globalfile.h"
#include"orderfile.h"
using namespace std;
class student :public identity {
public:
	student();
	student(int id, string name, string pwd);
	virtual void openmenu();
	void applyorder();
	void showmyapply();
	void showallapply();
	void cancelapply();
	int m_id;
	vector<computerroom> vcom;
};
void studentmenu(identity*& s);