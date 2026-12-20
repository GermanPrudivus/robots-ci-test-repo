FROM scratch
COPY dist/robotd /robotd
EXPOSE 8080
ENTRYPOINT ["/robotd"]
