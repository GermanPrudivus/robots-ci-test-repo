use std::env;

fn add(left: i32, right: i32) -> i32 {
    left + right
}

fn greeting() -> String {
    env::var("GREETING").unwrap_or_else(|_| "hello-from-rust".to_string())
}

fn main() {
    let env_name = env::var("APP_ENV").unwrap_or_else(|_| "local".to_string());
    println!("{} (rust, env={})", greeting(), env_name);
    println!("2 + 3 = {}", add(2, 3));
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn adds_numbers() {
        assert_eq!(add(2, 3), 5);
        assert_eq!(add(-1, 1), 0);
    }

    #[test]
    fn reads_env() {
        env::set_var("GREETING", "from-test");
        assert_eq!(greeting(), "from-test");
    }
}
