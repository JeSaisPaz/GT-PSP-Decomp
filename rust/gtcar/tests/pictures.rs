#![cfg(feature = "encode")]
use gtcar::*;

/// The pixels of size `n` of a picture, by a decoder that is not ours.
fn decoded(picture: &Picture, n: u32) -> (usize, usize, Vec<[u8; 4]>) {
    let side = |s: u32, n: u32| (s >> n).max(1) as usize;
    let blocks = |n| side(picture.width, n).div_ceil(4) * side(picture.height, n).div_ceil(4);
    let first: usize = (0..n).map(blocks).sum();
    let (w, h) = (side(picture.width, n), side(picture.height, n));
    let mut out = vec![[0; 4]; w * h];
    for (i, block) in picture.blocks[16 * first..][..16 * blocks(n)].chunks(16).enumerate() {
        let mut pixels = [0u8; 64];
        match picture.format {
            PictureFormat::Colour => bcdec_rs::bc7(block, &mut pixels, 16),
            PictureFormat::Pair => {
                let mut pairs = [0u8; 32];
                bcdec_rs::bc5(block, &mut pairs, 8, false);
                pairs.chunks(2).zip(pixels.chunks_mut(4)).for_each(|(p, q)| q[..2].copy_from_slice(p));
            }
        }
        let (bx, by) = (i % w.div_ceil(4) * 4, i / w.div_ceil(4) * 4);
        for (j, p) in pixels.chunks(4).enumerate() {
            let (x, y) = (bx + j % 4, by + j / 4);
            if x < w && y < h {
                out[y * w + x] = p.try_into().unwrap();
            }
        }
    }
    (w, h, out)
}

fn near(a: &[u8], b: &[u8], by: u8) -> bool {
    a.iter().zip(b).all(|(a, b)| a.abs_diff(*b) <= by)
}

/// Letters of a sticker in three colours on soft shading, 70 x 50: what comes out looks like what went in.
#[test]
fn a_colour_picture_keeps_its_look() {
    let (w, h) = (70u32, 50u32);
    let rgba: Vec<u8> = (0..h)
        .flat_map(|y| (0..w).map(move |x| (x, y)))
        .flat_map(|(x, y)| match (x / 5 + y / 7) % 4 {
            0 => [230, 30, 20, 255],
            1 => [20, 40, 200, 255],
            _ => [(x * 3) as u8, (y * 5) as u8, 120, (255 - y * 2) as u8],
        })
        .collect();
    let picture = Picture::colour(w, h, &rgba).unwrap();
    let (.., pixels) = decoded(&picture, 0);
    let error: f64 = pixels.as_flattened().iter().zip(&rgba).map(|(a, b)| f64::from(a.abs_diff(*b)).powi(2)).sum();
    let psnr = 10.0 * (255.0f64.powi(2) / (error / rgba.len() as f64)).log10();
    assert!(psnr > 38.0, "{psnr} dB");
}

/// Smaller sizes: black and white give the grey the eye sees from afar, what is transparent gives no colour, and
/// every side is halved down to one pixel.
#[test]
fn smaller_sizes_are_means_of_light() {
    let chess: Vec<u8> = (0..64 * 16).flat_map(|i| if (i + i / 64) % 2 == 0 { [255; 4] } else { [0, 0, 0, 255] }).collect();
    let picture = Picture::colour(64, 16, &chess).unwrap();
    for n in 1..7 {
        let (w, h, pixels) = decoded(&picture, n);
        assert_eq!((w, h), ((64 >> n).max(1), (16 >> n).max(1)));
        assert!(pixels.iter().all(|p| near(p, &[188, 188, 188, 255], 2)), "size {n}: {:?}", pixels[0]);
    }
    let sticker: Vec<u8> = (0..8 * 8).flat_map(|i| if i % 2 == 0 { [250, 10, 10, 255] } else { [0, 255, 0, 0] }).collect();
    let (.., pixels) = decoded(&Picture::colour(8, 8, &sticker).unwrap(), 1);
    assert!(pixels.iter().all(|p| near(p, &[250, 10, 10, 128], 3)), "{:?}", pixels[0]);
}

#[test]
fn normals_and_surfaces_are_pairs() {
    // Dents to the left and right: from afar the surface is flat.
    let dents: Vec<u8> = (0..32 * 32).flat_map(|i| if i % 2 == 0 { [38, 128, 217, 255] } else { [217, 128, 217, 255] }).collect();
    let picture = Picture::normals(32, 32, &dents).unwrap();
    assert!(decoded(&picture, 0).2.iter().zip(dents.chunks(4)).all(|(a, b)| near(&a[..2], &b[..2], 3)));
    assert!(decoded(&picture, 1).2.iter().all(|p| near(&p[..2], &[128, 128], 2)));
    // Roughness from green, metal from blue.
    let (.., pixels) = decoded(&Picture::surface(5, 3, &[9, 200, 40, 255].repeat(15)).unwrap(), 0);
    assert!(pixels.iter().all(|p| near(&p[..2], &[200, 40], 1)));
}

#[test]
fn wrong_sizes_are_refused() {
    assert!(Picture::colour(0, 4, &[]).is_err());
    assert!(Picture::colour(MAX_PICTURE_SIDE + 1, 1, &vec![0; 4 * (MAX_PICTURE_SIDE as usize + 1)]).is_err());
    assert!(Picture::colour(4, 4, &[0; 60]).is_err());
}
