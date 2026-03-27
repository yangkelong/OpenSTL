#include "../stl.h"

#include <filesystem>
#include <fmt/core.h>

int main(int argc, char** argv) {
	if (argc > 3) {
		fmt::print(stderr, "Usage:\n  {} [input.stl]\n  {} <input.stl> <output.stl>\n", argv[0], argv[0]);
		return 1;
	}

	const bool convert_mode = (argc == 3);
	const std::string input_filename = (argc > 1) ? argv[1] : "eg-binary.stl";
	

	try {
		std::ifstream file(input_filename);
		// std::ifstream file(input_filename, std::ios::binary);
		if (!file.is_open()) {
			fmt::print(stderr, "Error: failed to open STL file: {}\n", input_filename);
			return 1;
		}

		const bool is_ascii = openstl::isAscii(file);
		const char* input_type = is_ascii ? "ASCII" : "Binary";

		const std::vector<openstl::Triangle> triangles = openstl::deserializeStl(file);
		file.close();

		fmt::print("Input file: {}\n", std::filesystem::absolute(input_filename).string());
		fmt::print("Input type: {} STL\n", input_type);
		fmt::print("Triangles: {}\n", triangles.size());

		const auto [vertices, faces] = openstl::convertToVerticesAndFaces(triangles);
		fmt::print("Vertices: {}\n", vertices.size());
		fmt::print("Faces: {}\n", faces.size());
		if (!faces.empty()) {
			const auto& f = faces.front();
			fmt::print("First face indices: [{}, {}, {}]\n", f[0], f[1], f[2]);
		}

		if (convert_mode) {
            const std::string output_filename = argv[2];
			const openstl::StlFormat output_format = is_ascii ? openstl::StlFormat::Binary : openstl::StlFormat::ASCII;
			const char* output_type = is_ascii ? "Binary" : "ASCII";

			std::ofstream out(output_filename);
			// std::ofstream out(output_filename, std::ios::binary);
			if (!out.is_open()) {
				fmt::print(stderr, "Error: failed to open output STL file: {}\n", output_filename);
				return 1;
			}

			openstl::serialize(triangles, out, output_format);
			if (out.fail()) {
				fmt::print(stderr, "Error: failed to write output STL file: {}\n", output_filename);
				return 1;
			}

			fmt::print("Output file: {}\n", std::filesystem::absolute(output_filename).string());
			fmt::print("Output type: {} STL\n", output_type);
			return 0;
		}

		if (!triangles.empty()) {
			const auto& t = triangles.front();
			fmt::print("First triangle normal: ({}, {}, {})\n", t.normal.x, t.normal.y, t.normal.z);
			fmt::print("First triangle v0: ({}, {}, {})\n", t.v0.x, t.v0.y, t.v0.z);
			fmt::print("First triangle v1: ({}, {}, {})\n", t.v1.x, t.v1.y, t.v1.z);
			fmt::print("First triangle v2: ({}, {}, {})\n", t.v2.x, t.v2.y, t.v2.z);
		}

		return 0;
	} catch (const std::exception& e) {
		fmt::print(stderr, "Error: {}\n", e.what());
		return 1;
	}
}