#ifndef UTILS_CONFIGUTILS
#define UTILS_CONFIGUTILS
#include <vector>
#include <string>
#include <fstream>
#include <iostream>

class ConfigEntry
{
public:
    std::string name;
    std::string value;
    ConfigEntry()
    {
        this->name = "";
        this->value = "";
    }
    ConfigEntry(char* name, char* value)
    {
        this->name = name;
        this->value = value;
    }

        ConfigEntry(std::string name, std::string value)
    {
        this->name = name;
        this->value = value;
    }
};



class ConfigData
{
public:
    std::vector<ConfigEntry> _data;
    void add_new(char* name, char* value)
    {
        _data.push_back(ConfigEntry(name, value));
    }
    void add_new(ConfigEntry ce)
    {
        _data.push_back(ce);
    }
    bool exists(std::string key)
    {
        for (size_t i = 0; i < _data.size(); i++)
        {
            if(_data[i].name == key)
            {
                return true;
            }
        }
        return false;
    }

    int index_of(std::string key)
    {
        for (size_t i = 0; i < _data.size(); i++)
        {
            if(_data[i].name == key)
            {
                return i;
            }
        }
        return -1;
    }

    std::string operator[] (char* i)
    {
        if (index_of(i) != -1)
        {
            return _data[index_of(i)].value;
        }
        return "";
    }
};

ConfigEntry parse_cfg_string(std::string string)
{
    unsigned char mode = 0;
    std::string key;
    std::string value;
    for (size_t i = 0; i < string.length(); i++)
    {
        switch (mode)
        {
        case 0:
            if (string[i] == ' ')
            {
                mode = 1;
            }
            else if (string[i] == '=')
            {
                mode = 2;
            }
            else
            {
                key += string[i];
            }
            break;
        case 1:
            if(string[i] == '=')
            {
                mode = 2;
            }
            else if(string[i] != ' ')
            {
                return ConfigEntry();
            }
            break;
        case 2:
            if (string[i] != ' ')
            {
                if(string[i] == '=')
                {
                    return ConfigEntry();
                }
                value += string[i];
                mode = 3;
            }
            break;
        case 3:
            value += string[i];
            break;


        default:
            break;
        }
    }


    //remove trailing whitespaces
    for (int i = value.length() - 1; i >= 0; i--)
    {
        if(value[i] == ' ')
        {
            value.pop_back();
        }
        else
        {
            break;
        }
    }
    





    return ConfigEntry(key, value);
}
void parse_cfg_file(std::ifstream* file, ConfigData* cd)
{
    std::string l;
    while (std::getline(*file, l))
    {
        ConfigEntry c = parse_cfg_string(l);
        // if either the name or value of a config entry is empty (string is invalid), do not push it to the vector
        if(c.value != "" && c.name != "")
        {
            cd->add_new(c);
        }
    }
}




void parse_cfg_file(std::ifstream* file, std::vector<ConfigEntry>* v)
{
    std::string l;
    while (std::getline(*file, l))
    {
        ConfigEntry c = parse_cfg_string(l);
        // if either the name or value of a config entry is empty (string is invalid), do not push it to the vector
        if(c.value != "" && c.name != "")
        {
            v->push_back(c);
        }
    }
}
#endif
