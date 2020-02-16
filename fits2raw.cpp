

#include <mx/app/application.hpp>
#include <mx/improc/eigenImage.hpp>
#include <mx/improc/fitsFile.hpp>
#include <mx/ioutils/rawBinary.hpp>

using namespace mx;
using namespace mx::app;
using namespace mx::improc;
using namespace mx::ioutils;

class fits2raw : public application
{
   std::string m_inputDir;
   std::string m_inputName;
   std::string m_outputDir;
   std::string m_outputName;
   std::string m_ext {".raw"};
   
   std::string m_precision {"float"};
   
   long m_width {0};
   long m_height {0};
   
   int validateInputName()
   {
      bool valid = false;
      
      size_t s = m_inputName.rfind(".fit");
      
      if(s != m_inputName.size()-4)
      {
         s = m_inputName.rfind(".fits");
         if(s == m_inputName.size()-5) valid = true;
      }
      else valid = true;
      
      if(!valid)
      {
         std::cerr << "Must have extension .fit or .fits\n";
         return -1;
      }
      
      return 0;
   }
   
   int makeOutputName()
   {
      size_t s = m_inputName.rfind(".fit");
      
      if(s != m_inputName.size()-4)
      {
         s = m_inputName.rfind(".fits");
      }
      
      if(s != m_inputName.size()-4 && s != m_inputName.size()-5)
      {
         std::cerr << "Something has gone terribly wrong\n";
      }
      
      
      std::string base = m_inputName.substr(0,s);
      
      if(m_inputDir != "")
      {
         if(m_outputDir != "")
         {
            if(m_outputDir[m_outputDir.size()-1] != '/') m_outputDir += '/';
         }
         
         base = m_outputDir + base;
      }
      
      m_outputName =  base+ "_" + std::to_string(m_width) + "_" + std::to_string(m_height) + "_" + m_precision + m_ext;
      
      return 0;
   }
   
   virtual void setupConfig()
   {
      config.add("input.dir", "d", "input.dir", mx::app::argType::Required, "input", "dir", false, "string", "directory in which to look for the input file.  if set, output defaults to pwd.");
       config.add("output.dir", "D", "output.dir", mx::app::argType::Required, "output", "dir", false, "string", "directory to which to write the output file.  only used if input.dir is set.");
      config.add("output.name", "o", "output.name", mx::app::argType::Required, "output", "name", false, "string", "name of the output file");
   }

   virtual void loadConfig()
   {
      config(m_inputDir, "input.dir");
      config(m_outputDir, "output.dir");
      config(m_outputName, "output.name");
      
      if( config.nonOptions.size() != 1)
      {
         std::cerr << "must specify input file as argument\n";
         return;
      }
      
      
      m_inputName = config.nonOptions[0];
   }

   virtual int execute()
   {
      
      if(validateInputName() < 0)
      {
         return -1;
      }
      
      eigenImage<float> im;
      fitsFile<float> ff;
      
      if(m_inputDir != "")
      {
         if(m_inputDir[m_inputDir.size()-1] != '/') m_inputDir += '/';
      }
      
      ff.read(im, m_inputDir + m_inputName);
      
      m_width = im.rows();
      m_height = im.cols();
      
      m_precision = "float";

      std::cerr << "fits2raw: Read " + m_inputDir+m_inputName << ", an " << m_width << " X " << m_height << " image.\n";
      std::cerr << "fits2raw: Working in " << m_precision << " precision.\n";
      
      
      if(m_outputName == "")
      {
         makeOutputName();
      }
      
      if( writeRawBinary<float>(m_outputName, im.data(), im.rows()*im.cols() ) < 0)
      {
         std::cerr << "fits2raw: Error from writeRawBinary\n";
         return -1;
      }
      
      std::cerr << "fits2raw: Output written to " << m_outputName << ".\n";
      
      return 0;
   }


};


int main( int argc,
          char ** argv
        )
{
   fits2raw f2r;

   return f2r.main(argc, argv);
}
