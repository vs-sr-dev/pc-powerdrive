// Power Drive (Denton Designs / US Gold, 1994-95): what is this game's own, and not the machine's.
#include <algorithm>
#include "../cd32kit/cdio.h"
#include "../cd32kit/runner.h"

// `rally`, the AmigaDOS program, only reads rboot.bin somewhere and jumps to it with the system off.
// rboot.bin copies itself to $28000; its first CD driver goes to $120000 as well.
static constexpr uint32_t LOADED = 0x50000, RBOOT = 0x28000;

struct PowerDrive : Game {
    Amiga& m;
    const Disc& disc;
    CdIo io;

    PowerDrive(Amiga& machine, const Disc& d) : m(machine), disc(d), io(machine, d) {}
    CdAudio& cd() override { return io.audio; }
    void verbose() override { io.verbose = true; }
    bool saves() override { return true; }

    bool boot(std::string& err) override {
        const DiscFile* f = disc.find("rboot.bin");
        std::vector<uint8_t> file;
        if (!f || !disc.read(*f, file)) { err = "rboot.bin is not on the disc: is this Power Drive for the CD32?"; return false; }
        std::copy(file.begin(), file.end(), m.ram.begin() + LOADED);
        if (m.long_at(LOADED) != 0x4DF900DF) { err = "this is not the loader that is documented"; return false; }
        // every copy of the driver, where it runs
        for (uint32_t at = 0; at + 8 < file.size(); at += 2) {
            if (m.long_at(LOADED + at) != 0x48E700F6 || m.long_at(LOADED + at + 4) != 0x4BF900B8) continue;
            io.at(RBOOT + at);
            if (at < 0x12C6) io.at(0x120000 + at - 0xCA);
        }
        m.cpu.sr = 0x2700;
        m.cpu.a[7] = 0x1FFFF0;
        m.cpu.pc = LOADED;
        return true;
    }
};

int main(int argc, char** argv) {
    return run_game(argc, argv, "Power Drive", [](Amiga& m, const Disc& d) { return std::make_unique<PowerDrive>(m, d); });
}
