#include "receiver.h"
#include <math.h>
#ifndef MURMURHASH2_H
#define MURMURHASH2_H
#include <vector>
#include <cstdint>
using namespace std;
uint32_t MurmurHash2(const void *key, int len, uint32_t seed)
{
    const uint32_t m = 0x5bd1e995;
    const int r = 24;
    uint32_t h = seed ^ len;

    const unsigned char *data = (const unsigned char *)key;

    while (len >= 4)
    {
        uint32_t k = *(uint32_t *)data;

        k *= m;
        k ^= k >> r;
        k *= m;

        h *= m;
        h ^= k;

        data += 4;
        len -= 4;
    }

    switch (len)
    {
    case 3:
        h ^= data[2] << 16;
    case 2:
        h ^= data[1] << 8;
    case 1:
        h ^= data[0];
        h *= m;
    }

    h ^= h >> 13;
    h *= m;
    h ^= h >> 15;
    h = h % 1000;
    return h;
}
class brdr
{
public:
    int buy = -2147483648;
    int price = -2147483648;
    int sell = -2147483648;
    string comp;
};

void inp(vector<vector<string>> &result, string message)
{
    int par = 0;
    int j = 0;
    vector<string> q;
    result.push_back(q);
    result[j].push_back("");
    for (int i = 0; i < message.size() - 3; i++)
    {
        if (message[i] == '#')
        {
            vector<string> n;
            result.push_back(n);
            j++;
            result[j].push_back("");
            par = 0;
            i++;
        }
        else
        {
            if (message[i] == ' ')
            {
                par = par + 1;
                result[j].push_back("");
                par = par % 3;
            }
            else
            {
                result[j][par] += message[i];
            }
        }
    }
}
#endif // MURMURHASH2_H

std::vector<std::vector<std::string>> splitString3(const std::string &input)
{
    std::vector<std::vector<std::string>> result;
    std::istringstream iss(input);
    std::string line;

    while (std::getline(iss, line, '#'))
    {
        std::vector<std::string> words;
        std::istringstream iss2(line);
        std::string word;

        while (iss2 >> word)
        {
            words.push_back(word);
        }

        result.push_back(words);
    }
    result.pop_back();
    return result;
}
std::vector<std::vector<std::string>> splitString2(const std::string &input)
{
    std::vector<std::vector<std::string>> result;
    std::istringstream iss(input);
    std::string line;

    while (std::getline(iss, line, '#'))
    {
        std::vector<std::string> words;
        std::istringstream iss2(line);
        std::string word;

        while (iss2 >> word)
        {
            words.push_back(word);
        }

        result.push_back(words);
    }
    result.pop_back();
    return result;
}

void outp2(int i, int quant, vector<string> label, vector<vector<int>> result)
{
    if (i == -1)
    {
        cout << "No Trade\n";
    }
    else
    {
        for (int j = 0; j < result[i].size() - 3; j += 2)
        {
            cout << label[result[i][j]] << " " << result[i][j + 1] << " ";
        }
        cout << result[i][result[i].size() - 3] << " ";
        // cout<<abs(quant)<<" ";
        if (result[i][result[i].size() - 1] == 1)
            cout << "s#" << endl;
        else
            cout << "b#" << endl;
    }
}

void outp(string comp, int price, int t)
{
    if (t == -1)
    {
        cout << "No Trade\n";
    }
    else if (t == 0)
    {
        cout << comp << " " << price << " ";
        cout << "b\n";
    }
    else
    {
        cout << comp << " " << price << " ";
        cout << "s";
        cout << "\n";
    }
}

void outp3(int i, int quant, vector<string> label, vector<vector<int>> result)
{
    if (i == -1)
    {
        cout << "No Trade\n";
    }
    else
    {
        for (int j = 0; j < result[i].size() - 3; j += 2)
        {
            cout << label[result[i][j]] << " " << result[i][j + 1] << " ";
        }
        cout << result[i][result[i].size() - 3] << " ";
        cout << abs(quant) << " ";
        if (result[i][result[i].size() - 1] == 1)
            cout << "s#" << endl;
        else
            cout << "b#" << endl;
    }
}

