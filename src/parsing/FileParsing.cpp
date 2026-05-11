/*
** EPITECH PROJECT, 2026
** G-OOP-400-NAN-4-1-raytracer-2
** File description:
** FileParsing
*/

#include "parsing/FileParsing.hpp"
#include "exception/InvalidFile.hpp"
#include <fstream>
#include <libconfig.h++>
#include <sstream>
#include <string>

namespace Raytracer::data {
    namespace {
        std::string getFileLine(const std::filesystem::path &filePath, int lineNumber) {
            std::ifstream file(filePath);
            std::string line;

            for (int currentLine = 1; std::getline(file, line); ++currentLine) {
                if (currentLine == lineNumber)
                    return line;
            }
            return "";
        }

        std::string buildParseErrorMessage(const std::filesystem::path &filePath, const libconfig::ParseException &e) {
            const std::string file = e.getFile() ? e.getFile() : filePath.string();
            const std::string error = e.getError() ? e.getError() : "unknown parse error";
            const std::string line = getFileLine(filePath, e.getLine());
            std::ostringstream message;

            message << "Failed to parse config file '" << file << "' at line " << e.getLine() << ": " << error;
            if (!line.empty())
                message << "\n  " << e.getLine() << " | " << line;
            return message.str();
        }
    } // namespace

    FileParsing::FileParsing(const std::string &filePath) : _filePath(filePath) {
        try {
            _file.readFile(_filePath.c_str());
        } catch (const libconfig::FileIOException &) {
            throw exception::InvalidFile("Cannot read config file: " + _filePath.string());
        } catch (const libconfig::ParseException &e) {
            throw exception::InvalidFile(buildParseErrorMessage(_filePath, e));
        }
    }

    std::vector<LibData> FileParsing::parseFile() {
        const libconfig::Setting &root = _file.getRoot();

        _libData.clear();
        for (int i = 0; i < root.getLength(); ++i) {
            LibData libData;
            libData.setData(libData.parseData(root[i]));
            _libData.push_back(libData);
        }
        return _libData;
    }
} // namespace Raytracer::data
