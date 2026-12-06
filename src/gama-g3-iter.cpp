#include <iostream>
#include <fstream>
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

  if(display_help)  {
    std::cerr << "\nUsage: gama-g3-iter  gama-g3.inp.xml  gama-g3.out.xml"
      "  next_iteration.inp.xml \n\n";

    std::cerr <<
      "   Read gama-g3 adjustment XML input and output files and combine them\n"
      "   into updated iteration XML input file\n\n";

      return 1;
    }

  return 0;
}


int read_gama_g3_input(std::string g3inp_file_name)
{
  g3inp.open(g3inp_file_name);
  if (!g3inp.is_open()) {
    std::cerr << "Error opening file: "<< g3inp_file_name << std::endl;
    return 1;
  }

  std::string line;
  while(std::getline(g3inp, line))
    {
      if (line.find("</g3-model>") != std::string::npos) break;

      std::cout << line << std::endl;
    }

  return 0;
}

int read_gama_g3_output(std::string g3out_file_name)
{
  g3out.open(g3out_file_name);
  if (!g3out.is_open()) {
    std::cerr << "Error opening file: "<< g3out_file_name << std::endl;
    return 1;
  }

  return 0;
}


int main(int argc, char* argv[])
{
  if (help(argc, argv)) return 1;

  read_gama_g3_input(argv[1]);

  std::cout << "<!-- free adjusted XYZ  -->\n\n";

  read_gama_g3_output(argv[2]);

  std::cout <<
    "</adjusted-observations>\n"
    "</g3-adjustment-results>\n"
    "\n"
    "</gnu-gama-data>\n";
}
