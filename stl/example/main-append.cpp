#include "../stl.h"

#include <filesystem>
#include <fmt/core.h>

int main(int argc, char** argv) {
	if (argc != 3) {
		fmt::print(stderr, "Usage:\n  {} <destination.stl> <source.stl>\n", argv[0]);
		return 1;
	}

	try {
		const std::string destination_file = argv[1];
		const std::string source_file = argv[2];

		std::ifstream destination_in(destination_file, std::ios::binary);
		if (!destination_in.is_open()) {
			fmt::print(stderr, "Error: failed to open destination STL file: {}\n", destination_file);
			return 1;
		}
		const bool destination_is_ascii = openstl::isAscii(destination_in);
		const std::vector<openstl::Triangle> destination_triangles = openstl::deserializeStl(destination_in);
		destination_in.close();

		std::ifstream source_in(source_file, std::ios::binary);
		if (!source_in.is_open()) {
			fmt::print(stderr, "Error: failed to open source STL file: {}\n", source_file);
			return 1;
		}
		const bool source_is_ascii = openstl::isAscii(source_in);
		const std::vector<openstl::Triangle> source_triangles = openstl::deserializeStl(source_in);
		source_in.close();

		fmt::print("Destination file: {}\n", std::filesystem::absolute(destination_file).string());
		fmt::print("Destination type: {} STL\n", destination_is_ascii ? "ASCII" : "Binary");
		fmt::print("Destination triangles (before): {}\n", destination_triangles.size());

		fmt::print("Source file: {}\n", std::filesystem::absolute(source_file).string());
		fmt::print("Source type: {} STL\n", source_is_ascii ? "ASCII" : "Binary");
		fmt::print("Source triangles: {}\n", source_triangles.size());

		const std::size_t merged_count = openstl::appendStlFile(destination_file, source_file);
		fmt::print("Merged triangles (after): {}\n", merged_count);
		fmt::print("Append finished. Destination file updated in-place.\n");

		std::ifstream verify_in(destination_file, std::ios::binary);
		const std::vector<openstl::Triangle> merged_triangles = openstl::deserializeStl(verify_in);
		verify_in.close();
		const auto [vertices, faces] = openstl::convertToVerticesAndFaces(merged_triangles);
		fmt::print("Merged unique vertices: {}\n", vertices.size());
		fmt::print("Merged faces: {}\n", faces.size());
		if (!faces.empty()) {
			const auto& f = faces.front();
			fmt::print("Merged first face indices: [{}, {}, {}]\n", f[0], f[1], f[2]);
		}

		return 0;
	} catch (const std::exception& e) {
		fmt::print(stderr, "Error: {}\n", e.what());
		return 1;
	}
}