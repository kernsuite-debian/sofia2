FROM ubuntu:24.04
WORKDIR /app

# Install dependencies
RUN apt-get update && \
    apt-get install -y build-essential wcslib-dev

# Source files
COPY . /app

# Install sofia
RUN make clean && make OMP=true
RUN ln -s /app/sofia /usr/bin/sofia

ENTRYPOINT ["sofia"];
