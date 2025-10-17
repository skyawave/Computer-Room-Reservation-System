#include<iostream>
using namespace std;
#include"student.h"


student::student() {

}
student::student(int id, string name, string pwd) {
	m_id = id;
	m_name = name;
	m_pwd = pwd;
	ifstream ifs;
	ifs.open(COMPUTER_FILE, ios::in);
	computerroom c;
	while (ifs >> c.m_comid && ifs >> c.m_maxnum) {
		vcom.push_back(c);
	}
	ifs.close();
}
void studentmenu(identity*& s) {
	while (true) {
		s->openmenu();
		student* stu = (student*)s;
		int select = 0;
		cin >> select;
		if (select == 1) {
			stu->applyorder();
		}
		else if (select == 2) {
			stu->showmyapply();
		}
		else if (select == 3) {
			stu->showallapply();
		}
		else if (select == 4) {
			stu->cancelapply();
		}
		else {
			delete s;
			cout << "注销成功" << endl;
			system("pause");
			system("cls");
			return;
		}
	}

}
void student::openmenu() {
	cout << "欢迎学生代表：" <<m_name<<  "登录！" << endl;
	cout << "\t\t ----------------------------------\n";
	cout << "\t\t|                                  |\n";
	cout << "\t\t|          1.申请预约              |\n";
	cout << "\t\t|                                  |\n";
	cout << "\t\t|          2.查看我的预约          |\n";
	cout << "\t\t|                                  |\n";
	cout << "\t\t|          3.查看所有预约          |\n";
	cout << "\t\t|                                  |\n";
	cout << "\t\t|          4.取消预约              |\n";
	cout << "\t\t|                                  |\n";
	cout << "\t\t|          0.注销登录              |\n";
	cout << "\t\t|                                  |\n";
	cout << "\t\t ----------------------------------\n";
	cout << "请选择您的操作： " << endl;
}
void student::applyorder() {
	cout << "机房开发时间为周一到周五" << endl;
	cout << "请输入申请预约的时间" << endl;
	cout << "1.周一" << endl;
	cout << "2.周二" << endl;
	cout << "3.周三" << endl;
	cout << "4.周四" << endl;
	cout << "5.周五" << endl;
	int data = 0;
	int intval = 0;
	int room = 0;
	while (true) {
		cin >> data;
		if (data >= 1 && data <= 5)
		{
			break;
		}
		else {
			cout << "输入有误，请重新输入" << endl;
		}
	}
	cout << "请输入申请预约的时间" << endl;
	cout << "1.上午" << endl;
	cout << "2.下午" << endl;
	while (true){
		cin >> intval;
		if (intval >= 1 && intval <= 2) {
			break;
		}
		else {
			cout << "输入有误，请重新输入" << endl;
		}
	}
	cout << "请选择机房" << endl;
	cout << "1号机房容量：" << vcom[0].m_maxnum << endl;
	cout << "2号机房容量：" << vcom[1].m_maxnum << endl;
	cout << "3号机房容量：" << vcom[2].m_maxnum<< endl;
	while (true) {
		cin >> room;
		if (room >= 1 && room <= 3) {
			break;
		}
		else {
			cout << "输入有误，请重新输入" << endl;
		}
	}
	cout << "预约成功，审核中" << endl;
	ofstream ofs;
	ofs.open(ORDER_FILE, ios::app);
	ofs << "data:" << data << " ";
	ofs << "intval:" << intval << " ";
	ofs << "stuid:" << m_id << " ";
	ofs << "stuname:" << m_name << " ";
	ofs << "roomid:" << room << " ";
	ofs << "status:" << "1" << endl;
	ofs.close();
	system("pause");
	system("cls");
}
void student::showmyapply() {
	orderfile of;
	if (of.m_size == 0) {
		cout << "预约为空" << endl;
		system("pause");
		system("cls");
		return;
	}
	for (int i = 0; i < of.m_size; i++) {
		if (atoi(of.m_orderdata[i]["stuid"].c_str()) == m_id) {
			cout << i + 1 << ".";
			cout << "预约时期：周" << of.m_orderdata[i]["data"];
			cout << "时段：" << (of.m_orderdata[i]["intval"] == "1" ? "上午" : "下午");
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

	}
	system("pause");
	system("cls");
}
void student::showallapply() {
	orderfile of;
	if (of.m_size == 0) {
		cout << "预约为空" << endl;
		system("pause");
		system("cls");
		return;
	}
	for (int i = 0; i < of.m_size; i++) {
		cout << i + 1 << ".";
		cout << "预约时期：周" << of.m_orderdata[i]["data"] ;
		cout << "时段：" << (of.m_orderdata[i]["intval"] == "1" ? "上午" : "下午") ;
		cout << "学号：" << of.m_orderdata[i]["stuid"];
		cout << "姓名：" << of.m_orderdata[i]["stuname"] ;
		cout << "机房：" << of.m_orderdata[i]["roomid"] ;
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
void student::cancelapply() {
	orderfile of;
	if (of.m_size == 0) {
		cout << "文件记录为空" << endl;
		system("pause");
		system("cls");
		return;
	}
	cout << "审核中或预约成功的预约可以取消" << endl;
	vector<int> v;
	int index =1;
	for (int i = 0; i < of.m_size; i++) {
		if (atoi(of.m_orderdata[i]["stuid"].c_str()) == m_id) {
			if (of.m_orderdata[i]["status"] == "1" || of.m_orderdata[i]["status"] == "2") {
				cout << index++ << ".";
				cout << "预约时期：周" << of.m_orderdata[i]["data"] ;
				cout << "时段：" << (of.m_orderdata[i]["intval"] == "1" ? "上午" : "下午");
				cout << "学号：" << of.m_orderdata[i]["stuid"];
				cout << "姓名：" << of.m_orderdata[i]["stuname"] ;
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
	}
	cout << "请输入选择取消的预约,0代表返回" << endl;
	int select = 0;
	while (true) {
		cin >> select;
		if (select >= 0 && select <= v.size()) {
			if (select == 0) {
				cout << "返回成功" << endl;
				break;
			}
			else {
				of.m_orderdata[v[select - 1]]["status"] = "0";
				of.updateorder();
				cout << "预约取消成功" << endl;
			
				break;
			}
			
		}
		cout << "输入有误，请重新输入" << endl;
	}
	system("pause");
	system("cls");
}