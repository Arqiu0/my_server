#include "epoll.h"

epoll::epoll() {
    epoll_fd_ = epoll_create(1);
    if (epoll_fd_ == -1) {
        throw std::runtime_error("Failed to create epoll instance");
    }
}

epoll::~epoll() {
    if (epoll_fd_ != -1) {
        close(epoll_fd_);
    }
}

// void epoll::addSocket(int fd, uint32_t events) {
//     epoll_event ev{};
//     ev.events = events;
//     ev.data.fd = fd;
//     if (epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, fd, &ev) == -1) {
//         throw std::runtime_error("Failed to add socket to epoll");
//     }
// }

void epoll::updateChannel(Channel* channel) {
    int fd = channel->getFd();
    uint32_t events = channel->getEvents();
    epoll_event ev{};
    ev.events = channel->getEvents();
    ev.data.ptr = channel; // Store pointer to Channel in epoll_event

    if (channel->is_registered()) {
        // Modify existing channel
        if (epoll_ctl(epoll_fd_, EPOLL_CTL_MOD, fd, &ev) == -1) {
            throw std::runtime_error("Failed to modify socket in epoll");
        }
    } else {
        // Add new channel
        if (epoll_ctl(epoll_fd_, EPOLL_CTL_ADD, fd, &ev) == -1) {
            throw std::runtime_error("Failed to add socket to epoll");
        }
        channel->set_registered(); // Mark the channel as registered
    }
}


void epoll::removeSocket(int fd) {
    if (epoll_ctl(epoll_fd_, EPOLL_CTL_DEL, fd, nullptr) == -1) {
        throw std::runtime_error("Failed to remove socket from epoll");
    }
}

std::vector<Channel*> epoll::loop() {
    std::vector<Channel*> active_channels;
    bzero(events_, sizeof(events_));
    while (true)
    {
        int event_count = epoll_wait(epoll_fd_, events_, MAX_EVENTS, -1);
        if (event_count == -1) {
            if (errno == EINTR) {
                continue; // Interrupted by signal, retry
            }
            throw std::runtime_error("Failed to wait for events");
        }
        else if(event_count == 0){
            printf("time out\n");
            return active_channels; // Timeout occurred, return empty vector
        }
        for(int i=0;i<event_count;i++){
            Channel* channel = static_cast<Channel*>(events_[i].data.ptr);
            channel->setRevents(events_[i].events);
            active_channels.push_back(channel);
            
        }
        return active_channels;
    }
    
}

int epoll::getEpollFd() {
    return epoll_fd_;
}