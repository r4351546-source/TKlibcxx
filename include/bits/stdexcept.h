#pragma once

#include "../exception"

namespace std {

    class __error_message : public exception {
    private:
        struct message {
            unsigned refs = 1;
            char* text;

            explicit message(const char* str) {
                __SIZE_TYPE__ length = 0;

                while (str[length] != '\0')
                    ++length;

                text = new char[length + 1];

                for (__SIZE_TYPE__ i = 0; i <= length; ++i)
                    text[i] = str[i];
            }

            ~message() {
                delete[] text;
            }
        };

        message* msg;

        void release() noexcept {
            if (__atomic_sub_fetch(
                &msg->refs, 1, __ATOMIC_ACQ_REL
            ) == 0) {
                delete msg;
            }
        }

    public:
        explicit __error_message(const char* str)
            : msg(new message(str)) {}

        template<typename String>
        requires requires(const String& str) {
            str.c_str();
        }
        explicit __error_message(const String& str)
            : __error_message(str.c_str()) {}

        __error_message(
            const __error_message& other
        ) noexcept : msg(other.msg) {
            __atomic_add_fetch(
                &msg->refs, 1, __ATOMIC_RELAXED
            );
        }

        __error_message& operator=(
            const __error_message& other
        ) noexcept {
            if (this != &other) {
                __atomic_add_fetch(
                    &other.msg->refs,
                    1,
                    __ATOMIC_RELAXED
                );

                release();
                msg = other.msg;
            }

            return *this;
        }

        ~__error_message() override {
            release();
        }

        const char* what() const noexcept override {
            return msg->text;
        }
    };

    class logic_error : public __error_message {
    public:
        using __error_message::__error_message;
    };

    class runtime_error : public __error_message {
    public:
        using __error_message::__error_message;
    };

    class invalid_argument : public logic_error {
    public:
        using logic_error::logic_error;
    };

    class out_of_range : public logic_error {
    public:
        using logic_error::logic_error;
    };

    class length_error : public logic_error {
    public:
        using logic_error::logic_error;
    };

    class overflow_error : public runtime_error {
    public:
        using runtime_error::runtime_error;
    };

    class underflow_error : public runtime_error {
    public:
        using runtime_error::runtime_error;
    };

    class range_error : public runtime_error {
    public:
        using runtime_error::runtime_error;
    };

    class domain_error : public logic_error {
    public:
        using logic_error::logic_error;
    };

}