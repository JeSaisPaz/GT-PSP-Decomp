use std::path::Path;

use serde::{Deserialize, Serialize};

use crate::Problem;

/// An owned, straight-alpha RGBA8 picture. Colour values are sRGB, ready for a PNG or JSON.
#[derive(Clone, Debug, Serialize, Deserialize, PartialEq, Eq)]
pub struct Picture {
    pub width: u32,
    pub height: u32,
    pub rgba: Vec<u8>,
}

impl Picture {
    pub fn pixel(&self, x: u32, y: u32) -> [u8; 4] {
        assert!(x < self.width && y < self.height, "pixel is outside the picture");
        let at = ((y * self.width + x) * 4) as usize;
        self.rgba[at..at + 4].try_into().unwrap()
    }

    pub fn encode_png(&self) -> Result<Vec<u8>, Problem> {
        let expected = (self.width as usize).checked_mul(self.height as usize).and_then(|n| n.checked_mul(4));
        if expected != Some(self.rgba.len()) {
            return Err(Problem::new("E_PICTURE_SIZE", "The picture's pixel data does not match its size."));
        }
        let mut bytes = Vec::new();
        let result = (|| -> Result<(), png::EncodingError> {
            let mut encoder = png::Encoder::new(&mut bytes, self.width, self.height);
            encoder.set_color(png::ColorType::Rgba);
            encoder.set_depth(png::BitDepth::Eight);
            let mut writer = encoder.write_header()?;
            writer.write_image_data(&self.rgba)?;
            Ok(())
        })();
        result.map_err(|error| Problem::new("E_PNG", format!("Could not encode the PNG: {error}.")))?;
        Ok(bytes)
    }

    pub fn write_png(&self, out: &Path) -> Result<(), Problem> {
        let bytes = self.encode_png()?;
        std::fs::write(out, bytes).map_err(|error| Problem::new("E_IO", format!("Could not write {}: {error}.", out.display())))
    }
}
