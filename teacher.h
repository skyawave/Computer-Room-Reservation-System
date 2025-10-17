#pragma once
#include<iostream>
#include"identity.h"
#include"orderfile.h"
#include<vector>
#define _CRT_SECURE_NO_WARNINGS
using namespace std;
class teacher :public identity {
public:
	teacher();
	teacher(int empid, string name, string pwd);
	virtual void openmenu();
	void showallorder();
	void validorder();
	int m_empid;
};
void teachermenu(identity *&t);