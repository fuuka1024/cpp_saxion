#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

std::string escapeHTML(const std::string& data) {
    std::string buffer;
    for (char c : data) {
        switch (c) {
            case '&':  buffer.append("&amp;");       break;
            case '\"': buffer.append("&quot;");      break;
            case '<':  buffer.append("&lt;");        break;
            case '>':  buffer.append("&gt;");        break;
            default:   buffer.push_back(c);          break;
        }
    }
    return buffer;
}

void writeHeader(std::ostream& out, const std::string& title) {
    out << "<!DOCTYPE html><html><head><title>" << title << "</title><style>\n"
        << "body { background: #1e1e1e; color: #d4d4d4; font-family: monospace; padding: 20px; }\n"
        << "section { border: 1px solid #444; margin-bottom: 30px; border-radius: 5px; background: #252526; }\n"
        << "header { background: #333; padding: 10px; color: #569cd6; font-weight: bold; }\n"
        << "pre { padding: 15px; margin: 0; overflow-x: auto; }\n"
        << "</style></head><body>\n";
}

void convertFile(const std::string& inFile, std::ostream& outStream) {
    std::ifstream src(inFile);
    if (!src) {
        std::cerr << "Error: Could not open " << inFile << std::endl;
        return;
    }
    outStream << "<section>\n<header>" << inFile << "</header>\n<pre><code>";
    std::string line;
    while (std::getline(src, line)) {
        outStream << escapeHTML(line) << "\n";
    }
    outStream << "</code></pre>\n</section>\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " [-m] <files...>" << std::endl;
        return 1;
    }

    std::vector<std::string> files;
    bool mergeMode = false;

    // Parse flags and files
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-m") {
            mergeMode = true;
        } else {
            files.push_back(arg);
        }
    }

    if (mergeMode) {
        // MERGE MODE: One folder, one index.html
        std::string dirName = "combined_report";
        fs::create_directory(dirName);
        std::ofstream outFile(dirName + "/index.html");
        
        writeHeader(outFile, "Combined Source Report");
        for (const auto& f : files) {
            std::cout << "Merging " << f << "..." << std::endl;
            convertFile(f, outFile);
        }
        outFile << "</body></html>";
        std::cout << "Done! Created " << dirName << "/index.html" << std::endl;
    } else {
        // SINGLE MODE: One .html per file
        for (const auto& f : files) {
            std::string outName = f + ".html";
            std::ofstream outFile(outName);
            writeHeader(outFile, f);
            std::cout << "Converting " << f << " -> " << outName << std::endl;
            convertFile(f, outFile);
            outFile << "</body></html>";
        }
    }

    return 0;
}
