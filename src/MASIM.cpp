#include "Scheduler.h"
#include <filesystem>
namespace fs = std::filesystem;

int main()
{
	fs::path dir = "Formal";
	if (!fs::exists(dir))
		fs::create_directory(dir);
	srand((unsigned)time(NULL));
	ifstream fin;
	fin.open("benchmarks.txt", ios::in);
	string strBench, strLine;
	int nArrayRow;
	istringstream sstream;
	bool bOK = true;
	while (getline(fin, strLine))
	{
		sstream.clear();
		sstream.str(strLine);
		sstream >> strBench >> nArrayRow;
		Scheduler MyScheduler;
		MyScheduler.m_netlist.ReadFromFile("Benchmark\\" + strBench);  //XMG netlist (.v / .bliff / .aig)
		size_t pos = strBench.find('.');
		if (pos != std::string::npos)
			strBench = strBench.substr(0, pos);
		MyScheduler.m_netlist.m_strBench = strBench;
		cout << strBench << ", #Node = " << MyScheduler.m_netlist.m_vecNode.size() << ", #PI = " << MyScheduler.m_netlist.m_nNumPI << ", #PO = " << MyScheduler.m_netlist.m_vecnPOIndex.size() << "\n";
		if (MyScheduler.m_netlist.m_vecNode.size() == 0)
		{
			cout << "Error when reading benchmark!\n";
			continue;
		}
		MyScheduler.m_netlist.m_nArrayRow = nArrayRow;
		MyScheduler.m_netlist.m_nNumArray = 32;
		string strSched = strBench + "_tmp.txt";
		clock_t tStart = clock();
		
		MyScheduler.CRScheduleMult();
		int nImproveIter = 0;
		while (MyScheduler.FurImproveMult())
		{
			//cout << "Improve" << MyScheduler.m_nBestCopy << "\n";
			nImproveIter++;
		}
		
		MyScheduler.m_bestNet.PrintCurrentInstr();
		
		MyScheduler.m_bestNet = MyScheduler.m_netlist;
		if (MyScheduler.CheckMultiArrayResultSimp(MyScheduler.m_bestNet, strSched))
			cout << "Checked OK\n";
		else
		{
			cout << "ERROR!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
			bOK = false;
		}
		double dTime = (clock() - tStart) / (double) CLOCKS_PER_SEC;
		cout << "#NumArray = " << MyScheduler.m_bestNet.m_nNumArray << ", #CrossArray = " << MyScheduler.m_bestNet.m_nCrossArray<<", #CrossMat = "<< MyScheduler.m_bestNet.m_nCrossMat << "\n";
		fs::path filepath = strSched;
		if (fs::exists(filepath))
			fs::remove(filepath);
		cout << "-----------------------------------------------\n\n";
	}
	if (bOK)
		cout << "Everything OK\n";
	getchar();
	fin.close();
	return 0;
}