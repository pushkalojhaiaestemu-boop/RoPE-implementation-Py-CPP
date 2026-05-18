/******************************************************************************

Welcome to GDB Online.
  GDB online is an online compiler and debugger tool for C, C++, Python, PHP, Ruby, 
  C#, OCaml, VB, Perl, Swift, Prolog, Javascript, Pascal, COBOL, HTML, CSS, JS
  Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
#include <stdio.h>
#include <vector>
#include <cmath>
#include <string>
#include <unordered_map>
#include <iostream>

std::vector<int> simple_encode(const std::string& text){
    std::vector<int> tokens;
    for(char c: text){
        tokens.push_back((int)c);
    }
    
    return tokens;
}
int main(){
    
    std::string sentence = "My name is Bowser";
    
    std::vector<int> tok_ids = simple_encode(sentence);
    
    for(int i = 0; i<tok_ids.size(); i++){
        if(i!=tok_ids.size()-1){
            std::cout<<tok_ids[i]<<"->";
        }
        else{
            std::cout<<tok_ids[i];
        }
    }
    std::cout<<std::endl;
    std::cout<<std::endl;
    std::cout<<std::endl;
    
    
    int vocab_size = 128; // since standard ASCII has 128 chars
    int embedding_dim = 8;
    
    std::vector<std::vector<float>> embed(vocab_size, std::vector<float>(embedding_dim));
    for(int i = 0; i<vocab_size; i++){
        for(int j =0; j<embedding_dim; j++){
            embed[i][j] = ((float)rand() / RAND_MAX);
            
            if(j == embedding_dim - 1){
                std::cout<<embed[i][j];
            }
            else{
                std::cout<<embed[i][j]<<"->";
            }
        }
        std::cout<<std::endl;
    }
    
    int seq_len = tok_ids.size();
    
    std::vector<std::vector<float>> X(seq_len, std::vector<float>(embedding_dim));
    
    for(int i = 0; i<seq_len; i++){
        X[i] = embed[tok_ids[i]];
        
    }
    
    std::cout<<std::endl;
    std::cout<<std::endl;
    std::cout<<std::endl;
    
    for(int i = 0; i<seq_len; i++){
        for(int j = 0; j<embedding_dim; j++){
            if(j != embedding_dim - 1){
                std::cout<<X[i][j]<<"->";
            }
            else{
                std::cout<<X[i][j];
            }
            
        }
        std::cout<<std::endl;
    }
    
    int d_model = embedding_dim;
    
    std::vector<std::vector<float>> X_rope(seq_len, std::vector<float>(embedding_dim, 0.0));
    
    for(int pos = 0; pos<seq_len; pos++){
        for(int i =0; i<d_model; i+=2){
            float theta = pow(10000.0, (float)i / d_model);
            float angle = pos/theta;
            
            float sin_val = sin(angle);
            float cos_val = cos(angle);
            
            float x_even = X[pos][i];
            float x_odd = X[pos][i+1];
            
            X_rope[pos][i]     = x_even * cos_val - x_odd * sin_val;
            X_rope[pos][i + 1] = x_even * sin_val + x_odd * cos_val;
        }
    }
    
    X = X_rope;
    
    std::cout<<std::endl;
    std::cout<<std::endl;
    std::cout<<std::endl;
    
    for (int i = 0; i < seq_len; i++) {
        std::cout << "Token " << i+1 << ": ";
        for (float v : X[i]) {
            std::cout << v << " ";
        }
        std::cout << std::endl;
    }
    
    return 0;
}
    
    
    
    
    
    
    
    
    
    
