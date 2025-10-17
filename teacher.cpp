#include<iostream>
using namespace std;
#include"teacher.h"
teacher::teacher() {

}
teacher::teacher(int empid, string name, string pwd) {

}
void teachermenu(identity* & t) {
	while (true) {
		t->openmenu();
		teacher* tea = (teacher*)t;
		int select = 0;
		cin >> select;
		if (select == 1) {
			tea->showallorder();
			
		}
		else if (select == 2) {
			tea->validorder();
	
		}
		else {
			delete tea;
			cout <<"注销成功" << endl;
			system("pause");
			system("cls");
			return;
		}

	}

}
void teacher::openmenu() {
	cout<< "欢迎教师：" <<m_name<< "登录！" << endl;
	cout << "\t\t ----------------------------------\n";
	cout << "\t\t|                                  |\n";
	cout << "\t\t|          1.查看所有预约          |\n";
	cout << "\t\t|                                  |\n";
	cout << "\t\t|          2.审核预约              |\n";
	cout << "\t\t|                                  |\n";
	cout << "\t\t|          0.注销登录              |\n";
	cout << "\t\t|                                  |\n";
	cout << "\t\t ----------------------------------\n";
	cout << "请选择您的操作： " << endl;
}
void teacher::showallorder() {
	orderfile of;
	if (of.m_size == 0) {
		cout << "预约为空" << endl;
		system("pause");
		system("cls");
		return;
	}
	for (int i = 0; i < of.m_size; i++) {
		cout << i + 1 << ".";
		cout << "预约时期：周" << of.m_orderdata[i]["data"];
		cout << "时段：" << (of.m_orderdata[i]["intval"] == "1" ? "上午" : "下午");
		cout << "学号：" << of.m_orderdata[i]["stuid"];
		cout << "姓名：" << of.m_orderdata[i]["stuname"];
		cout << "机房：" << of.m_orderdata[i]["roomid"];
		string status = "状态：";
		if (of.m_orderdata[i]["status"] == "1") {
			status += "预约审核中";
		}
		else if (of.m_orderdata[i]["status"] == "2") {
			status += "预约成功";
		}
		else if (of.m_orderdata[i]["status"] == "-1") {
			status += "预约失败";
		}
		else {
			status += "预约已取消";
		}
		cout << status << endl;
	}
	system("pause");
	system("cls");
}
void teacher::validorder() {
	orderfile of;
	if (of.m_size == 0) {
		cout << "文件记录为空" << endl;
		system("pause");
		system("cls");
		return;
	}
	cout << "审核中或预约成功的预约可以取消" << endl;
	vector<int> v;
	int index = 1;
	for (int i = 0; i < of.m_size; i++) {
		
			if (of.m_orderdata[i]["status"] == "1" ){
				cout << index++ << ".";
				cout << "预约时期：周" << of.m_orderdata[i]["data"];
				cout << "时段：" << (of.m_orderdata[i]["intval"] == "1" ? "上午" : "下午");
				cout << "学号：" << of.m_orderdata[i]["stuid"];
				cout << "姓名：" << of.m_orderdata[i]["stuname"];
				cout << "机房：" << of.m_orderdata[i]["roomid"];
				string status = "状态：";
				if (of.m_orderdata[i]["status"] == "1") {
					status += "预约审核中";
				}
				else if (of.m_orderdata[i]["status"] == "2") {
					status += "预约成功";
				}
				cout << status << endl;
				v.push_back(i);
			}
		
	}
	cout << "请输入审核的预约记录,0代表返回" << endl;
	int select = 0;
	int ret = 0;
	while (true) {
		cin >> select;
		if (select >= 0 && select <=v.size()) {
			if (select == 0) {
				cout << "返回成功" << endl;
			}
			else {
				cout << "请输入审核的结果" << endl;
				cout << "1.审核通过" << endl;
				cout << "2.审核未通过" << endl;
				cin >> ret;
				if (select == 1) {
					of.m_orderdata[v[select - 1]]["status"] = "2";
				}
				else {
					of.m_orderdata[v[select - 1]]["status"] = "-1";
				}
				of.updateorder();
				cout << "审核完毕" << endl;
				break;
			}
		}
			cout << "输入有误，请重新输入" << endl;
	}
	system("pause");
	system("cls");
}