void rec3(vector<vector<int>> &result, int i, int n, int comp, vector<vector<int>> &indices, int *taken, vector<vector<int>> &quant)
{
    if (i == n)
    {

        int val = 0;
        for (int niv = 0; niv != result[i][result[i].size() - 2] * result[i][result[i].size() - 1] + result[i][result[i].size() - 1]; niv += result[i][result[i].size() - 1])
        {
            taken[i] = niv;
            val = 0;
            int arr[comp] = {0};
            for (int j = 0; j <= n; j++)
            {
                int k = 0;
                for (; k < result[j].size() / 2 - 1; k++)
                {
                    arr[result[j][2 * k]] += result[j][2 * k + 1] * taken[j];
                }
                val += result[j][k * 2] * taken[j];
            }
            bool flag = 1;
            for (int j = 0; j < comp; j++)
            {
                if (arr[j] != 0)
                {
                    flag = 0;
                    break;
                }
            }
            if (flag && val > 0)
            {
                vector<int> tmp;
                vector<int> qu;
                for (int k = n; k >= 0; k--)
                {
                    if (taken[k] != 0)
                    {
                        tmp.push_back(k);
                        qu.push_back(taken[k]);
                    }
                }
                tmp.push_back(val);
                indices.push_back(tmp);
                quant.push_back(qu);
                return;
            }
        }
        return;
    }
    else
    {
        for (int j = 0; j != result[i][result[i].size() - 2] * result[i][result[i].size() - 1] + result[i][result[i].size() - 1]; j += result[i][result[i].size() - 1])
        {
            taken[i] = j;
            rec3(result, i + 1, n, comp, indices, taken, quant);
        }
    }
    return;
}

void rec2(vector<vector<int>> &result, int i, int n, int comp, vector<vector<int>> &indices, int *taken, vector<vector<int>> &quant)
{
    if (i == n)
    {
        int val = 0;
        for (int niv = 0; niv != result[i][result[i].size() - 2] * result[i][result[i].size() - 1] + result[i][result[i].size() - 1]; niv += result[i][result[i].size() - 1])
        {
            taken[i] = niv;
            val = 0;
            int arr[comp] = {0};
            for (int j = 0; j <= n; j++)
            {
                int k = 0;
                for (; k < result[j].size() / 2 - 1; k++)
                {
                    arr[result[j][2 * k]] += result[j][2 * k + 1] * taken[j];
                }
                val += result[j][k * 2] * taken[j];
            }
            bool flag = 1;
            for (int j = 0; j < comp; j++)
            {
                if (arr[j] != 0)
                {
                    flag = 0;
                    break;
                }
            }
            if (flag && val > 0)
            {
                vector<int> tmp;
                vector<int> qu;
                for (int k = n; k >= 0; k--)
                {
                    if (taken[k] != 0)
                    {
                        tmp.push_back(k);
                        qu.push_back(taken[k]);
                    }
                }
                tmp.push_back(val);
                indices.push_back(tmp);
                quant.push_back(qu);
                return;
            }
        }
        return;
    }
    else
    {
        for (int j = 0; j != result[i][result[i].size() - 2] * result[i][result[i].size() - 1] + result[i][result[i].size() - 1]; j += result[i][result[i].size() - 1])
        {
            taken[i] = j;
            rec2(result, i + 1, n, comp, indices, taken, quant);
        }
    }
    return;
}

int recursecycle2(vector<vector<string>> &result, int i, vector<vector<int>> &inp, vector<string> label)
{

    vector<vector<int>> indices;
    vector<vector<int>> quant;
    int taken[i] = {0};
    rec2(inp, 0, i, label.size(), indices, taken, quant);
    int max = -1;
    int index = 0;
    if (indices.size() > 0)
    {
        for (int j = 0; j < indices.size(); j++)
        {
            if (indices[j][indices[j].size() - 1] > max)
            {
                max = indices[j][indices[j].size() - 1];
                index = j;
            }
        }
        for (int j = 0; j < indices[index].size() - 1; j++)
        {
            outp2(indices[index][j], quant[index][j], label, inp);
            inp[indices[index][j]][inp[indices[index][j]].size() - 2] -= abs(quant[index][j]);
            if (inp[indices[index][j]][inp[indices[index][j]].size() - 2] == 0)
                inp[indices[index][j]][inp[indices[index][j]].size() - 1] = 1;
        }
        // cout<<max;
        return max;
    }
    else
    {
        outp2(-1, -1, label, inp);
    }
    return 0;
}

