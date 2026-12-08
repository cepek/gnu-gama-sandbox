#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <gnu_gama/g3/g3_model.h>

using std::cerr;
using std::endl;
using std::string;

std::ifstream g3inp;
std::ifstream g3out;
std::ofstream g3iter;

int help(int argc, char* argv[])
{
  bool display_help = argc != 4; // gama-g3-iter  input1 input2 output

  if (!display_help) for (int i=1; i<argc; i++)
    {
      const std::string help = argv[i];
      if (help == "-h" ||
          help == "--h" ||
          help == "-help" ||
          help == "--help" )
        {
          display_help = true;
          break;
        }
    }

  if(display_help)
    {
      std:cerr <<

"Usage: gama-g3-iter  gama-g3.inp.xml  gama-g3.out.xml  updated.inp.xml\n\n"

"   Reads a gama-g3 adjustment input file and the corresponding XML output\n"
"   file, and combines them into an updated XML input file for the next\n"
"   iteration.\n\n";

      return 1;
    }

  return 0;
}


int open_files(std::string g3inp_file_name,
               std::string g3out_file_name,
               std::string g3iter_file_name)
{
  // the output file is truncated on opening, it must not be one of
  // the input files

  std::error_code ec;
  if (std::filesystem::equivalent(g3iter_file_name, g3inp_file_name, ec) ||
      std::filesystem::equivalent(g3iter_file_name, g3out_file_name, ec))
    {
      std::cerr << "Output file must differ from input files: "
                << g3iter_file_name << std::endl;
      return 1;
    }

  g3inp.open(g3inp_file_name);
  if (!g3inp.is_open()) {
    std::cerr << "Error opening file: "<< g3inp_file_name << std::endl;
    return 1;
  }

  g3out.open(g3out_file_name);
  if (!g3out.is_open()) {
    std::cerr << "Error opening file: "<< g3out_file_name << std::endl;
    return 1;
  }

  g3iter.open(g3iter_file_name);
  if (!g3iter.is_open()) {
    std::cerr << "Error opening file: "<< g3iter_file_name << std::endl;
    return 1;
  }

  return 0;
}


// Copy the input file up to the closing tag </g3-model>. The rest of
// the input, starting with </g3-model>, is stored in g3inp_tail and
// written at the end of the output, so that closing tags are not
// hard-coded.

std::string g3inp_tail;

int read_gama_g3_input()
{
  const std::string end_tag = "</g3-model>";
  bool found = false;

  std::string line;
  while(std::getline(g3inp, line))
    {
      auto pos = line.find(end_tag);
      if (pos != std::string::npos)
        {
          if (line.find_first_not_of(" \t") < pos)
            g3iter << line.substr(0, pos) << std::endl;

          g3inp_tail = line.substr(pos) + "\n";
          found = true;
          break;
        }

      g3iter << line << std::endl;
    }

  if (!found) {
    std::cerr << "Closing tag " << end_tag
              << " not found in gama-g3 input file" << std::endl;
    return 1;
  }

  while(std::getline(g3inp, line)) g3inp_tail += line + "\n";

  return 0;
}

int read_gama_g3_output()
{
  return 0;
}


int main(int argc, char* argv[])
{
  if (help(argc, argv)) return 1;

  if (open_files(argv[1], argv[2], argv[3])) return 1;

  if (read_gama_g3_input()) return 1;

  g3iter << "<!-- free adjusted XYZ  -->\n\n";

  if (read_gama_g3_output()) return 1;

  g3iter << g3inp_tail;

  g3iter.close();
  if (!g3iter) {
    std::cerr << "Error writing file: "<< argv[3] << std::endl;
    return 1;
  }

  return 0;
}
