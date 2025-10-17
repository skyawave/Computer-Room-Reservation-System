#pragma once
#include<iostream>
using namespace std;
#include"globalfile.h"
#include<map>
#include<fstream>
class orderfile {
public:
	orderfile();
	void updateorder();
	map<int, map<string, string>> m_orderdata;
	int m_size=0;
};