int recursecycle3(vector<vector<string>> &result, int i, vector<vector<int>> &inp, vector<string> label)
{

    vector<vector<int>> indices;
    vector<vector<int>> quant;
    int taken[i] = {0};
    rec3(inp, 0, i, label.size(), indices, taken, quant);
    int max = -1;
    int index = 0;
    if (indices.size() > 0)
    {
        for (int j = 0; j < indices.size(); j++)
        {
            if (indices[j][indices[j].size() - 1] > max)
            {
                max = indices[j][indices[j].size() - 1];
                index = j;
            }
        }
        for (int j = 0; j < indices[index].size() - 1; j++)
        {
            outp3(indices[index][j], quant[index][j], label, inp);
            inp[indices[index][j]][inp[indices[index][j]].size() - 2] -= abs(quant[index][j]);
            if (inp[indices[index][j]][inp[indices[index][j]].size() - 2] == 0)
                inp[indices[index][j]][inp[indices[index][j]].size() - 1] = 1;
        }
        return max;
    }
    else
    {
        outp3(-1, -1, label, inp);
    }
    return 0;
}

int main(int argc, char **argv)
{

    Receiver rcv;
    bool foundDollar = 0;
    std::string message = "";
    while (!foundDollar)
    {
        message += rcv.readIML();
        if (message.find('$') != std::string::npos)
        {
            rcv.terminate();
            foundDollar = 1;
        }
    }
    if (stoi(argv[1]) == 1)
    {
        std::vector<std::vector<string>> result;
        inp(result, message);
        std::vector<brdr *> arr[50000];
        for (int i = 0; i < result.size(); i++)
        {
            int tmp = MurmurHash2(result[i][0].c_str(), result[i][0].length(), 1);
            bool ex = 0;
            int j = 0;
            bool op = 1;
            for (; j < arr[tmp].size(); j++)
            {
                if (arr[tmp][j]->comp == result[i][0])
                {
                    ex = 1;
                    break;
                }
            }
            bool tp = 0;
            if (!ex)
            {
                brdr *ytrade = new brdr;
                ytrade->comp = result[i][0];
                ytrade->price = stoi(result[i][1]);
                arr[tmp].push_back(ytrade);
                if (result[i][2] == "b")
                {
                    tp = 1;
                }
                outp(ytrade->comp, ytrade->price, tp);
                op = 0;
            }
            if (result[i][2] == "b")
                tp = 1;
            if (op)
            {
                brdr *ytrade = new brdr;
                ytrade->comp = result[i][0];
                ytrade->price = stoi(result[i][1]);
                if (tp == 0 && stoi(result[i][1]) >= arr[tmp][j]->sell && arr[tmp][j]->sell != -2147483648)
                {
                    outp(ytrade->comp, ytrade->price, -1);
                    op = 0;
                }
                else if (tp == 1 && stoi(result[i][1]) <= arr[tmp][j]->buy && arr[tmp][j]->buy != -2147483648)
                {
                    outp(ytrade->comp, ytrade->price, -1);
                    op = 0;
                }
                else
                {
                    if (arr[tmp][j]->sell == stoi(result[i][1]) && tp == 1)
                    {
                        op = 0;
                        outp(ytrade->comp, ytrade->price, -1);
                        arr[tmp][j]->sell = -2147483648;
                    }
                    else if (arr[tmp][j]->buy == stoi(result[i][1]) && tp == 0 && op)
                    {
                        op = 0;
                        outp(ytrade->comp, ytrade->price, -1);
                        arr[tmp][j]->buy = -2147483648;
                    }
                    else if (op && arr[tmp][j]->price * pow(-1, tp) > stoi(result[i][1]) * pow(-1, tp))
                    {
                        op = 0;
                        outp(ytrade->comp, ytrade->price, tp);
                        arr[tmp][j]->price = stoi(result[i][1]);
                    }
                    else if (op)
                    {
                        op = 0;
                        if (tp)
                        {
                            if (arr[tmp][j]->buy < stoi(result[i][1]) || arr[tmp][j]->buy == -2147483648)
                            {
                                arr[tmp][j]->buy = stoi(result[i][1]);
                            }
                        }
                        else
                        {
                            if (arr[tmp][j]->sell > stoi(result[i][1]) || arr[tmp][j]->sell == -2147483648)
                            {
                                arr[tmp][j]->sell = stoi(result[i][1]);
                            }
                        }
                        outp(ytrade->comp, ytrade->price, -1);
                    }
                }
                delete ytrade;
            }
        }
    }
    else if (stoi(argv[1]) == 2)
    {
        vector<vector<string>> result;
        result = splitString2(message);
        for (int i = 0; i < result.size(); i++)
        {
            result[i].push_back("1");
            swap(result[i][result[i].size() - 1], result[i][result[i].size() - 2]);
        }
        vector<vector<int>> inp;
        vector<string> labels;
        int val = 0;
        for (int i = 0; i < result.size(); i++)
        {
            vector<int> tmp;
            inp.push_back(tmp);
            for (int j = 0; j < result[i].size() / 2 - 1; j++)
            {
                bool flag = 1;
                int k = 0;
                for (; k < labels.size(); k++)
                {
                    if (result[i][j * 2] == labels[k])
                    {
                        flag = 0;
                        inp[i].push_back(k);
                        inp[i].push_back(stoi(result[i][j * 2 + 1]));
                    }
                }
                if (flag == 1)
                {
                    labels.push_back(result[i][j * 2]);
                    inp[i].push_back(k);
                    inp[i].push_back(stoi(result[i][j * 2 + 1]));
                }
            }
            inp[i].push_back(stoi(result[i][result[i].size() - 3]));
            inp[i].push_back(stoi(result[i][result[i].size() - 2]));
            if (result[i][result[i].size() - 1] == "b")
            {
                inp[i].push_back(1);
            }
            else
            {
                inp[i].push_back(-1);
            }
            for (int i2 = 0; i2 < inp.size() - 1; i2++)
            {
                int c = 0;
                if (inp[i2].size() == inp[inp.size() - 1].size())
                {
                    for (int i3 = 0; i3 < inp[i2].size() - 3; i3++)
                    {
                        for (int jn = 0; jn < inp[inp.size() - 1].size(); jn++)
                        {
                            if (i3 % 2 == 0 && jn % 2 == 0 && inp[i2][i3] == inp[inp.size() - 1][jn] && inp[i2][i3 + 1] == inp[inp.size() - 1][jn + 1])
                            {
                                c = c + 2;
                            }
                        }
                    }
                    if (c == inp[i2].size() - 3)
                    {

                        if (inp[i2][inp[i2].size() - 1] * inp[inp.size() - 1][inp[inp.size() - 1].size() - 1] == -1 && inp[i2][inp[i2].size() - 3] == inp[inp.size() - 1][inp[inp.size() - 1].size() - 3])
                        {
                            if (inp[i2][inp[i2].size() - 2] >= inp[inp.size() - 1][inp[inp.size() - 1].size() - 2])
                            {
                                inp[i2][inp[i2].size() - 2] = inp[i2][inp[i2].size() - 2] - inp[inp.size() - 1][inp[inp.size() - 1].size() - 2];
                                inp[inp.size() - 1][inp[inp.size() - 1].size() - 2] = 0;
                                inp[inp.size() - 1][inp[inp.size() - 1].size() - 1] = 1;
                            }
                            else
                            {
                                inp[inp.size() - 1][inp[inp.size() - 1].size() - 2] = -inp[i2][inp[i2].size() - 2] + inp[inp.size() - 1][inp[inp.size() - 1].size() - 2];
                                inp[i2][inp[i2].size() - 2] = 0;
                                inp[i2][inp[i2].size() - 1] = 1;
                            }
                        }
                        else if (inp[i2][inp[i2].size() - 1] * inp[inp.size() - 1][inp[inp.size() - 1].size() - 1] == 1)
                        {
                            if (inp[i2][inp[i2].size() - 1] * inp[i2][inp[i2].size() - 3] >= inp[inp.size() - 1][inp[inp.size() - 1].size() - 1] * inp[inp.size() - 1][inp[inp.size() - 1].size() - 3])
                            {
                                inp[inp.size() - 1][inp[inp.size() - 1].size() - 2] = 0;
                            }
                            else
                            {
                                inp[i2][inp[inp.size() - 1].size() - 2] = 0;
                            }
                        }
                    }
                }
            }
            val += recursecycle2(result, i, inp, labels);
        }
        cout << val;
    }
    else
    {
        vector<vector<string>> result;
        vector<vector<int>> inp;
        vector<string> labels;
        result = splitString3(message);
        int val = 0;
        for (int i = 0; i < result.size(); i++)
        {
            vector<int> tmp;
            inp.push_back(tmp);
            for (int j = 0; j < result[i].size() / 2 - 1; j++)
            {
                bool flag = 1;
                int k = 0;
                for (; k < labels.size(); k++)
                {
                    if (result[i][j * 2] == labels[k])
                    {
                        flag = 0;
                        inp[i].push_back(k);
                        inp[i].push_back(stoi(result[i][j * 2 + 1]));
                    }
                }
                if (flag == 1)
                {
                    labels.push_back(result[i][j * 2]);
                    inp[i].push_back(k);
                    inp[i].push_back(stoi(result[i][j * 2 + 1]));
                }
            }
            inp[i].push_back(stoi(result[i][result[i].size() - 3]));
            inp[i].push_back(stoi(result[i][result[i].size() - 2]));
            if (result[i][result[i].size() - 1] == "b")
            {
                inp[i].push_back(1);
            }
            else
            {
                inp[i].push_back(-1);
            }
            for (int i2 = 0; i2 < inp.size() - 1; i2++)
            {
                int c = 0;
                if (inp[i2].size() == inp[inp.size() - 1].size())
                {
                    for (int i3 = 0; i3 < inp[i2].size() - 3; i3++)
                    {
                        for (int jn = 0; jn < inp[inp.size() - 1].size(); jn++)
                        {
                            if (i3 % 2 == 0 && jn % 2 == 0 && inp[i2][i3] == inp[inp.size() - 1][jn] && inp[i2][i3 + 1] == inp[inp.size() - 1][jn + 1])
                            {
                                c = c + 2;
                            }
                        }
                    }
                    if (c == inp[i2].size() - 3)
                    {
                        if (inp[i2][inp[i2].size() - 1] * inp[inp.size() - 1][inp[inp.size() - 1].size() - 1] == -1 && inp[i2][inp[i2].size() - 3] == inp[inp.size() - 1][inp[inp.size() - 1].size() - 3])
                        {
                            if (inp[i2][inp[i2].size() - 2] >= inp[inp.size() - 1][inp[inp.size() - 1].size() - 2])
                            {
                                inp[i2][inp[i2].size() - 2] = inp[i2][inp[i2].size() - 2] - inp[inp.size() - 1][inp[inp.size() - 1].size() - 2];
                                inp[inp.size() - 1][inp[inp.size() - 1].size() - 2] = 0;
                                inp[inp.size() - 1][inp[inp.size() - 1].size() - 1] = 1;
                            }
                            else
                            {
                                inp[inp.size() - 1][inp[inp.size() - 1].size() - 2] = -inp[i2][inp[i2].size() - 2] + inp[inp.size() - 1][inp[inp.size() - 1].size() - 2];
                                inp[i2][inp[i2].size() - 2] = 0;
                                inp[i2][inp[i2].size() - 1] = 1;
                            }
                        }
                        else if (inp[i2][inp[i2].size() - 1] * inp[inp.size() - 1][inp[inp.size() - 1].size() - 1] == 1 && inp[i2][inp[i2].size() - 3] == inp[inp.size() - 1][inp[inp.size() - 1].size() - 3])
                        {
                            inp[inp.size() - 1][inp[inp.size() - 1].size() - 2] = inp[i2][inp[i2].size() - 2] + inp[inp.size() - 1][inp[inp.size() - 1].size() - 2];
                            inp[i2][inp[i2].size() - 2] = 0;
                            inp[i2][inp[i2].size() - 1] = 1;
                        }
                    }
                }
            }
            val += recursecycle3(result, i, inp, labels);
        }
        cout << val;
    }
    return 0;
}