#include <iostream>
#include "ArgumentManager.h"
#include <fstream>
#include <string>
#include "stcks.h"
#include <iomanip>
#include <cmath>

using namespace std;

int main(int argc, char* argv[]) {
  ArgumentManager am(argc, argv);
  const string input = am.get("input");
  const string output = am.get("output");

  ifstream inputfile(input);
  ofstream outputfile(output);
  /*ifstream inputfile("input9.txt");
  ofstream outputfile("output.txt");*/
  if (!inputfile.is_open()){
    cout << "File not found!" << endl;
    return 0;
  }
  bool isEmpty = inputfile.peek() == EOF;

  string whatDo, equation;

  if(isEmpty) {
    //does nothing
  }
  else{
    getline(inputfile, whatDo);
    getline(inputfile, equation);
    whatDo.erase(remove(whatDo.begin(), whatDo.end(), '\n'), whatDo.end());
    whatDo.erase(remove(whatDo.begin(), whatDo.end(), '\r'), whatDo.end());
    whatDo.erase(remove(whatDo.begin(), whatDo.end(), ' '), whatDo.end());
    equation.erase(remove(equation.begin(), equation.end(), '\n'), equation.end());
    equation.erase(remove(equation.begin(), equation.end(), '\r'), equation.end());
    if(whatDo == "postfix"){
      stcks<double> start;
      start.postfix(equation, outputfile);
    }
    else if(whatDo == "prefix"){
      //cout << equation;
      stcks<double> start;
      start.prefix(equation, outputfile);
    }
    else if(whatDo == "infix"){
      //cout << equation << endl;
      stcks<char> start;
      string new_eq = start.infix_post(equation);
      //cout << new_eq;
      stcks<double> better_start;
      better_start.postfix(new_eq, outputfile);
    }
  }

  
  

  inputfile.close();
  outputfile.close();
  return 0;
}