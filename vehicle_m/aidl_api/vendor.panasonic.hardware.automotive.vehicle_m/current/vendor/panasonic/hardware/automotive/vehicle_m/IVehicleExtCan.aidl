/*
 * Copyright (C) Panasonic Automotive Systems Co., Ltd. 2025
 */

package vendor.panasonic.hardware.automotive.vehicle_m;

import vendor.panasonic.hardware.automotive.vehicle_m.VehicleExtCanGetValueResult;
import vendor.panasonic.hardware.automotive.vehicle_m.VehicleExtCanGetConfigResult;

/**
 * New revision of IVehicle interface that supports properties defined in
 * VehicleProperty enum version 1.0.
 *
 * NOTE: this HAL interface is under development and shouldn't be used in
 *       production.
 *
 * TODO(pavelm): update comment when this interface is ready for prod.
 */
@VintfStability
interface IVehicleExtCan {
    // Adding return type to method instead of out param String s since there is only one return value.
    /**
     * Print out debugging state for the vehicle hal.
     *
     * The text must be in ASCII encoding only.
     *
     * Performance requirements:
     *
     * The HAL must return from this call in less than 10ms. This call must avoid
     * deadlocks, as it may be called at any point of operation. Any synchronization
     * primitives used (such as mutex locks or semaphores) must be acquired
     * with a timeout.
     *
     */
    String debugDump();

    // FIXME: AIDL has built-in status types. Do we need the status type here?
    /**
     * Get a vehicle property value.
     *
     * For VehiclePropertyChangeMode::STATIC properties, this method must always
     * return the same value always.
     * For VehiclePropertyChangeMode::ON_CHANGE properties, it must return the
     * latest available value.
     *
     * Some properties like AUDIO_VOLUME requires to pass additional data in
     * GET request in VehiclePropValue object.
     *
     * If there is no data available yet, which can happen during initial stage,
     * this call must return immediately with an error code of
     * StatusCode::TRY_AGAIN.
     */
    VehicleExtCanGetValueResult get(in android.hardware.automotive.vehicle.VehiclePropValue requestedPropValue);

    // Adding return type to method instead of out param android.hardware.automotive.vehicle.VehiclePropConfig[] propConfigs since there is only one return value.
    /**
     * Returns a list of all property configurations supported by this vehicle
     * HAL.
     */
    android.hardware.automotive.vehicle.VehiclePropConfig[] getAllPropConfigs();

    // FIXME: AIDL has built-in status types. Do we need the status type here?
    /**
     * Returns a list of property configurations for given properties.
     *
     * If requested VehicleProperty wasn't found it must return
     * StatusCode::INVALID_ARG, otherwise a list of vehicle property
     * configurations with StatusCode::OK
     */
    VehicleExtCanGetConfigResult getPropConfigs(in int[] props);

    // FIXME: AIDL has built-in status types. Do we need the status type here?
    /**
     * Get a vehicle property value.
     *
     * For VehiclePropertyChangeMode::STATIC properties, this method must always
     * return the same value always.
     * For VehiclePropertyChangeMode::ON_CHANGE properties, it must return the
     * latest available value.
     *
     * Some properties like AUDIO_VOLUME requires to pass additional data in
     * GET request in VehiclePropValue object.
     *
     * If there is no data available yet, which can happen during initial stage,
     * this call must return immediately with an error code of
     * StatusCode::TRY_AGAIN.
     */
    VehicleExtCanGetValueResult getValues(in android.hardware.automotive.vehicle.VehiclePropValue[] requestedPropValue);

    // FIXME: AIDL has built-in status types. Do we need the status type here?
    // Adding return type to method instead of out param android.hardware.automotive.vehicle.StatusCode status since there is only one return value.
    /**
     * Set a vehicle property value.
     *
     * Timestamp of data must be ignored for set operation.
     *
     * Setting some properties require having initial state available. If initial
     * data is not available yet this call must return StatusCode::TRY_AGAIN.
     * For a property with separate power control this call must return
     * StatusCode::NOT_AVAILABLE error if property is not powered on.
     */
    android.hardware.automotive.vehicle.StatusCode set(
        in android.hardware.automotive.vehicle.VehiclePropValue propValue);

    // FIXME: AIDL has built-in status types. Do we need the status type here?
    // Adding return type to method instead of out param android.hardware.automotive.vehicle.StatusCode status since there is only one return value.
    /**
     * Set a vehicle property value.
     *
     * Timestamp of data must be ignored for set operation.
     *
     * Setting some properties require having initial state available. If initial
     * data is not available yet this call must return StatusCode::TRY_AGAIN.
     * For a property with separate power control this call must return
     * StatusCode::NOT_AVAILABLE error if property is not powered on.
     */
    android.hardware.automotive.vehicle.StatusCode setValues(
        in android.hardware.automotive.vehicle.VehiclePropValue[] propValues);

    // FIXME: AIDL has built-in status types. Do we need the status type here?
    // Adding return type to method instead of out param android.hardware.automotive.vehicle.StatusCode status since there is only one return value.
    /**
     * Subscribes to property events.
     *
     * Clients must be able to subscribe to multiple properties at a time
     * depending on data provided in options argument.
     *
     * @param listener This client must be called on appropriate event.
     * @param options List of options to subscribe. SubscribeOption contains
     *                information such as property Id, area Id, sample rate, etc.
     */
    android.hardware.automotive.vehicle.StatusCode subscribe(
        in android.hardware.automotive.vehicle.IVehicleCallback callback,
        in android.hardware.automotive.vehicle.SubscribeOptions[] options);

    // FIXME: AIDL has built-in status types. Do we need the status type here?
    // Adding return type to method instead of out param android.hardware.automotive.vehicle.StatusCode status since there is only one return value.
    /**
     * Unsubscribes from property events.
     *
     * If this client wasn't subscribed to the given property, this method
     * must return StatusCode::INVALID_ARG.
     */
    android.hardware.automotive.vehicle.StatusCode unsubscribe(
        in android.hardware.automotive.vehicle.IVehicleCallback callback, in int propId);
}
