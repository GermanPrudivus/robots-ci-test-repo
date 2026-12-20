# RobotsCI test repository

This repository exercises the RobotsCI onboarding and hosted CI pipeline end to end.

## What is inside

- `Cargo.toml`, `src/main.rs` - Rust binary with unit tests, no external crates
- `native/main.cpp` - C++17 program with a `--self-test` mode
- `go-service/` - Go HTTP service, unit test, and static binary used by the Docker image
- `Dockerfile` - `FROM scratch` image that triggers RobotsCI's automatic ECR image artifact
- `.github/workflows/rust.yml` and `.github/workflows/native.yml` - GitHub Actions
  workflows that RobotsCI waits for before starting its hosted build
- `robotsci.yaml` - build/test commands, env vars, secret mapping, glob artifacts, and Docker build

## Organization setup

- Repository: `GermanPrudivus/robots-ci-test-repo`, branch `main`
- Create an organization secret named `github_token` with any value (for example `test-token`).
  `robotsci.yaml` maps it to the build environment variable `EXAMPLE_TOKEN`.
- Without that secret, builds fail before CodeBuild with `secret_unavailable` and name `github_token`.

## Local verification

```bash
cargo build --release --locked
cargo test --locked
g++ -std=c++17 -O2 -Wall -Wextra -Werror native/main.cpp -o /tmp/cpp-demo
/tmp/cpp-demo --self-test
(cd go-service && go test ./... && CGO_ENABLED=0 go build -trimpath -o /tmp/robotd .)
```
