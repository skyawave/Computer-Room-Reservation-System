#include<iostream>
using namespace std;
#include"orderfile.h"
orderfile::orderfile() {

	ifstream ifs;
	ifs.open(ORDER_FILE, ios::in);
	string data;
	string intval;
	string stuid;
	string stuname;
	string roomid;
	string status;
	m_size = 0;
	string key;
	string value;
	map<string, string> m;
	while (ifs >> data && ifs >> intval && ifs >> stuid && ifs >> stuname && ifs >> roomid && ifs >> status) {
		int pos = data.find(":");
		if (pos != -1) {
			key = data.substr(0, pos);
			value = data.substr(pos + 1, data.size() - 1 - pos);
			m.insert(make_pair(key, value));
		}
		 pos = intval.find(":");
		if (pos != -1) {
			key = intval.substr(0, pos);
			value = intval.substr(pos + 1, intval.size() - 1 - pos);
			m.insert(make_pair(key, value));
		}
		 pos = stuid.find(":");
		if (pos != -1) {
			key = stuid.substr(0, pos);
			value = stuid.substr(pos + 1, stuid.size() - 1 - pos);
			m.insert(make_pair(key, value));
		}
		 pos = stuname.find(":");
		if (pos != -1) {
			key = stuname.substr(0, pos);
			value = stuname.substr(pos + 1, stuname.size() - 1 - pos);
			m.insert(make_pair(key, value));
		}
		 pos = roomid.find(":");
		if (pos != -1) {
			key = roomid.substr(0, pos);
			value = roomid.substr(pos + 1, roomid.size() - 1 - pos);
			m.insert(make_pair(key, value));
		}
		 pos = status.find(":");
		if (pos != -1) {
			key = status.substr(0, pos);
			value = status.substr(pos + 1, status.size() - 1 - pos);
			m.insert(make_pair(key, value));
		}
		m_orderdata.insert(make_pair(m_size,m));
		m_size++;
		m.clear();
	}
	
	ifs.close();
}
void orderfile::updateorder() {
	if (m_size == 0)
	{
		return;
	}
	ofstream ofs;
	ofs.open(ORDER_FILE, ios::out | ios::trunc);
	for (int i = 0; i < m_size; i++)
	{
		ofs << "data:" << m_orderdata[i]["data"] << " ";
		ofs << "intval:" << m_orderdata[i]["intval"] << " ";
		ofs << "stuid:" << m_orderdata[i]["stuid"] << " ";
		ofs << "stuname:" << m_orderdata[i]["stuname"] << " ";
		ofs << "roomid:" << m_orderdata[i]["roomid"] << " ";
		ofs << "status:" << m_orderdata[i]["status"] << endl;
	}
	ofs.close();
}