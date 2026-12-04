#include <iostream>
#include <fstream>
#include <string>
#include <gnu_gama/g3/g3_model.h>

using std::cerr;
using std::endl;
using std::string;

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
      std::cerr << "\nUsage: gama-g3-iter  gama-g3.inp.xml  gama-g3.out.xml"
                   "  next_iteration.inp.xml \n\n";

      std::cerr <<
        "   Read gama-g3 adjustment xml input and output files and combine them\n"
        "   into updated iteration XML input file\n\n";

      return 1;
    }

  return 0;
}


int main(int argc, char* argv[])
{
  if (help(argc, argv)) return 1;
  
  //GNU_gama::g3::Model* model = (argc==3) ? 0 : new GNU_gama::g3::Model();
  //std::cout << model << "\n";

}
