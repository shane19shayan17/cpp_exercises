#include <iostream>
#include <vector>
#include <memory>
#include <string>

using namespace std;

enum class BoardState
{
    RECORDING,
    READY,
    COOLDOWN,
    LOCKED
};

enum class ButtonType
{
    PANEL,
    PEDAL
};

struct InputEvent
{
    string kind;
    ButtonType button = ButtonType::PANEL;
    long long value = 0;
    long long extra = 0;
};

class ClockPair
{
public:
    ClockPair()
        : hardware_time(0), scene_time(0)
    {
    }

    void advance_hardware(long long target_time)
    {
        if (target_time > hardware_time)
        {
            // Scene time flows together with hardware time
            scene_time += target_time - hardware_time;
            hardware_time = target_time;
        }
    }

    void rewind_scene(long long delta = 4)
    {
        scene_time -= delta;
    }

    long long get_hardware_time() const
    {
        return hardware_time;
    }

    long long get_scene_time() const
    {
        return scene_time;
    }

private:
    long long hardware_time;
    long long scene_time;
};

class RewindController
{
public:
    RewindController(int id, long long threshold, long long cooldown = 2)
        : board_id(id),
          pulse_threshold(threshold),
          cooldown_duration(cooldown),
          state(BoardState::RECORDING),
          recording_end_time(4),
          cooldown_end_time(0),
          local_rewinds(0)
    {
    }

    static void configure_bench(long long budget)
    {
        shared_budget = budget;
        bench_rewinds = 0;
    }

    static long long getBenchRewinds()
    {
        return bench_rewinds;
    }

    RewindController &setPulseThreshold(long long threshold)
    {
        pulse_threshold = threshold;
        return *this;
    }

    RewindController &setCooldown(long long cooldown)
    {
        cooldown_duration = cooldown;
        return *this;
    }

    long long get_pulse_threshold() const
    {
        return pulse_threshold;
    }

    long long get_cooldown_duration() const
    {
        return cooldown_duration;
    }

    int get_id() const
    {
        return board_id;
    }

    long long get_scene_time() const
    {
        return clocks.get_scene_time();
    }

    long long get_local_rewinds() const
    {
        return local_rewinds;
    }

    string get_state_name() const
    {
        if (state == BoardState::RECORDING)
            return "RECORDING";
        if (state == BoardState::READY)
            return "READY";
        if (state == BoardState::COOLDOWN)
            return "COOLDOWN";
        return "LOCKED";
    }

    void advance_to(long long target_time)
    {
        clocks.advance_hardware(target_time);

        while (true)
        {
            if (state == BoardState::RECORDING && clocks.get_hardware_time() >= recording_end_time)
            {
                state = BoardState::READY;
            }
            else if (state == BoardState::COOLDOWN && clocks.get_hardware_time() >= cooldown_end_time)
            {
                state = BoardState::RECORDING;
                recording_end_time = cooldown_end_time + 4;
            }
            else
            {
                break;
            }
        }
    }

    bool press(ButtonType button, int helds)
    {
        (void)button;
        if (helds < pulse_threshold)
        {
            return false;
        }
        return press(button);
    }

    bool press(ButtonType button)
    {
        (void)button;
        if (state != BoardState::READY || bench_rewinds >= shared_budget)
        {
            return false;
        }

        clocks.rewind_scene(4);
        local_rewinds++;
        bench_rewinds++;
        state = BoardState::COOLDOWN;
        cooldown_end_time = clocks.get_hardware_time() + cooldown_duration;
        return true;
    }

    int process_batch(long long t, const vector<InputEvent> &events)
    {
        advance_to(t);

        for (size_t i = 0; i < events.size(); i++)
        {
            if (events[i].kind == "STOP")
            {
                state = BoardState::LOCKED;
                return 0;
            }
        }

        if (state == BoardState::LOCKED)
        {
            bool has_reset = false;
            for (size_t i = 0; i < events.size(); i++)
            {
                if (events[i].kind == "CALIBRATE")
                {
                    setPulseThreshold(events[i].value).setCooldown(events[i].extra);
                }
                else if (events[i].kind == "RESET")
                {
                    has_reset = true;
                }
            }

            if (has_reset)
            {
                state = BoardState::RECORDING;
                recording_end_time = t + 4;
            }
            return 0;
        }

        for (size_t i = 0; i < events.size(); i++)
        {
            bool success = false;
            if (events[i].kind == "TAP")
            {
                success = press(events[i].button);
            }
            else if (events[i].kind == "PULSE")
            {
                success = press(events[i].button, static_cast<int>(events[i].value));
            }

            if (success)
            {
                return 1;
            }
        }

        return 0;
    }

private:
    int board_id;
    ClockPair clocks;
    long long pulse_threshold;
    long long cooldown_duration;
    BoardState state;
    long long recording_end_time;
    long long cooldown_end_time;
    long long local_rewinds;

    static long long shared_budget;
    static long long bench_rewinds;
};

long long RewindController::shared_budget = 0;
long long RewindController::bench_rewinds = 0;

class Executer
{
public:
    void init()
    {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);

        long long budget;
        cin >> boards_count >> batches_count >> budget;
        RewindController::configure_bench(budget);

        for (int i = 0; i < boards_count; i++)
        {
            string mode;
            long long threshold;
            cin >> mode >> threshold;

            if (mode == "DEFAULT")
            {
                boards.push_back(make_shared<RewindController>(i + 1, threshold));
            }
            else
            {
                long long cooldown;
                cin >> cooldown;
                boards.push_back(make_shared<RewindController>(i + 1, threshold, cooldown));
            }
        }
    }

    void run()
    {
        for (int q = 0; q < batches_count; q++)
        {
            long long t;
            int id;
            int k;
            cin >> t >> id >> k;

            vector<InputEvent> events = read_events(k);
            int rewind_flag = boards.at(id - 1)->process_batch(t, events);

            cout << id << ' '
                 << t << ' '
                 << boards.at(id - 1)->get_scene_time() << ' '
                 << boards.at(id - 1)->get_state_name() << ' '
                 << rewind_flag << ' '
                 << boards.at(id - 1)->get_local_rewinds() << ' '
                 << RewindController::getBenchRewinds() << '\n';
        }
    }

private:
    int boards_count;
    int batches_count;
    vector<shared_ptr<RewindController>> boards;

    ButtonType parse_button(const string &name)
    {
        if (name == "PANEL")
            return ButtonType::PANEL;
        return ButtonType::PEDAL;
    }

    vector<InputEvent> read_events(int k)
    {
        vector<InputEvent> events;
        for (int i = 0; i < k; i++)
        {
            string cmd;
            cin >> cmd;

            InputEvent ev;
            ev.kind = cmd;

            if (cmd == "TAP" || cmd == "PULSE")
            {
                string btn;
                cin >> btn;
                ev.button = parse_button(btn);
                if (cmd == "PULSE")
                {
                    cin >> ev.value;
                }
            }
            else if (cmd == "CALIBRATE")
            {
                cin >> ev.value >> ev.extra;
            }
            events.push_back(ev);
        }
        return events;
    }
};

int main()
{
    shared_ptr<Executer> executer = make_shared<Executer>();
    executer->init();
    executer->run();
    return 0;
}