#include <iostream>
#include <fstream>
#include <vector>
#include <string>

struct Pnt {
	double x;
	double y;
};

class SimpleDxfWriter {
private:
	std::ofstream file;

	void writeTag(int code, const std::string& value) { file << code << "\n" << value << "\n"; }
	void writeTag(int code, double value) { file << code << "\n" << value << "\n"; }

public:
	bool open(const std::string& filename) {
		file.open(filename);
		if (!file) return false;

		// --- HEADER ---
		writeTag(0, "SECTION");
		writeTag(2, "HEADER");
		writeTag(9, "$ACADVER");
		writeTag(1, "AC1009");
		writeTag(0, "ENDSEC");

		// --- TABLES ---
		writeTag(0, "SECTION");
		writeTag(2, "TABLES");
		writeTag(0, "TABLE");
		writeTag(2, "LAYER");
		writeTag(70, 1);
		writeTag(0, "LAYER");
		writeTag(2, "0");
		writeTag(70, 0);
		writeTag(62, 7);
		writeTag(6, "CONTINUOUS");
		writeTag(0, "ENDTAB");
		writeTag(0, "ENDSEC");

		// --- BLOCKS ---
		writeTag(0, "SECTION");
		writeTag(2, "BLOCKS");
		writeTag(0, "ENDSEC");

		// --- ENTITIES ---
		writeTag(0, "SECTION");
		writeTag(2, "ENTITIES");
		return true;
	}

	// 1. 直線 (Pnt 構造体を使用)
	void writeLine(const Pnt& p1, const Pnt& p2, const std::string& layer = "0") {
		writeTag(0, "LINE");
		writeTag(8, layer);
		writeTag(10, p1.x);
		writeTag(20, p1.y);
		writeTag(30, 0.0);
		writeTag(11, p2.x);
		writeTag(21, p2.y);
		writeTag(31, 0.0);
	}

	// 2. 円 (中心点 Pnt 構造体を使用)
	void writeCircle(const Pnt& center, double radius, const std::string& layer = "0") {
		writeTag(0, "CIRCLE");
		writeTag(8, layer);
		writeTag(10, center.x);
		writeTag(20, center.y);
		writeTag(30, 0.0);
		writeTag(40, radius);
	}

	// 3. 連続線 (POLYLINE)
	void writePolyline(const std::vector<Pnt>& points, const std::string& layer = "0") {
		if (points.size() < 2) return;
		writeTag(0, "POLYLINE");
		writeTag(8, layer);
		writeTag(66, 1);
		for (const auto& p : points) {
			writeTag(0, "VERTEX");
			writeTag(8, layer);
			writeTag(10, p.x);
			writeTag(20, p.y);
			writeTag(30, 0.0);
		}
		writeTag(0, "SEQEND");
	}

	void close() {
		if (file.is_open()) {
			writeTag(0, "ENDSEC");
			writeTag(0, "EOF");
			file.close();
		}
	}
};