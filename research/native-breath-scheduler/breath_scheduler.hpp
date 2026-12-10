#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

namespace atlantis::research {
using Tick = std::uint64_t; // Monotonic milliseconds supplied by owner.
using Ticket = std::uint64_t;
struct Lease {
    std::string citizen;
    Ticket ticket;
    Tick started, deadline;
    std::uint64_t observed_revision;
};
enum class Finish { eligible_for_validation, expired, unknown };

// Single-owner scheduling state machine, not a worker pool or action executor.
// An expired worker retains its slot until completion/cancellation is acknowledged.
class BreathScheduler {
    struct Citizen {
        std::string id;
        Tick due;
        std::optional<Lease> active;
        bool cancellation_requested = false;
    };
    std::vector<Citizen> citizens_;
    std::size_t capacity_;
    Tick period_, timeout_, last_now_ = 0;
    Ticket next_ = 1;

    static Tick add(Tick a, Tick b) {
        return b > std::numeric_limits<Tick>::max() - a
            ? std::numeric_limits<Tick>::max() : a + b;
    }
    void advance(Tick now) {
        if (now < last_now_) throw std::invalid_argument("clock moved backward");
        last_now_ = now;
    }
public:
    BreathScheduler(std::size_t capacity, Tick period, Tick timeout)
        : capacity_(capacity), period_(period), timeout_(timeout) {
        if (!capacity || !period || !timeout)
            throw std::invalid_argument("capacity, period, timeout must be positive");
    }
    void add_citizen(std::string id, Tick first_due = 0) {
        if (id.empty() || std::any_of(citizens_.begin(), citizens_.end(),
            [&](const Citizen& c){ return c.id == id; }))
            throw std::invalid_argument("empty or duplicate citizen");
        citizens_.push_back(Citizen{std::move(id), first_due, std::nullopt, false});
    }
    std::size_t in_flight() const {
        return std::count_if(citizens_.begin(), citizens_.end(),
            [](const Citizen& c){ return c.active.has_value(); });
    }
    std::vector<Lease> dispatch(Tick now, std::uint64_t observed_revision) {
        advance(now);
        std::vector<Lease> out;
        auto busy = in_flight();
        while (busy < capacity_) {
            auto best = citizens_.end();
            for (auto i = citizens_.begin(); i != citizens_.end(); ++i) {
                if (i->active || i->due > now) continue;
                if (best == citizens_.end() || i->due < best->due) best = i;
            }
            if (best == citizens_.end()) break;
            if (next_ == std::numeric_limits<Ticket>::max())
                throw std::overflow_error("ticket space exhausted");
            Lease lease{best->id, next_++, now, add(now, timeout_), observed_revision};
            best->active = lease;
            best->cancellation_requested = false;
            out.push_back(lease);
            ++busy;
        }
        return out;
    }
    std::vector<Lease> request_expired_cancellations(Tick now) {
        advance(now);
        std::vector<Lease> out;
        for (auto& c : citizens_) {
            if (c.active && now >= c.active->deadline && !c.cancellation_requested) {
                c.cancellation_requested = true;
                out.push_back(*c.active);
            }
        }
        return out;
    }
    // Call only when the worker has actually stopped (success, failure, or
    // confirmed cancellation). Eligibility is not permission to apply actions.
    Finish finish(Tick now, const std::string& citizen, Ticket ticket) {
        advance(now);
        for (auto& c : citizens_) {
            if (c.id != citizen || !c.active || c.active->ticket != ticket) continue;
            const bool expired = c.cancellation_requested || now >= c.active->deadline;
            c.due = std::max(now, add(c.active->started, period_));
            c.active.reset();
            c.cancellation_requested = false;
            return expired ? Finish::expired : Finish::eligible_for_validation;
        }
        return Finish::unknown;
    }
};
} // namespace atlantis::research
