#pragma once
#include <iostream>
#include <time.h>
#include <vector>
#include <map>
#include <queue>
#include <set>
#include <sstream>
#include<string>
#include<fstream>
#include <cmath>
#include<stack>
#include <algorithm>
#include <random>
#include "mockturtle\mockturtle.hpp"
#include "lorina\aiger.hpp"

using namespace mockturtle;
using namespace std;

inline xmg_network Aig2Xmg(string strAigName)
{
	mockturtle::aig_network aig;
	lorina::read_aiger(strAigName, mockturtle::aiger_reader(aig));
	xmg_npn_resynthesis resyn;
	exact_library<xmg_network, xmg_npn_resynthesis> lib(resyn);
	map_params ps;
	ps.skip_delay_round = true;
	ps.required_time = numeric_limits<double>::max();
	xmg_network xmg = mockturtle::map(aig, lib, ps);

	functional_reduction(xmg);
	xmg = cleanup_dangling(xmg);

	if (strAigName == "bench\\sqrt.aig")
		return xmg;

	depth_view xmg_depth{ xmg };
	fanout_view xmg_fanout{ xmg_depth };
	xmg_resubstitution(xmg_fanout);
	xmg_network xmg_res = xmg_fanout;
	xmg_res = cleanup_dangling(xmg);
	if (xmg_res.size() < xmg.size())
		xmg = xmg_res;

	return xmg;
}

inline xmg_network Bliff2Xmg(string strBliffName)
{
	cover_network cover;
	lorina::read_blif(strBliffName, blif_reader(cover));
	aig_network aig;
	convert_cover_to_graph(aig, cover);

	xmg_npn_resynthesis resyn;
	exact_library<xmg_network, xmg_npn_resynthesis> lib(resyn);

	map_params ps;
	ps.skip_delay_round = true;
	ps.required_time = numeric_limits<double>::max();
	xmg_network xmg = mockturtle::map(aig, lib, ps);
	functional_reduction(xmg);
	xmg = cleanup_dangling(xmg);

	depth_view xmg_depth{ xmg };
	fanout_view xmg_fanout{ xmg_depth };
	xmg_resubstitution(xmg_fanout);
	xmg_network xmg_res = xmg_fanout;
	xmg_res = cleanup_dangling(xmg);
	if (xmg_res.size() < xmg.size())
		xmg = xmg_res;

	return xmg;
}

inline bool IsInVector(int n, vector<int>& vecn)
{//whether n is in vecn
	for (int i = 0; i < vecn.size(); i++)
	{
		if (vecn[i] == n)
			return true;
	}
	return false;
}

inline void Trim(string& s)
{//remove ' ' and '\\'
	s.erase(std::remove(s.begin(), s.end(), ' '), s.end());
	s.erase(std::remove(s.begin(), s.end(), '\\'), s.end());
}

inline string ExtractStr(string& s, string strLeft, string strRight)
{//extract substring from strLeft to strRight in s
	size_t left = s.find(strLeft);
	if (left == string::npos)
		return "";
	size_t right = s.find(strRight, left + strLeft.length());
	if (right == string::npos)
		return "";
	//cout << left << " " << right << "\n";
	string res = s.substr(left + strLeft.length(), right - left - strLeft.length());
	s.erase(left, right - left);
	return res;
}

inline bool SimulateCheck(xmg_network net1, xmg_network net2, int nRound = 100000)
{

	int nPI = net1.num_pis();
	int nPO = net1.num_pos();
	if (nPI != net2.num_pis() || nPO != net2.num_pos())
	{
		cout << "#PI/#PO do not match\n";
		return false;
	}
	std::vector<bool> vecIn(nPI);
	for (int i = 0; i < nRound; i++)
	{
		for (int k = 0; k < nPI; k++)
		{
			vecIn[k] = (bool)(rand() % 2);
			//cout << vecIn[k];
		}
		//cout << ": ";
		default_simulator<bool> sim1(vecIn);
		default_simulator<bool> sim2(vecIn);
		vector<bool> result1 = simulate<bool>(net1, sim1);
		vector<bool> result2 = simulate<bool>(net2, sim2);
		for (int k = 0; k < nPO; k++)
		{
			//cout << result1[k];
			if (result1[k] != result2[k])
			{
				cout << i << " round do not match\n";
				return false;
			}
		}
		//cout << "\n";
	}
	return true;
	/*
	default_simulator<kitty::dynamic_truth_table> sim1(net1.num_pis());
	const auto tts1 = simulate<kitty::dynamic_truth_table>(net1, sim1);
	default_simulator<kitty::dynamic_truth_table> sim2(net2.num_pis());
	const auto tts2 = simulate<kitty::dynamic_truth_table>(net2, sim2);

	//for (int i = 0; i < tts2.size(); i++)
		//cout << kitty::to_hex(tts2[i]) << "\n";

	net1.foreach_po([&](auto const&, auto i) {
		//cout << kitty::to_hex(tts1[i]) << "\n";
		if (kitty::to_hex(tts1[i]) != kitty::to_hex(tts2[i]))
			return false;
		});
	return true;
	*/
}