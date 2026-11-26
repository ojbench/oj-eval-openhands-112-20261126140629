#include <string>
#include <cstring>
#include <vector>
#include <map>
#include <functional>
// WARNING: NO more headers allowed!

using std::pair;
using std::string;
using std::vector;
using std::map;
using std::function;
namespace final {
    class arguments {
    private:
        // WARNING: You cannot add more member variables.
        int _argc;
        char** _argv;
    public:
        arguments() : _argc(0), _argv(nullptr) {}
        explicit arguments(const string& cmd) {
            // Count arguments first
            _argc = 0;
            size_t len = cmd.length();
            
            // Count tokens separated by spaces
            bool in_token = false;
            for (size_t i = 0; i < len; i++) {
                if (cmd[i] == ' ') {
                    if (in_token) {
                        in_token = false;
                    }
                } else {
                    if (!in_token) {
                        _argc++;
                        in_token = true;
                    }
                }
            }
            
            // Allocate argv array
            if (_argc == 0) {
                _argv = nullptr;
                return;
            }
            
            _argv = new char*[_argc];
            
            // Parse each token
            int idx = 0;
            size_t start = 0;
            for (size_t i = 0; i <= len; i++) {
                if (i == len || cmd[i] == ' ') {
                    if (start < i) {
                        size_t token_len = i - start;
                        _argv[idx] = new char[token_len + 1];
                        strncpy(_argv[idx], cmd.c_str() + start, token_len);
                        _argv[idx][token_len] = '\0';
                        idx++;
                    }
                    start = i + 1;
                }
            }
        }
        ~arguments() {
            if (_argv != nullptr) {
                for (int i = 0; i < _argc; i++) {
                    delete[] _argv[i];
                }
                delete[] _argv;
                _argv = nullptr;
                _argc = 0;
            }
        }
        // WARNING: You cannot modify the following functions
        int argc() const { return _argc; }
        char** argv() const { return _argv; }
    };

    // You don't need to modify shell.
    class shell {
    private:
        map<int, arguments> running_list;
    public:
        shell() = default;

        void run(int pid, const string& cmd, const function<void(int, char**)>& invoked) {
            running_list.emplace(pid, cmd);
            invoked(running_list[pid].argc(), running_list[pid].argv());
        }

        int subprocessExit(int pid, int return_value) {
            running_list.erase(pid);
            return return_value;
        }
        vector<int> getRunningList() const {
            vector<int> rt;
            for (auto& pair:running_list)rt.push_back(pair.first);
            return rt;
        }
    };
}
