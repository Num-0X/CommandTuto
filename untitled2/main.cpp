#include <iostream>

#include <cstdlib>
#include <memory>
#include <numeric>
#include <string>
#include <vector>
#include <SDL3/SDL.h>

//command interface declares a method for executing a comand
class Command {
public:
    virtual ~Command() {}
    virtual void Execute() const = 0;
};
//Herite de command -> simple operation

class SimpleCommand : public Command {
private:
    std::string pay_load_;
public:
    explicit SimpleCommand(std::string pay_load) : pay_load_(pay_load) {
    }
    void Execute() const override {
        std::cout << "SimpleCommand: See, I can do simple things like printing (" << this->pay_load_ << ")\n";
    }
};

//Receiver class -> recoive les données
class Receiver {
public:

    void DoSomething(const std::string &a) {
    std::cout << "Receiver: Working on (" << a << ".)\n";
    }
    void DoSomethingElse (const std::string &b) {
        std::cout << "Receiver: Working on (" << b << ")\n";
    }
};

class ComplexCommand : public Command {

private:
    //On vien chercher le Reciever
    Receiver *receiver_;

    std::string a_;
    std::string b_;
//Complex commands can accept one or several receiver objects along with any

    public:
    ComplexCommand(Receiver *receiver, std::string a, std::string b) : receiver_(receiver), a_(a), b_(b) {
    }
    /**
     * Commands can delegate to any methods of a receiver.
     */
    void Execute() const override {
        std::cout << "ComplexCommand: Complex stuff should be done by a receiver object.\n";
        this->receiver_->DoSomething(this->a_);
        this->receiver_->DoSomethingElse(this->b_);
    }
};

//The invoker is associated with several commands -> send a request
class Invoker {
private:
    //On vient chercher command
    std::unique_ptr<Command> on_start_;
    std::unique_ptr<Command> on_finish_;
public:
    ~Invoker() = default;

    void SetOnStart(std::unique_ptr<Command> command) {
        on_start_ = std::move(command);
    }

    void SetOnFinish(std::unique_ptr<Command> command) {
        on_finish_ = std::move(command);
    }
    /**
     * The Invoker does not depend on concrete command or receiver classes. The
     * Invoker passes a request to a receiver indirectly, by executing a command.
     */
    void DoSomethingImportant() {
        std::cout << "Invoker: Does anybody want something done before I begin?\n";
        if (this->on_start_) {
            this->on_start_->Execute();
        }
        std::cout << "Invoker: ...doing something really important...\n";
        std::cout << "Invoker: Does anybody want something done after I finish?\n";
        if (this->on_finish_) {
            this->on_finish_->Execute();
        }
    }
};


Sint32 main(int argc, char *argv[]) {

    bool running = true;
    Invoker invoker;
    Receiver receiver;

    invoker.SetOnStart(std::make_unique<SimpleCommand>("Say Hi"));
    invoker.SetOnFinish(
        std::make_unique<ComplexCommand>(&receiver,"Send Something", "Save")
        );
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {

            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            //Si KeyDown
            if (event.type == SDL_EVENT_KEY_DOWN) {
                //switch case des touches
                switch (event.key.key) {
                    case SDLK_ESCAPE:
                        running = false;
                        break;

                    default:
                        break;
                }


            }
            invoker.DoSomethingImportant();
        }
    }
    return 0;
}