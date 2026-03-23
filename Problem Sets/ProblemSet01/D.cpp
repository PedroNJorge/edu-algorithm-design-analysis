#include <iostream>
#include <queue>

using namespace std;

int MORNING_START = 9*60;
int MORNING_END = 12*60;
int AFTERNOON_START = 15*60;
int AFTERNOON_END = 19*60;

class Client {
public:
    int h;
    int m;
    int duration;

    Client(int h, int m, int d) : h(h), m(m), duration(d) {}

    int time() const {
        return h*60 + m;
    }
};

int main() {
    int k;
    cin >> k;

    int lost = 0;
    queue<Client> seats;
    int barberFreeTime = MORNING_START;
    for (int _ = 0; _ < k; _++) {
        int h, m, d;
        cin >> h >> m >> d;
        Client c(h, m, d);

        int currentTime = c.time();

        // Check schedule
        if (currentTime < MORNING_START ||
            currentTime > AFTERNOON_END ||
            (currentTime > MORNING_END && currentTime < AFTERNOON_START)) {
            lost++;
            continue;
        }

        // New client defines current time
        // Simulate what happened before:
        while (!seats.empty()) {
            Client next = seats.front();
            int nextArrival = next.time();

            if (nextArrival > currentTime) break;

            seats.pop();
            int startTime = max(barberFreeTime, nextArrival);
            barberFreeTime = startTime + next.duration;
        }

        if (barberFreeTime <= currentTime) barberFreeTime = currentTime + c.duration;
        else {
            if (seats.size() < 3) seats.push(c);
            else lost++;
        }
    }

    while (!seats.empty()) {
        Client next = seats.front();
        seats.pop();
        int arrivalTime = next.time();
        int startTime = max(barberFreeTime, arrivalTime);

        if (startTime > AFTERNOON_END) {
            lost++;
            continue;
        }

        barberFreeTime = startTime + next.duration;
    }

    cout << "Perdeu = " << lost << endl;
    return 0;
}
