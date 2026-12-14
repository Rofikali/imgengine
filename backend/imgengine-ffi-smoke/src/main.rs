use imgengine::{Engine, EngineOptions, Error};

const PNG: &[u8] = &[
    0x89, 0x50, 0x4e, 0x47, 0x0d, 0x0a, 0x1a, 0x0a, 0x00, 0x00, 0x00, 0x0d, 0x49, 0x48, 0x44, 0x52,
    0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x08, 0x06, 0x00, 0x00, 0x00, 0x1f, 0x15, 0xc4,
    0x89, 0x00, 0x00, 0x00, 0x0d, 0x49, 0x44, 0x41, 0x54, 0x08, 0xd7, 0x63, 0xf8, 0xcf, 0xc0, 0xf0,
    0x1f, 0x00, 0x05, 0x00, 0x01, 0xff, 0x89, 0x99, 0x3d, 0x1d, 0x00, 0x00, 0x00, 0x00, 0x49, 0x45,
    0x4e, 0x44, 0xae, 0x42, 0x60, 0x82,
];

fn encode_input(input: &[u8], repetitions: usize) -> Result<Vec<u8>, String> {
    if !Engine::jpeg_encode_supported().map_err(format_error)? {
        return Err("JPEG encoding capability is unavailable".to_owned());
    }
    let mut engine = Engine::new(EngineOptions::default()).map_err(format_error)?;
    let mut result = Vec::new();
    for _ in 0..repetitions {
        result = engine.encode_jpeg(input).map_err(format_error)?;
        if result.get(..2) != Some(&[0xff, 0xd8]) {
            return Err("engine did not return JPEG output".to_owned());
        }
    }
    Ok(result)
}

fn format_error(error: Error) -> String {
    format!("libimgengine operation failed: {error:?}")
}

fn main() -> Result<(), String> {
    let arguments: Vec<String> = std::env::args().skip(1).collect();
    let (input, output_path, repetitions) = match arguments.as_slice() {
        [] => (PNG.to_vec(), None, 1),
        [input_path, output_path, repetitions] => {
            let input = std::fs::read(input_path)
                .map_err(|error| format!("unable to read {input_path}: {error}"))?;
            let repetitions = repetitions
                .parse::<usize>()
                .map_err(|error| format!("invalid repetition count: {error}"))?;
            if repetitions == 0 {
                return Err("repetition count must be positive".to_owned());
            }
            (input, Some(output_path), repetitions)
        }
        _ => return Err("usage: imgengine-ffi-smoke [INPUT OUTPUT REPETITIONS]".to_owned()),
    };

    let started = std::time::Instant::now();
    let output = encode_input(&input, repetitions)?;
    let elapsed_ns = started.elapsed().as_nanos();
    if let Some(output_path) = output_path {
        std::fs::write(output_path, &output)
            .map_err(|error| format!("unable to write {output_path}: {error}"))?;
    }
    println!(
        "[abi] Rust FFI smoke passed input_bytes={} output_bytes={} repetitions={} elapsed_ns={}",
        input.len(),
        output.len(),
        repetitions,
        elapsed_ns
    );
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::{encode_input, Engine, EngineOptions, Error, PNG};
    use imgengine::{LayoutRect, LayoutRequest};

    // Keep this on the existing test's engine. ABI v1 allows one per process,
    // and Cargo may run independent tests concurrently.
    fn check_layout_budget_recovery(engine: &mut Engine) {
        let request = LayoutRequest {
            canvas_width: 16,
            canvas_height: 8,
            background: [255; 3],
            placements: vec![
                LayoutRect {
                    x: 0,
                    y: 0,
                    width: 8,
                    height: 8,
                },
                LayoutRect {
                    x: 8,
                    y: 0,
                    width: 8,
                    height: 8,
                },
            ],
            expected_count: 2,
        };
        let mut render = |limit| engine.render_layout_jpeg_bounded(PNG, &request, limit);
        assert_eq!(render(0), Err(Error::InvalidArgument));
        assert_eq!(render(i32::MAX as usize + 1), Err(Error::InvalidArgument));

        // The limit covers the worst-case destination, not the compressed length.
        // Find the boundary without hard-coding a particular TurboJPEG build.
        let (mut low, mut high) = (1, 64 * 1024);
        assert_eq!(render(low), Err(Error::ResourceLimit));
        let reference = render(high).expect("small two-placement layout");
        assert_eq!((reference.canvas_width, reference.canvas_height), (16, 8));
        assert_eq!(reference.expected_count, 2);
        assert_eq!(reference.planned_count, 2);
        assert_eq!(reference.executed_count, 2);
        assert!(reference.jpeg.starts_with(&[0xff, 0xd8]));
        assert!(reference.jpeg.ends_with(&[0xff, 0xd9]));
        while high - low > 1 {
            let mid = low + (high - low) / 2;
            match render(mid) {
                Ok(output) => {
                    assert_eq!(output, reference);
                    high = mid;
                }
                Err(Error::ResourceLimit) => low = mid,
                Err(error) => panic!("unexpected error at {mid} bytes: {error:?}"),
            }
        }
        assert!(reference.jpeg.len() < high);
        assert_eq!(render(high - 1), Err(Error::ResourceLimit));
        assert_eq!(render(high), Ok(reference));
    }

    #[test]
    fn safe_wrapper_handles_valid_and_malformed_input() {
        let output = encode_input(PNG, 1).expect("valid PNG should encode");
        assert_eq!(&output[..2], &[0xff, 0xd8]);
        let mut engine = Engine::new(EngineOptions::default()).expect("engine should initialize");
        assert_eq!(engine.encode_jpeg(&[0, 0xff, 1]), Err(Error::InvalidImage));
        check_layout_budget_recovery(&mut engine);
    }
}
