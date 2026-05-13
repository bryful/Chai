#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <cmath>
#include <math.h>
#include "chaiscript/chaiscript_stdlib.hpp"
#include "chaiscript/chaiscript.hpp"
#include "chaiscript/extras/math.hpp"
#include "chaiscript/extras/string_methods.hpp"

#include  "SimpleDxfWriter.h"


std::string to_upper(const std::string& s) {
	std::string result = s;
	std::transform(result.begin(), result.end(), result.begin(), ::toupper);
	return result;
}
std::string to_lower(const std::string& s) {
	std::string result = s;
	std::transform(result.begin(), result.end(), result.begin(), ::tolower);
	return result;
}
std::string to_hex_with_width(int i, int width) {
	std::stringstream ss;
	ss << std::hex << std::uppercase << std::setw(width) << std::setfill('0') << i;
	return ss.str();
}
double stringToNum(const std::string& t_str) {
	try {
		// "0x" または "0X" で始まる場合は16進数として処理
		if (t_str.find("0x") == 0 || t_str.find("0X") == 0) {
			// stollで16進数解析を行い、doubleにキャストして返す
			return static_cast<double>(std::stoll(t_str, nullptr, 16));
		}
		// それ以外は通常の数値（小数点含む）として解析
		return std::stod(t_str);
	}
	catch (...) {
		// 変換に失敗した場合は 0 を返す
		return 0.0;
	}
}
void to_dxf(const std::string& filename) {
	SimpleDxfWriter dxf;
	if (dxf.open(filename)) {

		// Pntを使った単一の線
		Pnt start = { 0, 0 };
		Pnt end = { 100, 100 };
		dxf.writeLine(start, end, "MainLines");

		// Pntを使った円
		Pnt center = { 50, 50 };
		dxf.writeCircle(center, 25.0, "Circles");

		// std::vectorを使ったポリライン
		std::vector<Pnt> path = { {0,0}, {20,10}, {40,0}, {60,10} };
		dxf.writePolyline(path, "Path");

		dxf.close();

	}
}
void usage(const char* program_name) {
	std::cerr << "Usage: " << program_name << " <script_file_or_expression>" << std::endl;
	std::cerr << "Example: " << program_name << " \"print(upper('hello world'))\"" << std::endl;
	std::cerr << "         " << program_name << " script.chai" << std::endl;
}
int main(int argc, char* argv[]) {
	if (argc < 2) {
		usage(argv[0]);
		return 1;
	}

	// 1. まずは空の状態で作成
	chaiscript::ChaiScript chai;
	auto mathlib = chaiscript::extras::math::bootstrap();
	chai.add(mathlib);
	auto stringmethods = chaiscript::extras::string_methods::bootstrap();
	chai.add(stringmethods);


	chai.add(chaiscript::var(3.14159265358979323846), "M_PI");
	//chai.add(chaiscript::fun([](double x) { return std::sin(x); }), "sin");
	//chai.add(chaiscript::fun([](double x) { return std::cos(x); }), "cos");
	//chai.add(chaiscript::fun([](double x) { return std::tan(x); }), "tan");
	//chai.add(chaiscript::fun([](double x) { return std::abs(x); }), "abs");
	chai.add(chaiscript::fun(&to_upper), "upper");
	chai.add(chaiscript::fun(&to_lower), "lower");
	// C++側で後置インクリメントを追加
	chai.add(chaiscript::fun([](int& i) { int ret = i; ++i; return ret; }), "inc");
	chai.add(chaiscript::fun([](int& i) { int ret = i; --i; return ret; }), "dec");

	chai.add(chaiscript::fun([](int i) { return to_hex_with_width(i, 0); }), "toHex");
	chai.add(chaiscript::fun(&to_hex_with_width), "toHex");
	chai.add(chaiscript::fun(&stringToNum), "toNum");

	chai.add(chaiscript::fun(&to_dxf), "toDxf");
 	if (argc < 2) {
		std::cerr << "Usage: " << argv[0] << " <script_file_or_expression>" << std::endl;
		return 1;
	}


	try {
		bool is_file = false;
		for (int i = 1; i < argc; ++i) {
			std::string input = argv[i];
			std::ifstream file(input);
			if (file.is_open()) {
				chai.eval_file(input);
				is_file = true;
				break;
			}
		}
		if (!is_file) {
			std::string expression = "";
			// ファイルが見つからなかった場合は、コマンドライン引数を式として評価
			for (int i = 1; i < argc; ++i) {
				expression += argv[i];
				if (i < argc - 1) {
					expression += "\r\n"; // 引数をスペースで区切る
				}
			}
			chai.eval(expression);
		}
	}catch (const chaiscript::exception::eval_error& e) {
		std::cerr << "--- Script Error ---" << std::endl;
		std::cerr << "Message: " << e.reason << std::endl;      // 何が起きたか
		std::cerr << "Line: " << e.start_position.line << std::endl; // どの行か
		std::cerr << "Detail: " << e.pretty_print() << std::endl;    // 詳細なスタックトレース
	}
	return 0;
}