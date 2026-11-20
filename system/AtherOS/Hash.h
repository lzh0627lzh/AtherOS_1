#ifndef ATHER_HASH
#define ATHER_HASH

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <nlohmann/json.hpp>
#include <random>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>=
using namespace std;

string byte2hex(unsigned char c) {
    stringstream ss;
    ss << hex << setw(2) << setfill('0') << (int)c;
    return ss.str();
}

string mat_to_hex(const vector<vector<unsigned char>> &mat) {
    string res;
    for (auto &row : mat)
        for (auto v : row)
            res += byte2hex(v);
    return res;
}

string Hash1(string src) {
    const int R = 8, C = 8;
    vector<vector<unsigned char>> mat(R, vector<unsigned char>(C, 0x23));
    int p = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            if (p < src.size())
                mat[i][j] = src[p++];
            else
                mat[i][j] = 0x23;
        }
    for (int i = 0; i < R; i++) {
        int step = i;
        vector<unsigned char> tmp(C);
        for (int j = 0; j < C; j++)
            tmp[j] = mat[i][(j + step) % C];
        mat[i] = tmp;
    }
    for (int j = 0; j < C; j++) {
        unsigned char x = mat[0][j];
        for (int i = 1; i < R; i++)
            x ^= mat[i][j];
        mat[0][j] = x;
    }
    return mat_to_hex(mat);
}

string Hash2(string src) {
    const int R = 10, C = 10;
    vector<vector<unsigned char>> mat(R, vector<unsigned char>(C, 0x23));
    int p = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            if (p < src.size())
                mat[i][j] = src[p++];
            else
                mat[i][j] = 0x23;
        }
    if (src.size() % 2 == 1) {
        swap(mat[0], mat[R - 1]);
        swap(mat[2], mat[5]);
    } else {
        for (int i = 0; i < R; i++)
            swap(mat[i][1], mat[i][8]);
    }
    for (int i = 0; i < R; i++) {
        int j = R - 1 - i;
        mat[i][j] ^= mat[j][i];
    }
    return mat_to_hex(mat);
}

string Hash3(string src) {
    const int R = 12, C = 12;
    vector<vector<unsigned char>> mat(R, vector<unsigned char>(C, 0x23));
    int p = 0;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            if (p < src.size())
                mat[i][j] = src[p++];
            else
                mat[i][j] = 0x23;
        }
    for (int br = 0; br < R; br += 4)
        for (int bc = 0; bc < C; bc += 4) {
            for (int i = br; i < br + 4; i++)
                for (int j = bc; j < bc + 4; j++) {
                    if (i + 1 < R && j + 1 < C)
                        mat[i][j] = (mat[i][j] + mat[i + 1][j + 1]) % 256;
                }
        }
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++) {
            if (i + 4 < R)
                mat[i][j] ^= mat[i + 4][j];
        }
    return mat_to_hex(mat);
}

string Hash4(string src) {
    const int R = 16, C = 16;
    vector<vector<unsigned char>> mat(R, vector<unsigned char>(C, 0x23));
    int p = 0;
    for (int i = 0; i < R; i++) {
        if (i % 2 == 0) {
            for (int j = 0; j < C; j++)
                if (p < src.size())
                    mat[i][j] = src[p++];
        } else {
            for (int j = C - 1; j >= 0; j--)
                if (p < src.size())
                    mat[i][j] = src[p++];
        }
    }
    vector<vector<unsigned char>> rot(C, vector<unsigned char>(R));
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            rot[j][R - 1 - i] = mat[i][j];
    mat = rot;
    for (int i = 0; i < R; i++)
        for (int j = 0; j < C; j++)
            mat[i][j] ^= (i * j) & 0xFF;
    return mat_to_hex(mat);
}

#endif